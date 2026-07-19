#ifndef DRIVER_H
#define DRIVER_H

#include <windows.h>
#include <iostream>
#include <winternl.h>
#include <tlhelp32.h>
#include <psapi.h>

// --- STEALTH STRING OBFUSCATION ---
template <int N>
struct XorStr {
    char data[N];
    constexpr XorStr(const char* s) : data{} {
        for (int i = 0; i < N; i++) data[i] = s[i] ^ 0x45;
    }
    char* decrypt() {
        for (int i = 0; i < N; i++) data[i] ^= 0x45;
        return data;
    }
};
#define _S(s) (XorStr<sizeof(s)>(s).decrypt())

// Command IDs
#define CMD_NONE           0
#define CMD_READ           1
#define CMD_BASE           2
#define CMD_ELEVATE_HANDLE 3
#define CMD_READ_PHYSICAL  4
#define CMD_MOUSE_MOVE     5
#define CMD_SPOOF          6

#define XOR_KEY       0xDEADC0DEBAADF00D
#define ROT_VAL       13
#define ENCRYPT_CMD(cmd) _rotr64(cmd ^ XOR_KEY, ROT_VAL)

#define COMM_MAGIC   0xC045CAFE1337DEAD
#define COMM_SUCCESS 1
#define COMM_ERROR   2
#define COMM_PENDING 3

#pragma pack(push, 1)
typedef struct _SHARED_DATA {
    ULONG64 Magic;             // Must be COMM_MAGIC — kernel scans for this
    volatile ULONG Command;
    volatile ULONG Status;
    ULONG64 ProcessId;
    ULONG64 Address;
    ULONG64 Buffer;
    SIZE_T  Size;
    ULONG64 ResultBase;
    ULONG64 TargetPid;
    ULONG64 TargetHandle;
    LONG MouseX;
    LONG MouseY;
} SHARED_DATA, *PSHARED_DATA;
#pragma pack(pop)

// Embed the comm buffer directly into the executable's .data section.
// The kernel will scan our process memory to find COMM_MAGIC.
// No VirtualAlloc means the kernel will definitely find this inside our PE image bounds.
#pragma data_seg(".shared")
__declspec(align(64)) inline SHARED_DATA g_SharedData = {0};
#pragma data_seg()

class Driver {
private:
    DWORD targetPid;
    uint64_t baseAddress;
    PSHARED_DATA pBuf;

    bool ConnectToDriver() {
        pBuf = &g_SharedData;
        ZeroMemory(pBuf, sizeof(SHARED_DATA));
        pBuf->Magic = COMM_MAGIC;
        pBuf->TargetPid = GetCurrentProcessId();
        return true;
    }

    uint64_t FetchBaseAddress() {
        if (!pBuf) return 0;
        pBuf->ProcessId = targetPid;
        pBuf->Status = COMM_PENDING;
        pBuf->Command = ENCRYPT_CMD(CMD_BASE);
        // Wait for kernel to process — kernel clears Command to 0 when done
        int timeout = 5000;
        while (pBuf->Command != CMD_NONE && timeout-- > 0) Sleep(1);
        if (timeout <= 0) return 0;
        return (pBuf->Status == COMM_SUCCESS) ? pBuf->ResultBase : 0;
    }

public:
    Driver(DWORD pid) : targetPid(pid), baseAddress(0), pBuf(NULL) {
        if (ConnectToDriver()) {
            // Give kernel time to discover our comm buffer
            Sleep(3000);
            baseAddress = FetchBaseAddress();
        }
    }

    ~Driver() {
        // No VirtualFree needed, it's statically embedded
    }

    bool IsValid() const { return pBuf != NULL && baseAddress != 0; }
    uint64_t GetBaseAddress() const { return baseAddress; }

    void SpoofHardware() {
        if (!pBuf) return;
        pBuf->Status = COMM_PENDING;
        pBuf->Command = ENCRYPT_CMD(CMD_SPOOF);
        while (pBuf->Command != CMD_NONE) Sleep(1);
    }

    void ReadMemoryRaw(uint64_t address, void* buffer, size_t size) {
        if (!pBuf || !buffer) return;
        pBuf->ProcessId = targetPid;
        pBuf->Address = address;
        pBuf->Buffer = (ULONG64)buffer;
        pBuf->Size = size;
        pBuf->Status = COMM_PENDING;
        pBuf->Command = ENCRYPT_CMD(CMD_READ_PHYSICAL);
        while (pBuf->Command != CMD_NONE) YieldProcessor();
    }

    template <typename T>
    T Read(ULONG64 address) {
        T buffer{};
        ReadMemoryRaw(address, &buffer, sizeof(T));
        return buffer;
    }

    void MoveMouse(long x, long y) {
        if (!pBuf) return;
        pBuf->MouseX = x; pBuf->MouseY = y;
        pBuf->Status = COMM_PENDING;
        pBuf->Command = ENCRYPT_CMD(CMD_MOUSE_MOVE);
        while (pBuf->Command != CMD_NONE) YieldProcessor();
    }
};

extern Driver* g_Driver;

#endif // DRIVER_H

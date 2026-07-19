#include <ntifs.h>
#include <ntddk.h>

#define IOCTL_READ_MEMORY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x800, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_GET_BASE_ADDRESS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x801, METHOD_BUFFERED, FILE_ANY_ACCESS)

typedef struct _READ_MEM_REQUEST {
    ULONG64 ProcessId;
    ULONG64 Address;
    ULONG64 Buffer;
    SIZE_T Size;
} READ_MEM_REQUEST, *PREAD_MEM_REQUEST;

typedef struct _BASE_ADDRESS_REQUEST {
    ULONG64 ProcessId;
    ULONG64 BaseAddress;
} BASE_ADDRESS_REQUEST, *PBASE_ADDRESS_REQUEST;

NTSTATUS NTAPI MmCopyVirtualMemory(PEPROCESS SourceProcess, PVOID SourceAddress, PEPROCESS TargetProcess, PVOID TargetAddress, SIZE_T BufferSize, KPROCESSOR_MODE PreviousMode, PSIZE_T ReturnSize);

extern POBJECT_TYPE* IoDriverObjectType;
NTSTATUS NTAPI ObReferenceObjectByName(
    PUNICODE_STRING ObjectName,
    ULONG Attributes,
    PACCESS_STATE AccessState,
    ACCESS_MASK DesiredAccess,
    POBJECT_TYPE ObjectType,
    KPROCESSOR_MODE AccessMode,
    PVOID ParseContext,
    PVOID* Object
);

PDRIVER_DISPATCH OriginalDeviceControl;

NTSTATUS PxGetBaseAddress(ULONG64 ProcessId, PULONG64 BaseAddress) {
    PEPROCESS Process;
    NTSTATUS Status = PsLookupProcessByProcessId((HANDLE)ProcessId, &Process);
    if (NT_SUCCESS(Status)) {
        PVOID Base = PsGetProcessSectionBaseAddress(Process);
        *BaseAddress = (ULONG64)Base;
        ObDereferenceObject(Process);
        return STATUS_SUCCESS;
    }
    return Status;
}

NTSTATUS PxReadMemory(ULONG64 ProcessId, PVOID SourceAddress, PVOID TargetAddress, SIZE_T Size) {
    PEPROCESS SourceProcess, TargetProcess;
    SIZE_T Bytes;
    NTSTATUS Status = PsLookupProcessByProcessId((HANDLE)ProcessId, &SourceProcess);
    if (!NT_SUCCESS(Status)) return Status;

    TargetProcess = PsGetCurrentProcess();
    Status = MmCopyVirtualMemory(SourceProcess, SourceAddress, TargetProcess, TargetAddress, Size, KernelMode, &Bytes);
    
    ObDereferenceObject(SourceProcess);
    return Status;
}

NTSTATUS HookedDeviceControl(PDEVICE_OBJECT DeviceObject, PIRP Irp) {
    PIO_STACK_LOCATION stack = IoGetCurrentIrpStackLocation(Irp);
    ULONG controlCode = stack->Parameters.DeviceIoControl.IoControlCode;

    // Check for our magic IOCTLs
    if (controlCode == IOCTL_READ_MEMORY) {
        PREAD_MEM_REQUEST req = (PREAD_MEM_REQUEST)Irp->AssociatedIrp.SystemBuffer;
        if (req && stack->Parameters.DeviceIoControl.InputBufferLength >= sizeof(READ_MEM_REQUEST)) {
            NTSTATUS Status = PxReadMemory(req->ProcessId, (PVOID)req->Address, (PVOID)req->Buffer, req->Size);
            Irp->IoStatus.Status = Status;
            Irp->IoStatus.Information = sizeof(READ_MEM_REQUEST);
            IoCompleteRequest(Irp, IO_NO_INCREMENT);
            return Status;
        }
    } else if (controlCode == IOCTL_GET_BASE_ADDRESS) {
        PBASE_ADDRESS_REQUEST req = (PBASE_ADDRESS_REQUEST)Irp->AssociatedIrp.SystemBuffer;
        if (req && stack->Parameters.DeviceIoControl.InputBufferLength >= sizeof(BASE_ADDRESS_REQUEST)) {
            NTSTATUS Status = PxGetBaseAddress(req->ProcessId, &req->BaseAddress);
            Irp->IoStatus.Status = Status;
            Irp->IoStatus.Information = sizeof(BASE_ADDRESS_REQUEST);
            IoCompleteRequest(Irp, IO_NO_INCREMENT);
            return Status;
        }
    }

    // Pass everything else to the original \Driver\Null handler so we don't break the OS
    return OriginalDeviceControl(DeviceObject, Irp);
}

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath) {
    UNREFERENCED_PARAMETER(DriverObject);
    UNREFERENCED_PARAMETER(RegistryPath);

    UNICODE_STRING driverName;
    RtlInitUnicodeString(&driverName, L"\\Driver\\Null");
    
    PDRIVER_OBJECT TargetDriverObject = NULL;
    NTSTATUS Status = ObReferenceObjectByName(
        &driverName, 
        OBJ_CASE_INSENSITIVE, 
        NULL, 
        0, 
        *IoDriverObjectType, 
        KernelMode, 
        NULL, 
        (PVOID*)&TargetDriverObject
    );

    if (NT_SUCCESS(Status) && TargetDriverObject) {
        OriginalDeviceControl = TargetDriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL];
        InterlockedExchangePointer((PVOID*)&TargetDriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL], HookedDeviceControl);
        
        ObDereferenceObject(TargetDriverObject);
        return STATUS_SUCCESS;
    }

    return STATUS_UNSUCCESSFUL;
}

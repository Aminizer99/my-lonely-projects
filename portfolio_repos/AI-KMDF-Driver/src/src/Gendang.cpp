#include "driver.h"

// GENDANG - Stealth UM Automation Controller
// Signature-Mutated, String-Obfuscated, Zero-Trace.

Driver* g_Driver = nullptr;

#define M_PI 3.14159265358979323846f

// --- JUNK CODE MUTATION ---
void __stdcall JunkMutation_1() {
    int x = 1337; x += 42; x *= 2; 
    if (x < 0) x = 0;
    volatile int y = x ^ 0xAA;
}

#include <intrin.h>

namespace TargetApp {
        // --- 1. CORE ANTI-CHEAT ---
        inline uint64_t XenuineDecrypt = 0x1079C028;
        inline uint64_t UWorld = 0x1225F938;
        inline uint64_t GNames = 0x124EF760;
        inline uint64_t GObjects = 0x1221F570;
        inline uint64_t GNamesPtr = 0x10;
        inline uint64_t ChunkSize = 0x3E4C;
        inline uint64_t ObjID = 0x20;
 
        // --- 2. UNREAL ENGINE CORE ---
        inline uint64_t CurrentLevel = 0x800;
        inline uint64_t Actors = 0x38;
        inline uint64_t ActorsForGC = 0x7D0;
        inline uint64_t GameInstance = 0x3B0;
        inline uint64_t GameState = 0x278;
        inline uint64_t LocalPlayer = 0xF0;
        inline uint64_t PlayerController = 0x38;
        inline uint64_t AcknowledgedPawn = 0x4A8;
        inline uint64_t PlayerCameraManager = 0x4D0;
        inline uint64_t MyHUD = 0x4C8;
        inline uint64_t PlayerState = 0x418;
        inline uint64_t RootComponent = 0x308;
        inline uint64_t ControlRotation = 0x40C; // Placeholder if needed
        inline uint64_t Character = 0x438;
        inline uint64_t Pawn = 0x448;
 
        // --- 3. NAME DECRYPT PARAMS ---
        inline uint64_t DecryptNameIndexRor = 0x1;
        inline uint64_t DecryptNameIndexXorKey1 = 0x7360F24;
        inline uint64_t DecryptNameIndexXorKey2 = 0xB621EC05;
        inline uint64_t DecryptNameIndexXorKey3 = 0x1FF0000;
        inline uint64_t DecryptNameIndexRval = 0x17;
        inline uint64_t DecryptNameIndexSval = 0x7;
        inline uint64_t DecryptNameIndexDval = 0x19;
 
        // --- 4. CAMERA & HUD ---
        inline uint64_t ViewTarget = 0x1050;
        inline uint64_t CameraCacheLocation = 0xA30;
        inline uint64_t CameraCacheRotation = 0xA10;
        inline uint64_t CameraCacheFOV = 0xA2C;
        inline uint64_t SpectatorPawn = 0x760;
        inline uint64_t DefaultFOV = 0x828;
        inline uint64_t bShowMouseCursor = 0x658;
        inline uint64_t BlockInputWidgetList = 0x5B0;
        inline uint64_t WidgetStateMap = 0x538;
        inline uint64_t Visibility = 0xA9;
        inline uint64_t Minimap = 0x480;
        inline uint64_t CurrentMinimapViewScale = 0x4A4;
        inline uint64_t ScreenPosX = 0x4B8;
        inline uint64_t ScreenPosY = 0x4BC;
        inline uint64_t ScreenSize = 0x4A8;
        inline uint64_t SelectMinimapSizeIndex = 0x5C8;
        inline uint64_t Slot = 0x38;
        inline uint64_t LayoutData = 0x40;
        inline uint64_t Offsets = 0x0;
        inline uint64_t Alignment = 0x20;
 
        // --- 5. CHARACTER & MESH ---
        inline uint64_t Mesh = 0x4A0;
        inline uint64_t Mesh3P = 0x800;
        inline uint64_t ComponentLocation = 0x330;
        inline uint64_t ComponentToWorld = 0x320;
        inline uint64_t DataArray = 0xAE8;
        inline uint64_t StaticMesh = 0xAE8;
        inline uint64_t BoneCount = 0xAF0;
        inline uint64_t Eyes = 0x75C;
        inline uint64_t WorldToMap = 0xA04;
        inline uint64_t CharacterState = 0x1020;
        inline uint64_t CharacterName = 0x1D70;
        inline uint64_t CharacterMovement = 0x490;
        inline uint64_t LastUpdateVelocity = 0x3E0;
        inline uint64_t LastSubmitTime = 0x758;
        inline uint64_t LastRenderTimeOnScreen = 0x75C;
        inline uint64_t TeamNumber = 0x7C4;
        inline uint64_t LastTeamNum = 0x2A98;
        inline uint64_t SpectatedCount = 0x113C;
        inline uint64_t bAlwaysCreatePhysicsState = 0x488;
 
        // --- 6. WORLD & RADIUS ---
        inline uint64_t FeatureRepObject = 0xCF0;
        inline uint64_t SafetyZonePosition = 0xB0;
        inline uint64_t SafetyZoneRadius = 0xBC;
        inline uint64_t BlueZoneRadius = 0xCC;
        inline uint64_t BlueZonePosition = 0xC0;
        inline uint64_t NumAliveTeams = 0x480;
 
        // --- 7. HEALTH SYSTEM ---
        inline uint64_t HeaFlag = 0x3B9;
        inline uint64_t Health1 = 0xA3C;
        inline uint64_t Health2 = 0xA38;
        inline uint64_t Health3 = 0xA24;
        inline uint64_t Health4 = 0xA10;
        inline uint64_t Health5 = 0xA25;
        inline uint64_t Health6 = 0xA20;
        inline uint64_t GroggyHealth = 0x14B0;
 
        inline uint32_t HealthKey0 = 0xCEC7A593;
        inline uint32_t HealthKey1 = 0x9B63B2A7;
        inline uint32_t HealthKey2 = 0xCAD3C3A5;
        inline uint32_t HealthKey3 = 0xA738484B;
        inline uint32_t HealthKey4 = 0xCC911D0A;
        inline uint32_t HealthKey5 = 0x23DDA185;
        inline uint32_t HealthKey6 = 0x09454BC8;
        inline uint32_t HealthKey7 = 0xA521BA21;
        inline uint32_t HealthKey8 = 0x0BA17A58; 
        inline uint32_t HealthKey9 = 0xB0EFA787;
        inline uint32_t HealthKey10 = 0xE275B2BA;
        inline uint32_t HealthKey11 = 0x878ADBD0;
        inline uint32_t HealthKey12 = 0xBDCC62D5;
        inline uint32_t HealthKey13 = 0xA7934B07;
        inline uint32_t HealthKey14 = 0x4B099E38;
        inline uint32_t HealthKey15 = 0xEEDB2A7D;
 
        inline uint32_t HealthKeys[] = {
            HealthKey0, HealthKey1, HealthKey2, HealthKey3,
            HealthKey4, HealthKey5, HealthKey6, HealthKey7,
            HealthKey8, HealthKey9, HealthKey10, HealthKey11,
            HealthKey12, HealthKey13, HealthKey14, HealthKey15
        };
 
        // --- 8. INVENTORY & STATS ---
        inline uint64_t LocalPlayers = 0x124172D0; 
        inline uint64_t PlayerArray = 0x410;
        inline uint64_t AccountId = 0x810;
        inline uint64_t PlayerName = 0x420;
        inline uint64_t PlayerStatusType = 0x468;
        inline uint64_t SquadMemberIndex = 0xA1C;
        inline uint64_t PlayerStatistics = 0xA10;
        inline uint64_t DamageDealtOnEnemy = 0x804;
        inline uint64_t ping = 0x3F8;
        inline uint64_t MatchId = 0x510;
        inline uint64_t PartnerLevel = 0x716;
        inline uint64_t SurvivalTier = 0xCC8;
        inline uint64_t SurvivalLevel = 0xCCC;
        inline uint64_t PubgIdData = 0xCC0;
        inline uint64_t CharacterClanInfo = 0x838;
 
        // --- 9. WEAPONS ---
        inline uint64_t EquippedWeapons = 0x208;
        inline uint64_t WeaponProcessor = 0x968;
        inline uint64_t CurrentWeaponIndex = 0x319;
        inline uint64_t WeaponTrajectoryData = 0x11A8;
        inline uint64_t TrajectoryGravityZ = 0x106C;
        inline uint64_t FiringAttachPoint = 0x8C0;
        inline uint64_t ScopingAttachPoint = 0xB20;
        inline uint64_t TrajectoryConfig = 0x108;
        inline uint64_t BallisticCurve = 0x28;
        inline uint64_t FloatCurves = 0x38;
 
        inline uint64_t WeaponConfig_WeaponClass = 0x798;
        inline uint64_t CurrentAmmoData = 0xE68;
        inline uint64_t ElapsedCookingTime = 0xB50;
        inline uint64_t AimOffsets = 0x1AB8;
        inline uint64_t DriftOffsetVector = 0x1198;
        inline uint64_t VerticalRecovery = 0x10D8;
        inline uint64_t AttachedItems = 0x858;
        inline uint64_t WeaponAttachmentData = 0x128;
 
        // --- 10. INPUT & AIM ---
        inline uint64_t PlayerInput = 0x548;
        inline uint64_t InputAxisProperties = 0x138;
        inline uint64_t InputYawScale = 0x64C;
        inline uint64_t bIsScoping_CP = 0x85D;
        inline uint64_t bIsReloading_CP = 0x735;
        inline uint64_t RecoilADSRotation_CP = 0x824;
        inline uint64_t ControlRotation_CP = 0x64C;
        inline uint64_t LeanLeftAlpha_CP = 0x694;
        inline uint64_t LeanRightAlpha_CP = 0x698;
 
        // --- 11. ITEMS & LOOT ---
        inline uint64_t InventoryFacade = 0x1728;
        inline uint64_t Inventory = 0x400;
        inline uint64_t InventoryItems = 0x620;
        inline uint64_t InventoryItemCount = 0x628;
        inline uint64_t InventoryItemTagItemCount = 0x40;
        inline uint64_t ItemTable = 0xB0;
        inline uint64_t ItemID = 0x244;
        inline uint64_t Equipment = 0x408;
        inline uint64_t ItemsArray = 0x4F8;
        inline uint64_t DroppedItemGroup = 0x1C0;
        inline uint64_t ItemPackageItems = 0x578;
        inline uint64_t DroppedItemGroupUItem = 0x870;
        inline uint64_t DroppedItem = 0x458;
        inline uint64_t Durability = 0x1E4;
        inline uint64_t Durabilitymax = 0x1E0;
 
        // --- 12. VEHICLES ---
        inline uint64_t VehicleMovement = 0x468;
        inline uint64_t VehicleRiderComponent = 0x2050;
        inline uint64_t ReplicatedMovement = 0xD0;
        inline uint64_t LastVehiclePawn = 0x270;
        inline uint64_t SeatIndex = 0x230;
        inline uint64_t Wheels = 0x328;
        inline uint64_t WheelLocation = 0x100;
        inline uint64_t DampingRate = 0x54;
        inline uint64_t ShapeRadius = 0x48;
        inline uint64_t VehicleCommonComponent = 0xB30;
        inline uint64_t FloatingVehicleCommonComponent = 0x4D8;
        inline uint64_t VehicleFuel = 0x2E0;
        inline uint64_t VehicleFuelMax = 0x2E4;
        inline uint64_t VehicleHealth = 0x2D8;
        inline uint64_t VehicleHealthMax = 0x2DC;
 
        // --- 13. ANIMATION & ENGINE ---
        inline uint64_t AnimScriptInstance = 0xE30;
        inline uint64_t PreEvalPawnState = 0x630;
        inline uint64_t AntiCheatCharacterSyncManager = 0xD28;
        inline uint64_t PhysxSDK = 0x11B90808;
        inline uint64_t TimeSeconds = 0x810;
        inline uint64_t TimeTillExplosion = 0x824;
        inline uint64_t ExplodeState = 0x628;
        inline uint64_t TrainingMapGrid = 0x5B0;
        inline uint64_t MortarRotation = 0x520;
        inline uint64_t MortarEntity = 0x108;
        inline uint64_t MapGrid_Map = 0x4A8;
        inline uint64_t Gender = 0xAC8;
        inline uint64_t MouseX = 0x4BF5;
        inline uint64_t MouseY = 0x4BF6;
 
        // --- 14. MISC ---
        inline uint64_t AttachedStaticComponentMap = 0x1508;
        inline uint64_t StaticSockets = 0xC8;
        inline uint64_t StaticSocketName = 0x30;
        inline uint64_t StaticRelativeScale = 0x50;
        inline uint64_t StaticRelativeLocation = 0x38;
        inline uint64_t StaticRelativeRotation = 0x44;
        inline uint64_t Keys = 0x60;
 
        // --- 15. SPOOF CALL GADGETS ---
        inline uint64_t SPOOFCALL_GADGET = 0x2423775;
        inline uint64_t LineTraceSingle = 0x83153C;
        inline uint64_t HOOK = 0x11AE68E8;
        inline uint64_t HOOK_TWO = 0xCFEDBAB;
}

__forceinline uint32_t decrypt_cindex(uint32_t v) {
    return (((v ^ 0x7360F24) << 25) | ((v ^ 0x7360F24u) >> 7) & 0x1FF0000) ^ _rotr(v ^ 0x7360F24, 23) ^ 0xB621EC05;
}

struct FVector { float X, Y, Z; FVector() : X(0), Y(0), Z(0) {} FVector(float x, float y, float z) : X(x), Y(y), Z(z) {} FVector operator-(const FVector& v) const { return FVector(X - v.X, Y - v.Y, Z - v.Z); } float Dot(const FVector& v) const { return X * v.X + Y * v.Y + Z * v.Z; } };
struct FVector2D { float X, Y; };
struct FVector4 { float X, Y, Z, W; };
struct FRotator { float Pitch, Yaw, Roll; };
typedef struct { float _11, _12, _13, _14, _21, _22, _23, _24, _31, _32, _33, _34, _41, _42, _43, _44; } D3DMATRIX;
struct FTransform { FVector4 rot; FVector translation; char pad[4]; FVector scale; char pad1[4]; D3DMATRIX ToMatrixWithScale() { D3DMATRIX m; m._41 = translation.X; m._42 = translation.Y; m._43 = translation.Z; float x2 = rot.X + rot.X; float y2 = rot.Y + rot.Y; float z2 = rot.Z + rot.Z; float xx2 = rot.X * x2; float yy2 = rot.Y * y2; float zz2 = rot.Z * z2; m._11 = (1.0f - (yy2 + zz2)) * scale.X; m._22 = (1.0f - (xx2 + zz2)) * scale.Y; m._33 = (1.0f - (xx2 + yy2)) * scale.Z; float yz2 = rot.Y * z2; float wx2 = rot.W * x2; m._32 = (yz2 - wx2) * scale.Z; m._23 = (yz2 + wx2) * scale.Y; float xy2 = rot.X * y2; float wz2 = rot.W * z2; m._21 = (xy2 - wz2) * scale.Y; m._12 = (xy2 + wz2) * scale.X; float xz2 = rot.X * z2; float wy2 = rot.W * y2; m._31 = (xz2 + wy2) * scale.Z; m._13 = (xz2 - wy2) * scale.X; m._14 = 0.0f; m._24 = 0.0f; m._34 = 0.0f; m._44 = 1.0f; return m; } };

D3DMATRIX MatrixMultiplication(D3DMATRIX pM1, D3DMATRIX pM2) {
    D3DMATRIX pOut;
    pOut._11 = pM1._11 * pM2._11 + pM1._12 * pM2._21 + pM1._13 * pM2._31 + pM1._14 * pM2._41;
    pOut._12 = pM1._11 * pM2._12 + pM1._12 * pM2._22 + pM1._13 * pM2._32 + pM1._14 * pM2._42;
    pOut._13 = pM1._11 * pM2._13 + pM1._12 * pM2._23 + pM1._13 * pM2._33 + pM1._14 * pM2._43;
    pOut._14 = pM1._11 * pM2._14 + pM1._12 * pM2._24 + pM1._13 * pM2._34 + pM1._14 * pM2._44;
    pOut._21 = pM1._21 * pM2._11 + pM1._22 * pM2._21 + pM1._23 * pM2._31 + pM1._24 * pM2._41;
    pOut._22 = pM1._21 * pM2._12 + pM1._22 * pM2._22 + pM1._23 * pM2._32 + pM1._24 * pM2._42;
    pOut._23 = pM1._21 * pM2._13 + pM1._22 * pM2._23 + pM1._23 * pM2._33 + pM1._24 * pM2._43;
    pOut._24 = pM1._21 * pM2._14 + pM1._22 * pM2._24 + pM1._23 * pM2._34 + pM1._24 * pM2._44;
    pOut._31 = pM1._31 * pM2._11 + pM1._32 * pM2._21 + pM1._33 * pM2._31 + pM1._34 * pM2._41;
    pOut._32 = pM1._31 * pM2._12 + pM1._32 * pM2._22 + pM1._33 * pM2._32 + pM1._34 * pM2._42;
    pOut._33 = pM1._31 * pM2._13 + pM1._32 * pM2._23 + pM1._33 * pM2._33 + pM1._34 * pM2._43;
    pOut._34 = pM1._31 * pM2._14 + pM1._32 * pM2._24 + pM1._33 * pM2._34 + pM1._34 * pM2._44;
    pOut._41 = pM1._41 * pM2._11 + pM1._42 * pM2._21 + pM1._43 * pM2._31 + pM1._44 * pM2._41;
    pOut._42 = pM1._41 * pM2._12 + pM1._42 * pM2._22 + pM1._43 * pM2._32 + pM1._44 * pM2._42;
    pOut._43 = pM1._41 * pM2._13 + pM1._42 * pM2._23 + pM1._43 * pM2._33 + pM1._44 * pM2._43;
    pOut._44 = pM1._41 * pM2._14 + pM1._42 * pM2._24 + pM1._43 * pM2._34 + pM1._44 * pM2._44;
    return pOut;
}

class Memory {
public:
    template <typename T> static T Read(uint64_t address) { if (g_Driver && g_Driver->IsValid()) return g_Driver->Read<T>(address); return T{}; }
    static uint64_t DecryptPtr(uint64_t ptr) { return ptr; }
};

FVector GetBoneLocation(uint64_t mesh, int id) {
    uint64_t boneArray = Memory::Read<uint64_t>(mesh + TargetApp::DataArray);
    if (!boneArray) boneArray = Memory::Read<uint64_t>(mesh + TargetApp::StaticMesh);
    FTransform bone = Memory::Read<FTransform>(boneArray + (id * 0x30));
    FTransform compToWorld = Memory::Read<FTransform>(mesh + TargetApp::ComponentToWorld);
    D3DMATRIX matrix = MatrixMultiplication(bone.ToMatrixWithScale(), compToWorld.ToMatrixWithScale());
    return FVector(matrix._41, matrix._42, matrix._43);
}

bool WorldToScreen(FVector WorldLocation, FVector CameraLocation, FRotator CameraRotation, float FOV, FVector2D& ScreenLocation, int Width, int Height) {
    float radPitch = (CameraRotation.Pitch * M_PI / 180.f); float radYaw = (CameraRotation.Yaw * M_PI / 180.f); float radRoll = (CameraRotation.Roll * M_PI / 180.f);
    float SP = sinf(radPitch); float CP = cosf(radPitch); float SY = sinf(radYaw); float CY = cosf(radYaw); float SR = sinf(radRoll); float CR = cosf(radRoll);
    D3DMATRIX m;
    m._11 = CP * CY; m._12 = CP * SY; m._13 = SP; m._14 = 0.f;
    m._21 = SR * SP * CY - CR * SY; m._22 = SR * SP * SY + CR * CY; m._23 = -SR * CP; m._24 = 0.f;
    m._31 = -(CR * SP * CY + SR * SY); m._32 = CY * SR - CR * SP * SY; m._33 = CR * CP; m._34 = 0.f;
    m._41 = 0; m._42 = 0; m._43 = 0; m._44 = 1.f;
    FVector vAxisX(m._11, m._12, m._13), vAxisY(m._21, m._22, m._23), vAxisZ(m._31, m._32, m._33);
    FVector vDelta = WorldLocation - CameraLocation;
    FVector vTransformed = FVector(vDelta.Dot(vAxisY), vDelta.Dot(vAxisZ), vDelta.Dot(vAxisX));
    if (vTransformed.Z < 1.f) vTransformed.Z = 1.f;
    float ScreenCenterX = Width / 2.0f, ScreenCenterY = Height / 2.0f;
    ScreenLocation.X = ScreenCenterX + vTransformed.X * (ScreenCenterX / tanf(FOV * (float)M_PI / 360.f)) / vTransformed.Z;
    ScreenLocation.Y = ScreenCenterY - vTransformed.Y * (ScreenCenterX / tanf(FOV * (float)M_PI / 360.f)) / vTransformed.Z;
    return true;
}

void RunAutomation(uint64_t baseAddress, int screenWidth, int screenHeight, float fovRadius, float smoothing) {
    uint64_t uWorld = Memory::DecryptPtr(Memory::Read<uint64_t>(baseAddress + TargetApp::UWorld));
    if (!uWorld) return;
    uint64_t gameInstance = Memory::DecryptPtr(Memory::Read<uint64_t>(uWorld + TargetApp::GameInstance));
    uint64_t localPlayerArray = Memory::Read<uint64_t>(gameInstance + 0x38); 
    uint64_t localPlayer = Memory::DecryptPtr(Memory::Read<uint64_t>(localPlayerArray)); 
    uint64_t playerController = Memory::DecryptPtr(Memory::Read<uint64_t>(localPlayer + TargetApp::PlayerController));
    uint64_t localPawn = Memory::DecryptPtr(Memory::Read<uint64_t>(playerController + TargetApp::AcknowledgedPawn));
    uint64_t cameraManager = Memory::DecryptPtr(Memory::Read<uint64_t>(playerController + TargetApp::PlayerCameraManager));
    FVector camLoc = Memory::Read<FVector>(cameraManager + TargetApp::CameraCacheLocation);
    FRotator camRot = Memory::Read<FRotator>(cameraManager + TargetApp::CameraCacheRotation);
    float fov = Memory::Read<float>(cameraManager + TargetApp::CameraCacheFOV);
    uint64_t currentLevel = Memory::DecryptPtr(Memory::Read<uint64_t>(uWorld + TargetApp::CurrentLevel));
    uint64_t actorsArray = Memory::Read<uint64_t>(currentLevel + TargetApp::Actors);
    int actorsCount = Memory::Read<int>(currentLevel + TargetApp::Actors + 0x8);
    int myTeam = Memory::Read<int>(localPawn + TargetApp::TeamNumber);
    float closestDist = FLT_MAX; FVector2D bestTarget = { 0, 0 }; FVector2D center = { screenWidth / 2.0f, screenHeight / 2.0f };
    for (int i = 0; i < actorsCount; i++) {
        uint64_t actor = Memory::DecryptPtr(Memory::Read<uint64_t>(actorsArray + (i * 0x8)));
        if (!actor || actor == localPawn) continue;
        uint64_t mesh = Memory::DecryptPtr(Memory::Read<uint64_t>(actor + TargetApp::Mesh));
        if (!mesh) continue;
        if (Memory::Read<int>(actor + TargetApp::TeamNumber) == myTeam) continue;
        if (Memory::Read<float>(actor + TargetApp::LastSubmitTime) == 0.f) continue; 
        FVector headPos = GetBoneLocation(mesh, 15); FVector2D screenPos;
        if (WorldToScreen(headPos, camLoc, camRot, fov, screenPos, screenWidth, screenHeight)) {
            float dist = sqrtf(powf(screenPos.X - center.X, 2) + powf(screenPos.Y - center.Y, 2));
            if (dist < closestDist && dist < fovRadius) { closestDist = dist; bestTarget = screenPos; }
        }
    }
    if (bestTarget.X != 0 && (GetAsyncKeyState(VK_RBUTTON) & 0x8000)) {
        if (g_Driver && g_Driver->IsValid()) {
            // Apply smoothing and limit max delta to avoid jittering
            float deltaX = (bestTarget.X - center.X) / smoothing;
            float deltaY = (bestTarget.Y - center.Y) / smoothing;
            
            // Cap the maximum movement per tick
            float maxDelta = 50.0f;
            if (deltaX > maxDelta) deltaX = maxDelta;
            if (deltaX < -maxDelta) deltaX = -maxDelta;
            if (deltaY > maxDelta) deltaY = maxDelta;
            if (deltaY < -maxDelta) deltaY = -maxDelta;
            
            g_Driver->MoveMouse((long)deltaX, (long)deltaY);
        }
    }
}

DWORD GetProcessIdByName(const char* processName) {
    PROCESSENTRY32W pe32; pe32.dwSize = sizeof(PROCESSENTRY32W);
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (Process32FirstW(hSnapshot, &pe32)) {
        do { 
            // Secure wide to ascii conversion for comparison
            char currentProcessName[MAX_PATH];
            WideCharToMultiByte(CP_ACP, 0, pe32.szExeFile, -1, currentProcessName, MAX_PATH, NULL, NULL);
            if (strcmp(currentProcessName, processName) == 0) { 
                CloseHandle(hSnapshot); 
                return pe32.th32ProcessID; 
            } 
        } while (Process32NextW(hSnapshot, &pe32));
    }
    CloseHandle(hSnapshot); return 0;
}

int main() {
    // ShowWindow(GetConsoleWindow(), SW_HIDE); // Ini yang bikin CMD lu ngilang (ke-hide)
    JunkMutation_1();
    DWORD pid = 0;
    while (!(pid = GetProcessIdByName(_S("target_process.exe")))) Sleep(1000);

    g_Driver = new Driver(pid);
    if (!g_Driver->IsValid()) {
        delete g_Driver;
        return 1;
    }

    uint64_t tslGameBase = g_Driver->GetBaseAddress();
    if (!tslGameBase) {
        delete g_Driver;
        return 1;
    }
    
    // Dynamic screen resolution
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    float dynamicFov = screenWidth * 0.08f; // Roughly 150px on 1080p, scales to other res
    
    while (true) {
        RunAutomation(tslGameBase, screenWidth, screenHeight, dynamicFov, 5.0f);
        Sleep(1); // Anti-CPU hog
    }
    
    delete g_Driver;
    return 0;
}

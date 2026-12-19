#include <windows.h>
#include <cstdio>

void PatchBytes(DWORD address, const BYTE* data, size_t size) {
    DWORD oldProtect;
    VirtualProtect((LPVOID)address, size, PAGE_EXECUTE_READWRITE, &oldProtect);
    memcpy((LPVOID)address, data, size);
    VirtualProtect((LPVOID)address, size, oldProtect, &oldProtect);
}

void NopMemory(DWORD address, size_t size) {
    DWORD oldProtect;
    VirtualProtect((LPVOID)address, size, PAGE_EXECUTE_READWRITE, &oldProtect);
    memset((LPVOID)address, 0x90, size);
    VirtualProtect((LPVOID)address, size, oldProtect, &oldProtect);
}

template <typename T>
void WriteValue(DWORD address, T value) {
    DWORD oldProtect;
    VirtualProtect((LPVOID)address, sizeof(T), PAGE_EXECUTE_READWRITE, &oldProtect);
    *(T*)address = value;
    VirtualProtect((LPVOID)address, sizeof(T), oldProtect, &oldProtect);
}

int bForceResolution = 1;
int iWidth = 1280;
int iHeight = 720;
int bDisableNoise = 1;
int bDisableExecutionFilter = 1;
int bDisableCameraShake = 1;
int bDisableShadows = 1;
float fDrawDistanceMultiplier = 0.60f;

void LoadConfig() {
    char iniPath[MAX_PATH];
    GetFullPathNameA("MH2PotatoBooster.ini", MAX_PATH, iniPath, NULL);

    bForceResolution = GetPrivateProfileIntA("Display", "bForceResolution", 1, iniPath);
    iWidth = GetPrivateProfileIntA("Display", "iWidth", 1280, iniPath);
    iHeight = GetPrivateProfileIntA("Display", "iHeight", 720, iniPath);

    bDisableNoise = GetPrivateProfileIntA("VisualCleanup", "bDisableNoise", 1, iniPath);
    bDisableExecutionFilter = GetPrivateProfileIntA("VisualCleanup", "bDisableExecutionFilter", 1, iniPath);
    bDisableCameraShake = GetPrivateProfileIntA("VisualCleanup", "bDisableCameraShake", 1, iniPath);

    bDisableShadows = GetPrivateProfileIntA("Performance", "bDisableShadows", 1, iniPath);

    char buffer[32];
    GetPrivateProfileStringA("Performance", "fDrawDistanceMultiplier", "0.60", buffer, sizeof(buffer), iniPath);
    fDrawDistanceMultiplier = (float)atof(buffer);
}

void ApplyPotatoPatches() {
    if (bForceResolution) {
        // WriteValue<int>(0x00000000, iWidth);
        // WriteValue<int>(0x00000000, iHeight);
    }

    if (bDisableNoise) {
        // NopMemory(0x00000000, 5);
    }

    if (bDisableExecutionFilter) {
        // NopMemory(0x00000000, 5);
    }

    if (bDisableShadows) {
        // NopMemory(0x00000000, 5);
    }

    if (fDrawDistanceMultiplier > 0.1f && fDrawDistanceMultiplier < 1.0f) {
        // float* pFarClip = (float*)0x00000000;
        // WriteValue<float>((DWORD)pFarClip, (*pFarClip) * fDrawDistanceMultiplier);
    }
}

DWORD WINAPI InitThread(LPVOID lpReserved) {
    Sleep(1500);
    LoadConfig();
    ApplyPotatoPatches();
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    if (ul_reason_for_call == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        CreateThread(NULL, 0, InitThread, NULL, 0, NULL);
    }
    return TRUE;
}

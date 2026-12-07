// SA Damage Multiplier - GTA San Andreas 1.0 US (ASI, Win32/x86)
// Autonomo: usa apenas MinHook. Multiplica o dano que o JOGADOR causa.

#include <windows.h>
#include <string>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <cstdio>
#include <cstdarg>

#include "MinHook.h"

// ---- Enderecos do GTA SA 1.0 US (do Plugin-SDK) ----
static const uintptr_t ADDR_COMPUTE_DAMAGE_RESPONSE = 0x4B5AC0; // CPedDamageResponseCalculator::ComputeDamageResponse
static const uintptr_t ADDR_PLAYERS                 = 0xB7CD98; // CWorld::Players (array de CPlayerInfo)
static const uintptr_t ADDR_PLAYER_IN_FOCUS         = 0xB7CD74; // CWorld::PlayerInFocus
static const size_t    SIZEOF_PLAYERINFO            = 0x190;
static const uintptr_t ADDR_VERSION_CHECK           = 0x82457C; // marcador da versao 1.0 US

// ---- Layout de CPedDamageResponseCalculator ----
struct DamageCalc {
    void*  m_pDamager;       // +0x00 CEntity*
    float  m_fDamageFactor;  // +0x04
    int    m_pedPieceType;   // +0x08
    int    m_weaponType;     // +0x0C
    bool   m_bSpeak;         // +0x10
};

struct DamageConfig {
    bool  enabled       = true;
    float multiplier    = 10.0f;
    float maxMultiplier = 100.0f;
    bool  firearms      = true;
    bool  melee         = true;
    bool  explosives    = true;
    bool  environmental = false;
    bool  logEnabled    = true;
};

static DamageConfig g_Config;
static HMODULE      g_hModule = nullptr;
static std::string  g_BaseDir;

static void Log(const char* fmt, ...) {
    if (!g_Config.logEnabled) return;
    std::string path = g_BaseDir + "SA_DamageMultiplier.log";
    FILE* f = fopen(path.c_str(), "a");
    if (!f) return;
    va_list args;
    va_start(args, fmt);
    vfprintf(f, fmt, args);
    va_end(args);
    fputc('\n', f);
    fclose(f);
}

static std::string GetBaseDir() {
    char path[MAX_PATH];
    GetModuleFileNameA(g_hModule, path, MAX_PATH);
    std::string p(path);
    size_t sep = p.find_last_of("\\/");
    if (sep != std::string::npos) p.resize(sep + 1);
    return p;
}

static float ReadFloat(const char* sec, const char* key, float def, const char* path) {
    char buf[64];
    GetPrivateProfileStringA(sec, key, "", buf, sizeof(buf), path);
    if (buf[0] == '\0') return def;
    try {
        float v = std::stof(buf);
        return std::isfinite(v) ? v : def;
    } catch (...) {
        return def;
    }
}

static bool ReadBool(const char* sec, const char* key, int def, const char* path) {
    return GetPrivateProfileIntA(sec, key, def, path) != 0;
}

static void LoadConfig() {
    g_BaseDir = GetBaseDir();
    std::string ini = g_BaseDir + "SA_DamageMultiplier.ini";
    const char* p = ini.c_str();

    g_Config.enabled       = ReadBool("Damage", "Enabled", 1, p);
    g_Config.maxMultiplier = std::clamp(ReadFloat("Damage", "MaxMultiplier", 10.0f, p), 0.1f, 100.0f);
    g_Config.multiplier    = std::clamp(ReadFloat("Damage", "Multiplier", 2.0f, p), 0.1f, g_Config.maxMultiplier);
    g_Config.firearms      = ReadBool("AffectedDamage", "Firearms", 1, p);
    g_Config.melee         = ReadBool("AffectedDamage", "Melee", 1, p);
    g_Config.explosives    = ReadBool("AffectedDamage", "Explosives", 1, p);
    g_Config.environmental = ReadBool("AffectedDamage", "Environmental", 0, p);
    g_Config.logEnabled    = ReadBool("General", "LogEnabled", 1, p);
}

static void* GetPlayerPed() {
    __try {
        unsigned char idx = *(unsigned char*)ADDR_PLAYER_IN_FOCUS;
        if (idx > 1) return nullptr;
        return *(void**)(ADDR_PLAYERS + idx * SIZEOF_PLAYERINFO);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return nullptr;
    }
}

enum class DamageClass { None, Melee, Firearm, Explosive, Environmental };

static DamageClass Classify(int w) {
    if (w >= 0 && w <= 15)  return DamageClass::Melee;
    if (w == 16 || w == 18 || w == 19 || w == 20 || w == 39 || w == 51)
                            return DamageClass::Explosive;
    if (w >= 22 && w <= 38) return DamageClass::Firearm;
    if (w == 52)            return DamageClass::Firearm;
    if (w == 49 || w == 50 || w == 53 || w == 54)
                            return DamageClass::Environmental;
    return DamageClass::None;
}

static bool ShouldMultiply(const DamageCalc* calc, void* victim) {
    if (!g_Config.enabled || std::fabs(g_Config.multiplier - 1.0f) < 0.001f) return false;

    void* player = GetPlayerPed();
    if (!player) return false;
    if (calc->m_pDamager != player) return false; // so dano causado pelo jogador
    if (victim == player) return false;           // nunca no proprio jogador

    switch (Classify(calc->m_weaponType)) {
        case DamageClass::Melee:         return g_Config.melee;
        case DamageClass::Firearm:       return g_Config.firearms;
        case DamageClass::Explosive:     return g_Config.explosives;
        case DamageClass::Environmental: return g_Config.environmental;
        default:                         return false;
    }
}

typedef void(__thiscall* ComputeFn)(DamageCalc*, void*, void*, bool);
static ComputeFn g_Original = nullptr;

static void __fastcall HookedCompute(DamageCalc* self, void* /*edx*/,
                                     void* ped, void* response, bool speak) {
    __try {
        if (self && ShouldMultiply(self, ped))
            self->m_fDamageFactor *= g_Config.multiplier;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
    }
    g_Original(self, ped, response, speak);
}

static void InstallHook() {
    unsigned short ver = 0;
    __try { ver = *(unsigned short*)ADDR_VERSION_CHECK; } __except (EXCEPTION_EXECUTE_HANDLER) {}
    Log("Marcador de versao em 0x%X = 0x%X (esperado 0x94BF para 1.0 US)", (unsigned)ADDR_VERSION_CHECK, (unsigned)ver);

    if (MH_Initialize() != MH_OK) { Log("Falha: MH_Initialize"); return; }

    MH_STATUS s = MH_CreateHook((LPVOID)ADDR_COMPUTE_DAMAGE_RESPONSE, (LPVOID)&HookedCompute,
                                reinterpret_cast<LPVOID*>(&g_Original));
    if (s != MH_OK) { Log("Falha: MH_CreateHook (%d)", (int)s); return; }

    s = MH_EnableHook((LPVOID)ADDR_COMPUTE_DAMAGE_RESPONSE);
    if (s != MH_OK) { Log("Falha: MH_EnableHook (%d)", (int)s); return; }

    Log("Hook instalado. Multiplicador = %.2f", g_Config.multiplier);
}

BOOL WINAPI DllMain(HMODULE hModule, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_hModule = hModule;
        DisableThreadLibraryCalls(hModule);
        LoadConfig();
        InstallHook();
    } else if (reason == DLL_PROCESS_DETACH) {
        MH_DisableHook(MH_ALL_HOOKS);
        MH_Uninitialize();
    }
    return TRUE;
}

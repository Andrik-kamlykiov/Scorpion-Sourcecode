#include <windows.h>
#include <tlhelp32.h>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <cstdio>
#include <iterator>

typedef void* lua_State;
typedef int (*lua_CFunction)(lua_State*);
typedef int (*lua_pcall_t)(lua_State*, int, int, int);
typedef int (*luaL_loadbuffer_t)(lua_State*, const char*, size_t, const char*);
typedef void (*lua_pushcclosure_t)(lua_State*, lua_CFunction, int);
typedef void (*lua_setfield_t)(lua_State*, int, const char*);
typedef void (*lua_createtable_t)(lua_State*, int, int);
typedef void (*lua_settop_t)(lua_State*, int);
typedef double (*lua_tonumber_t)(lua_State*, int);
typedef const char* (*lua_tolstring_t)(lua_State*, int, size_t*);
typedef void (*lua_pushstring_t)(lua_State*, const char*);
typedef void (*lua_pushnumber_t)(lua_State*, double);
typedef void (*lua_pushnil_t)(lua_State*);

static HMODULE realVer = nullptr;
static FARPROC fnVer[17] = { 0 };

static void LoadRealVersion() {
    if (realVer) return;
    char sysDir[MAX_PATH];
    GetSystemDirectoryA(sysDir, MAX_PATH);
    std::string path = std::string(sysDir) + "\\version.dll";
    realVer = LoadLibraryA(path.c_str());
    if (!realVer) return;
    const char* names[17] = {
        "GetFileVersionInfoA", "GetFileVersionInfoByHandle", "GetFileVersionInfoExA",
        "GetFileVersionInfoExW", "GetFileVersionInfoSizeA", "GetFileVersionInfoSizeExA",
        "GetFileVersionInfoSizeExW", "GetFileVersionInfoSizeW", "GetFileVersionInfoW",
        "VerFindFileA", "VerFindFileW", "VerInstallFileA", "VerInstallFileW",
        "VerLanguageNameA", "VerLanguageNameW", "VerQueryValueA", "VerQueryValueW"
    };
    for (int i = 0; i < 17; ++i) fnVer[i] = GetProcAddress(realVer, names[i]);
}

extern "C" {
__declspec(dllexport) BOOL WINAPI GetFileVersionInfoA(LPCSTR a, DWORD b, DWORD c, LPVOID d) { LoadRealVersion(); return fnVer[0] ? ((BOOL(WINAPI*)(LPCSTR,DWORD,DWORD,LPVOID))fnVer[0])(a,b,c,d) : FALSE; }
__declspec(dllexport) int WINAPI GetFileVersionInfoByHandle(int a, HANDLE b, LPVOID c, LPVOID d) { LoadRealVersion(); return fnVer[1] ? ((int(WINAPI*)(int,HANDLE,LPVOID,LPVOID))fnVer[1])(a,b,c,d) : 0; }
__declspec(dllexport) BOOL WINAPI GetFileVersionInfoExA(DWORD a, LPCSTR b, DWORD c, DWORD d, LPVOID e) { LoadRealVersion(); return fnVer[2] ? ((BOOL(WINAPI*)(DWORD,LPCSTR,DWORD,DWORD,LPVOID))fnVer[2])(a,b,c,d,e) : FALSE; }
__declspec(dllexport) BOOL WINAPI GetFileVersionInfoExW(DWORD a, LPCWSTR b, DWORD c, DWORD d, LPVOID e) { LoadRealVersion(); return fnVer[3] ? ((BOOL(WINAPI*)(DWORD,LPCWSTR,DWORD,DWORD,LPVOID))fnVer[3])(a,b,c,d,e) : FALSE; }
__declspec(dllexport) DWORD WINAPI GetFileVersionInfoSizeA(LPCSTR a, LPDWORD b) { LoadRealVersion(); return fnVer[4] ? ((DWORD(WINAPI*)(LPCSTR,LPDWORD))fnVer[4])(a,b) : 0; }
__declspec(dllexport) DWORD WINAPI GetFileVersionInfoSizeExA(DWORD a, LPCSTR b, LPDWORD c) { LoadRealVersion(); return fnVer[5] ? ((DWORD(WINAPI*)(DWORD,LPCSTR,LPDWORD))fnVer[5])(a,b,c) : 0; }
__declspec(dllexport) DWORD WINAPI GetFileVersionInfoSizeExW(DWORD a, LPCWSTR b, LPDWORD c) { LoadRealVersion(); return fnVer[6] ? ((DWORD(WINAPI*)(DWORD,LPCWSTR,LPDWORD))fnVer[6])(a,b,c) : 0; }
__declspec(dllexport) DWORD WINAPI GetFileVersionInfoSizeW(LPCWSTR a, LPDWORD b) { LoadRealVersion(); return fnVer[7] ? ((DWORD(WINAPI*)(LPCWSTR,LPDWORD))fnVer[7])(a,b) : 0; }
__declspec(dllexport) BOOL WINAPI GetFileVersionInfoW(LPCWSTR a, DWORD b, DWORD c, LPVOID d) { LoadRealVersion(); return fnVer[8] ? ((BOOL(WINAPI*)(LPCWSTR,DWORD,DWORD,LPVOID))fnVer[8])(a,b,c,d) : FALSE; }
__declspec(dllexport) DWORD WINAPI VerFindFileA(DWORD a, LPSTR b, LPSTR c, LPSTR d, LPSTR e, PUINT f, LPSTR g, PUINT h) { LoadRealVersion(); return fnVer[9] ? ((DWORD(WINAPI*)(DWORD,LPSTR,LPSTR,LPSTR,LPSTR,PUINT,LPSTR,PUINT))fnVer[9])(a,b,c,d,e,f,g,h) : 0; }
__declspec(dllexport) DWORD WINAPI VerFindFileW(DWORD a, LPWSTR b, LPWSTR c, LPWSTR d, LPWSTR e, PUINT f, LPWSTR g, PUINT h) { LoadRealVersion(); return fnVer[10] ? ((DWORD(WINAPI*)(DWORD,LPWSTR,LPWSTR,LPWSTR,LPWSTR,PUINT,LPWSTR,PUINT))fnVer[10])(a,b,c,d,e,f,g,h) : 0; }
__declspec(dllexport) DWORD WINAPI VerInstallFileA(DWORD a, LPSTR b, LPSTR c, LPSTR d, LPSTR e, LPSTR f, LPSTR g, PUINT h) { LoadRealVersion(); return fnVer[11] ? ((DWORD(WINAPI*)(DWORD,LPSTR,LPSTR,LPSTR,LPSTR,LPSTR,LPSTR,PUINT))fnVer[11])(a,b,c,d,e,f,g,h) : 0; }
__declspec(dllexport) DWORD WINAPI VerInstallFileW(DWORD a, LPWSTR b, LPWSTR c, LPWSTR d, LPWSTR e, LPWSTR f, LPWSTR g, PUINT h) { LoadRealVersion(); return fnVer[12] ? ((DWORD(WINAPI*)(DWORD,LPWSTR,LPWSTR,LPWSTR,LPWSTR,LPWSTR,LPWSTR,PUINT))fnVer[12])(a,b,c,d,e,f,g,h) : 0; }
__declspec(dllexport) DWORD WINAPI VerLanguageNameA(DWORD a, LPSTR b, DWORD c) { LoadRealVersion(); return fnVer[13] ? ((DWORD(WINAPI*)(DWORD,LPSTR,DWORD))fnVer[13])(a,b,c) : 0; }
__declspec(dllexport) DWORD WINAPI VerLanguageNameW(DWORD a, LPWSTR b, DWORD c) { LoadRealVersion(); return fnVer[14] ? ((DWORD(WINAPI*)(DWORD,LPWSTR,DWORD))fnVer[14])(a,b,c) : 0; }
__declspec(dllexport) BOOL WINAPI VerQueryValueA(LPCVOID a, LPCSTR b, LPVOID* c, PUINT d) { LoadRealVersion(); return fnVer[15] ? ((BOOL(WINAPI*)(LPCVOID,LPCSTR,LPVOID*,PUINT))fnVer[15])(a,b,c,d) : FALSE; }
__declspec(dllexport) BOOL WINAPI VerQueryValueW(LPCVOID a, LPCWSTR b, LPVOID* c, PUINT d) { LoadRealVersion(); return fnVer[16] ? ((BOOL(WINAPI*)(LPCVOID,LPCWSTR,LPVOID*,PUINT))fnVer[16])(a,b,c,d) : FALSE; }
}

static lua_pcall_t orig_pcall;
static luaL_loadbuffer_t p_loadbuf;
static lua_pushcclosure_t p_pushcc;
static lua_setfield_t p_setfield;
static lua_createtable_t p_createtable;
static lua_settop_t p_settop;
static lua_tonumber_t p_tonum;
static lua_tolstring_t p_tolstr;
static lua_pushstring_t p_pushstr;
static lua_pushnumber_t p_pushnum;
static lua_pushnil_t p_pushnil;

static CRITICAL_SECTION lock;
static bool loaded = false;
static uint8_t orig[16], patch[16];
static size_t hSize = 0;

static std::string GetBaseDir() {
    static std::string base;
    if (!base.empty()) return base;
    static int anchor = 0;
    HMODULE hm = nullptr;
    GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                       GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCSTR)&anchor, &hm);
    char buf[MAX_PATH];
    DWORD len = GetModuleFileNameA(hm, buf, MAX_PATH);
    std::string full(buf, len);
    size_t pos = full.find_last_of("\\/");
    base = (pos != std::string::npos) ? full.substr(0, pos + 1) : "";
    return base;
}

static void Log(const std::string& s) {
    std::string dir = GetBaseDir() + "Scorpion";
    CreateDirectoryA(dir.c_str(), 0);
    std::ofstream f(dir + "\\scorpion.log", std::ios::app);
    if (f) f << s << "\n";
}

static bool ParseHex(const std::string& s, std::vector<uint8_t>& b, std::vector<bool>& m) {
    std::istringstream iss(s);
    std::string t;
    while (iss >> t) {
        if (t == "?" || t == "??") { b.push_back(0); m.push_back(false); }
        else {
            try { b.push_back((uint8_t)std::stoul(t, 0, 16)); m.push_back(true); }
            catch (...) { return false; }
        }
    }
    return !b.empty();
}

static int __cdecl l_log(lua_State* L) {
    size_t n = 0;
    const char* s = p_tolstr(L, 1, &n);
    if (s) Log("[Mod] " + std::string(s, n));
    return 0;
}

static int __cdecl l_patch_double(lua_State* L) {
    double oldV = p_tonum(L, 1), newV = p_tonum(L, 2);
    if (oldV == newV) { p_pushnum(L, 0); return 1; }
    int cnt = 0;
    SYSTEM_INFO si; GetSystemInfo(&si);
    uintptr_t a = (uintptr_t)si.lpMinimumApplicationAddress;
    uintptr_t mx = (uintptr_t)si.lpMaximumApplicationAddress;
    MEMORY_BASIC_INFORMATION mbi;
    while (a < mx) {
        if (VirtualQuery((LPCVOID)a, &mbi, sizeof(mbi)) == sizeof(mbi)) {
            DWORD prot = mbi.Protect & 0xFF;
            bool writable = (prot == PAGE_READWRITE || prot == PAGE_EXECUTE_READWRITE ||
                             prot == PAGE_WRITECOPY || prot == PAGE_EXECUTE_WRITECOPY);
            bool guard = (mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) != 0;
            if (mbi.State == MEM_COMMIT && writable && !guard && mbi.RegionSize >= 24) {
                uintptr_t st = (uintptr_t)mbi.BaseAddress + 8;
                uintptr_t en = (uintptr_t)mbi.BaseAddress + mbi.RegionSize - 16;
                for (uintptr_t p = st; p <= en; ++p) {
                    double v, pr, nx;
                    memcpy(&v, (void*)p, 8);
                    if (v == oldV) {
                        memcpy(&pr, (void*)(p - 8), 8);
                        memcpy(&nx, (void*)(p + 8), 8);
                        if ((pr >= 0 && pr <= 100) || (nx >= 0 && nx <= 100)) {
                            memcpy((void*)p, &newV, 8);
                            ++cnt;
                        }
                    }
                }
            }
            a += mbi.RegionSize;
        } else a += 0x1000;
    }
    p_pushnum(L, cnt);
    return 1;
}

static int __cdecl l_scan_bytes(lua_State* L) {
    size_t n = 0;
    const char* s = p_tolstr(L, 1, &n);
    std::vector<uint8_t> pat; std::vector<bool> msk;
    if (!s || !ParseHex(std::string(s, n), pat, msk)) { p_pushnil(L); return 1; }
    SYSTEM_INFO si; GetSystemInfo(&si);
    uintptr_t a = (uintptr_t)si.lpMinimumApplicationAddress;
    uintptr_t mx = (uintptr_t)si.lpMaximumApplicationAddress;
    MEMORY_BASIC_INFORMATION mbi;
    while (a < mx) {
        if (VirtualQuery((LPCVOID)a, &mbi, sizeof(mbi)) == sizeof(mbi)) {
            bool ok = (mbi.Protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_EXECUTE_READ |
                                      PAGE_EXECUTE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_WRITECOPY))
                      && !(mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS));
            if (mbi.State == MEM_COMMIT && ok && mbi.RegionSize >= pat.size()) {
                uint8_t* b = (uint8_t*)mbi.BaseAddress;
                for (size_t i = 0; i <= mbi.RegionSize - pat.size(); ++i) {
                    bool hit = true;
                    for (size_t j = 0; j < pat.size(); ++j)
                        if (msk[j] && b[i + j] != pat[j]) { hit = false; break; }
                    if (hit) { p_pushnum(L, (double)(uintptr_t)(b + i)); return 1; }
                }
            }
            a += mbi.RegionSize;
        } else a += 0x1000;
    }
    p_pushnil(L);
    return 1;
}

static int __cdecl l_write_bytes(lua_State* L) {
    uintptr_t addr = (uintptr_t)p_tonum(L, 1);
    size_t n = 0; const char* s = p_tolstr(L, 2, &n);
    std::vector<uint8_t> b; std::vector<bool> m; DWORD op;
    if (addr && s && ParseHex(std::string(s, n), b, m) && !b.empty() &&
        VirtualProtect((LPVOID)addr, b.size(), PAGE_EXECUTE_READWRITE, &op)) {
        memcpy((void*)addr, b.data(), b.size());
        VirtualProtect((LPVOID)addr, b.size(), op, &op);
        FlushInstructionCache(GetCurrentProcess(), (LPCVOID)addr, b.size());
        p_pushnum(L, 1);
    } else p_pushnum(L, 0);
    return 1;
}

static int __cdecl l_read_bytes(lua_State* L) {
    uintptr_t addr = (uintptr_t)p_tonum(L, 1);
    size_t cnt = (size_t)p_tonum(L, 2);
    MEMORY_BASIC_INFORMATION mbi;
    if (!addr || !cnt || cnt > 4096) { p_pushnil(L); return 1; }
    if (VirtualQuery((LPCVOID)addr, &mbi, sizeof(mbi)) != sizeof(mbi) ||
        mbi.State != MEM_COMMIT) { p_pushnil(L); return 1; }
    uintptr_t end = (uintptr_t)mbi.BaseAddress + mbi.RegionSize;
    if (addr + cnt > end) cnt = end - addr;
    if (!cnt) { p_pushnil(L); return 1; }
    std::string out; out.reserve(cnt * 3);
    char buf[8];
    for (size_t i = 0; i < cnt; ++i) {
        snprintf(buf, sizeof(buf), i ? " %02X" : "%02X", ((uint8_t*)addr)[i]);
        out += buf;
    }
    p_pushstr(L, out.c_str());
    return 1;
}

static const char* BOOT_LUA = R"LUA(
if scorpion and not scorpion._init then
  scorpion._init, scorpion._cb, scorpion._mods, scorpion._curLimit = true, {}, {}, 33.0
  scorpion._booted = false
  function scorpion.on_ready(f)
    if type(f) ~= "function" then return end
    if scorpion._booted then
      local ok, e = pcall(f)
      if not ok then scorpion.log("Err: " .. tostring(e)) end
    else
      table.insert(scorpion._cb, f)
    end
  end
  function scorpion.register_mod(m)
    if type(m) == "table" and m.id then
      scorpion._mods[m.id] = m
      scorpion.log("Registered: " .. tostring(m.id))
    end
  end
  function scorpion.get_mod(id) return scorpion._mods[id] end
  function scorpion.set_pbasic_limit(n)
    local c = scorpion.patch_double(scorpion._curLimit, n)
    if c > 0 then scorpion._curLimit = n end
    return c
  end
  function scorpion._run_ready()
    scorpion._booted = true
    local cbs = scorpion._cb
    scorpion._cb = {}
    for _, f in ipairs(cbs) do
      local ok, e = pcall(f)
      if not ok then scorpion.log("Err: " .. tostring(e)) end
    end
  end
end
)LUA";

static void LoadMods(lua_State* L) {
    std::string bDir   = GetBaseDir();
    std::string root   = bDir + "Scorpion";
    std::string modDir = root + "\\mods";
    CreateDirectoryA(root.c_str(), 0);
    CreateDirectoryA(modDir.c_str(), 0);

    p_createtable(L, 0, 8);
    p_pushstr(L, "1.0.0"); p_setfield(L, -2, "version");
#ifdef _WIN64
    p_pushstr(L, "x64");
#else
    p_pushstr(L, "x86");
#endif
    p_setfield(L, -2, "arch");
    p_pushcc(L, l_log, 0);          p_setfield(L, -2, "log");
    p_pushcc(L, l_patch_double, 0); p_setfield(L, -2, "patch_double");
    p_pushcc(L, l_scan_bytes, 0);   p_setfield(L, -2, "scan_bytes");
    p_pushcc(L, l_write_bytes, 0);  p_setfield(L, -2, "write_bytes");
    p_pushcc(L, l_read_bytes, 0);   p_setfield(L, -2, "read_bytes");
    p_setfield(L, -10002, "scorpion");

    if (p_loadbuf(L, BOOT_LUA, strlen(BOOT_LUA), "core") != 0 ||
        orig_pcall(L, 0, 0, 0) != 0) {
        size_t l = 0; const char* e = p_tolstr(L, -1, &l);
        Log("[Scorpion] core error: " + std::string(e ? e : "", e ? l : 0));
        p_settop(L, -2);
        return;
    }

    std::vector<std::string> files;
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA((modDir + "\\*.lua").c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                files.push_back(fd.cFileName);
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }

    if (files.empty()) { Log("[Scorpion] No mods found in " + modDir); return; }
    std::sort(files.begin(), files.end());

    for (const auto& fn : files) {
        std::ifstream f(modDir + "\\" + fn, std::ios::binary);
        if (!f) { Log("[Scorpion] Cannot open " + fn); continue; }
        std::string code((std::istreambuf_iterator<char>(f)),
                          std::istreambuf_iterator<char>());
        if (p_loadbuf(L, code.c_str(), code.size(), fn.c_str()) == 0) {
            if (orig_pcall(L, 0, 0, 0) == 0) {
                Log("[Scorpion] Loaded: " + fn);
            } else {
                size_t l = 0; const char* e = p_tolstr(L, -1, &l);
                Log("[Scorpion] Error in " + fn + ": " +
                    std::string(e ? e : "", e ? l : 0));
                p_settop(L, -2);
            }
        } else {
            size_t l = 0; const char* e = p_tolstr(L, -1, &l);
            Log("[Scorpion] Syntax in " + fn + ": " +
                std::string(e ? e : "", e ? l : 0));
            p_settop(L, -2);
        }
    }

    const char* fire = R"LUA(
local ok, err = pcall(function()
  scorpion.log("fire: hooking enterFrame, cbs=" .. tostring(#(scorpion._cb or {})))
  local frames = 0
  local function onFrame()
    frames = frames + 1
    if frames >= 90 then
      Runtime:removeEventListener("enterFrame", onFrame)
      scorpion.log("fire: running _run_ready()")
      scorpion._run_ready()
    end
  end
  Runtime:addEventListener("enterFrame", onFrame)
end)
if not ok then scorpion.log("fire err: " .. tostring(err)) end
)LUA";
    if (p_loadbuf(L, fire, strlen(fire), "fire") != 0 ||
        orig_pcall(L, 0, 0, 0) != 0) {
        size_t l = 0; const char* e = p_tolstr(L, -1, &l);
        Log("[Scorpion] fire error: " + std::string(e ? e : "", e ? l : 0));
        p_settop(L, -2);
    }
}

static void SetHook(bool on) {
    DWORD op;
    if (!hSize || !orig_pcall) return;
    VirtualProtect((LPVOID)orig_pcall, hSize, PAGE_EXECUTE_READWRITE, &op);
    memcpy((LPVOID)orig_pcall, on ? patch : orig, hSize);
    VirtualProtect((LPVOID)orig_pcall, hSize, op, &op);
    FlushInstructionCache(GetCurrentProcess(), (LPCVOID)orig_pcall, hSize);
}

int __cdecl hk_pcall(lua_State* L, int a, int b, int c) {
    EnterCriticalSection(&lock);
    SetHook(false);

    if (!loaded) {
        const char* probe =
            "return (Runtime and Runtime.addEventListener and display and "
            "display.newGroup and timer and timer.performWithDelay) and 1 or 0";
        if (p_loadbuf(L, probe, strlen(probe), "probe") == 0) {
            if (orig_pcall(L, 0, 1, 0) == 0) {
                double ready = p_tonum(L, -1);
                p_settop(L, -2);
                if (ready == 1.0) {
                    loaded = true;
                    Log("[Scorpion] Solar2D is up, loading mods.");
                    LoadMods(L);
                }
            } else {
                p_settop(L, -2);
            }
        } else {
            p_settop(L, -2);
        }
    }

    int r = orig_pcall(L, a, b, c);

    /* Re-arm only while still waiting for Solar2D. Once loaded is set,
       the hook stays off permanently and orig_pcall is the real one. */
    if (!loaded) SetHook(true);

    LeaveCriticalSection(&lock);
    return r;
}

static HMODULE FindLuaModule() {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, GetCurrentProcessId());
    if (snap == INVALID_HANDLE_VALUE) return nullptr;
    MODULEENTRY32 me;
    me.dwSize = sizeof(me);
    HMODULE found = nullptr;
    if (Module32First(snap, &me)) {
        do {
            if (GetProcAddress(me.hModule, "lua_pcall") &&
                GetProcAddress(me.hModule, "luaL_loadbuffer")) {
                found = me.hModule;
                break;
            }
        } while (Module32Next(snap, &me));
    }
    CloseHandle(snap);
    return found;
}

DWORD WINAPI Init(LPVOID) {
    InitializeCriticalSection(&lock);
    HMODULE m = nullptr;
    for (int i = 0; i < 150 && !m; ++i) {
        m = FindLuaModule();
        if (!m) Sleep(50);
    }
    if (!m) { Log("[Scorpion] No module with lua_pcall found."); return 1; }

    orig_pcall    = (lua_pcall_t)GetProcAddress(m, "lua_pcall");
    p_loadbuf     = (luaL_loadbuffer_t)GetProcAddress(m, "luaL_loadbuffer");
    p_pushcc      = (lua_pushcclosure_t)GetProcAddress(m, "lua_pushcclosure");
    p_setfield    = (lua_setfield_t)GetProcAddress(m, "lua_setfield");
    p_createtable = (lua_createtable_t)GetProcAddress(m, "lua_createtable");
    p_settop      = (lua_settop_t)GetProcAddress(m, "lua_settop");
    p_tonum       = (lua_tonumber_t)GetProcAddress(m, "lua_tonumber");
    p_tolstr      = (lua_tolstring_t)GetProcAddress(m, "lua_tolstring");
    p_pushstr     = (lua_pushstring_t)GetProcAddress(m, "lua_pushstring");
    p_pushnum     = (lua_pushnumber_t)GetProcAddress(m, "lua_pushnumber");
    p_pushnil     = (lua_pushnil_t)GetProcAddress(m, "lua_pushnil");

    if (!orig_pcall || !p_loadbuf || !p_pushcc || !p_setfield || !p_createtable ||
        !p_settop || !p_tonum || !p_tolstr || !p_pushstr || !p_pushnum || !p_pushnil) {
        Log("[Scorpion] Missing required Lua exports.");
        return 1;
    }

    EnterCriticalSection(&lock);
#ifdef _WIN64
    hSize = 12; memcpy(orig, (LPVOID)orig_pcall, hSize);
    patch[0] = 0x48; patch[1] = 0xB8;
    uintptr_t fn = (uintptr_t)hk_pcall;
    memcpy(&patch[2], &fn, 8);
    patch[10] = 0xFF; patch[11] = 0xE0;
#else
    hSize = 5; memcpy(orig, (LPVOID)orig_pcall, hSize);
    intptr_t rel = (intptr_t)hk_pcall - (intptr_t)orig_pcall - 5;
    patch[0] = 0xE9; memcpy(&patch[1], &rel, 4);
#endif
    SetHook(true);
    LeaveCriticalSection(&lock);
    Log("[Scorpion] Initialized.");
    return 0;
}

BOOL APIENTRY DllMain(HMODULE h, DWORD r, LPVOID) {
    if (r == DLL_PROCESS_ATTACH) {
        LoadRealVersion();
        DisableThreadLibraryCalls(h);
        CreateThread(nullptr, 0, Init, nullptr, 0, nullptr);
    }
    return TRUE;
}
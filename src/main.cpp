// SS2CoopLobby: Serious Engine 2 module entry points.
// Loaded by Core.dll when a .mod file lists "SS2CoopLobby" in its MODULES section:
// LoadLibrary("Bin/SS2CoopLobby.dll"), then SS2CoopLobby_Startup_t(CResourceFile*) is called.
#include "engine.h"
#include "util.h"
bool InjectGame(void);

static void *g_hModule;
static bool g_started;



// ---------------------------------------------------------------------------------------------
// Module beacon. After <Name>_Startup_t returns, the engine obtains the resource "Beacon" from
// "Bin/<Name>.module" and shows "No resource with name Beacon..." if it is missing. Stock modules
// (see Sam2GameGui_Startup_t_internal) register a 0x30-byte CModuleBeacon whose vtable is Core's
// one except slot 0 (the scalar deleting destructor), which lives in the module itself.


// This function seems to create a CModuleBeacon object and then "registering" it
// I am still not sure what exactly the Beacon does or how this code could be written better
// Currently, I have taken out and rewrote as much as I could to clean this messy function up
static bool RegisterBeacon(void *resourceFile) {
  void *core = GetModuleHandleA("Core.dll");
  void *eng = GetModuleHandleA("Engine.dll");
  if (!core || !eng || !resourceFile) return false;

  typedef void (__thiscall *TypeOf_t)(void *self, void *safeDataType);
  typedef void *(__cdecl *MemNew_t)(i32 size, void *dataType);
  typedef void (__thiscall *Ctor_t)(void *self);
  typedef void (__thiscall *Register_t)(void *rf, i32 id, const char *name, void *res);

  TypeOf_t typeOf = (TypeOf_t)GetProcAddress(core, "??5CModuleBeacon@SeriousEngine@@QAEXAAVCSafeDataType@1@@Z");
  MemNew_t memNew = (MemNew_t)GetProcAddress(core, "?memNewRC_internal@SeriousEngine@@YAPAXJPAVCDataType@1@@Z");
  Ctor_t ctor = (Ctor_t)GetProcAddress(core, "??0CModuleBeacon@SeriousEngine@@QAE@XZ");
  Register_t reg = (Register_t)GetProcAddress(core, "?RegisterModuleResource@CResourceFile@SeriousEngine@@QAEXJPBDPAVCResource@2@@Z");

  if (!typeOf || !memNew || !ctor || !reg) {
    Log("ERROR: module beacon symbols not found");
    return false;
  }
  
  // We seem to create a "dummy" Beacon object which we then use to tell memNew to allocate 0x30 bytes for
  // this object type (I think that's what's going on at least)
  u32 safeDataType = 0;

  // same call as the stock modules: yields the CModuleBeacon data type
  typeOf(0, &safeDataType);   
  void *beacon = memNew(0x30, (void *)safeDataType);

  if (!beacon) return false;

  // Run the default CModuleBeacon constructor on this empty object
  ctor(beacon);

  // Note: The 1000 here appears to be an ID of some kind
  // If you are running multiple modules, change the ID to all be unique values to avoid any problems with the engine
  reg(resourceFile, 1000, "Beacon", beacon);
  return true;
}


// Replace 'ASS2R' with whatever the name of your module is
extern "C" __declspec(dllexport) void __cdecl ASS2R_Startup_t(void *resourceFile) {
  if (g_started) return;
  g_started = true;

  LogInit(g_hModule, "ASS2R_Debug.log");
  Log("ASS2R " __DATE__ " " __TIME__ " starting");


  // Always register the beacon first: without it the engine refuses the module at startup,
  // even when the lobby itself stays disabled.
  if (RegisterBeacon(resourceFile)){
    Log("module beacon registered");
  } 
  else{
     Log("ERROR: could not register the module beacon");
  }

  // Grab the addresses for functions that we will then write hooks for
  if (!EngineResolve()) {
    Log("mod inactive (see errors above). The game runs unmodified.");
    return;
  }

  // Inject the hooks we have created
  if (!InjectGame()) return;


  Log("ASS2R ready.");
}

// Replace 'ASS2R' with whatever the name of your module is
extern "C" __declspec(dllexport) void __cdecl ASS2R_Cleanup(void *resourceFile) {
  (void)resourceFile;
  Log("ASS2R cleanup");
}



// Every hook body is guarded by __try/__except, so that a bug in the mod cannot crash the game.
// clang implements SEH synchronously: only faults raised inside *calls* made from a __try block are
// caught, so every hook keeps its risky work in called (non-inlined) functions.
extern "C" int __stdcall _DllMainCRTStartup(void *hinst, u32 reason, void *reserved) {
  (void)reserved;
  if (reason == 1 /*DLL_PROCESS_ATTACH*/) g_hModule = hinst;
  return 1;
}

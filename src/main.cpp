// SS2CoopLobby: Serious Engine 2 module entry points.
// Loaded by Core.dll when a .mod file lists "SS2CoopLobby" in its MODULES section:
// LoadLibrary("Bin/SS2CoopLobby.dll"), then SS2CoopLobby_Startup_t(CResourceFile*) is called.
#include "engine_util.h"
#include "util.h"
#include <windows.h>
#include "Core.h"
#include <new>
bool InjectGame(void);

static void *g_hModule;
static bool g_started;


// ---------------------------------------------------------------------------------------------
// Module beacon. After <Name>_Startup_t returns, the engine obtains the resource "Beacon" from
// "Bin/<Name>.module" and shows "No resource with name Beacon..." if it is missing. Stock modules
// (see Sam2GameGui_Startup_t_internal) register a 0x30-byte CModuleBeacon whose vtable is Core's
// one except slot 0 (the scalar deleting destructor), which lives in the module itself.


// This function seems to create a CModuleBeacon object and then "register" it
// I am still not sure what exactly the Beacon does or how this code could be written better
// Currently, I have taken out and rewrote as much as I could to clean this messy function up
static bool RegisterBeacon(void *resourceFile) {
  HMODULE core = GetModuleHandleA("Core.dll");
  HMODULE eng = GetModuleHandleA("Engine.dll");
  if (!core || !eng || !resourceFile) return false;

  typedef void (__thiscall *TypeOf_t)(void *self, void *safeDataType);
  typedef void (__thiscall *Ctor_t)(void *self);
  typedef void (__thiscall *Register_t)(void *rf, i32 id, const char *name, void *res);

  TypeOf_t typeOf = (TypeOf_t)GetProcAddress(core, "??5CModuleBeacon@SeriousEngine@@QAEXAAVCSafeDataType@1@@Z");
  Ctor_t ctor = (Ctor_t)GetProcAddress(core, "??0CModuleBeacon@SeriousEngine@@QAE@XZ");
  Register_t reg = (Register_t)GetProcAddress(core, "?RegisterModuleResource@CResourceFile@SeriousEngine@@QAEXJPBDPAVCResource@2@@Z");

  if (!typeOf || !ctor || !reg) {
    Log("ERROR: module beacon symbols not found");
    return false;
  }

  // Allocate memory in a method specific for the engine
  // Using 'new' or 'malloc' instead will cause the engine to be unable to deallocate the beacon
  void *beacon = SeriousEngine::memNewRC_internal(0x30, nullptr);

  if (!beacon) return false;

  // Run the default CModuleBeacon constructor on this pointer

  // While I could declare CModuleBeacon in Core.h and run its constructor, it
  // requires adding 'padding' to its subclasses in a manner that I believe is
  // not very nice and likely unsafe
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

// Standard entry point for DLLs that gets called whenever one is being loaded 
extern "C" int __stdcall _DllMainCRTStartup(void *hinst, u32 reason, void *reserved) {
  // Ignored value without tripping compilers
  (void)reserved;

  // Check to see if the dll is being attatched to our game and update g_hModule to our HINSTANCE for later use
  if (reason == 1 /*DLL_PROCESS_ATTACH*/) g_hModule = hinst;
  return 1;
}

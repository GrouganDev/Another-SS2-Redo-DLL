#include "engine_util.h"
#include "util.h"
#include "Core.h"
#include <Psapi.h>

Engine game_engine;

extern void (*g_consoleSink)(const char *line);
static void ConsoleSink(const char *line) {
  SeriousEngine::conLogF(const_cast<char*>(line));
}

static bool g_resolveOk = true;
static void *Sym(HMODULE mod, const char *dll, const char *name) {
  void *p = GetProcAddress(mod, name);
  if (!p) {
    Log("ERROR: symbol not found in %s: %s", dll, name);
    g_resolveOk = false;
  }
  return p;
}

bool EngineResolve() {
  memset(&game_engine, 0, sizeof(game_engine));
  game_engine.hCore = GetModuleHandleA("Core.dll");
  game_engine.hEngine = GetModuleHandleA("Engine.dll");
  game_engine.hGame = GetModuleHandleA("Sam2Game.dll");
  if (!game_engine.hCore || !game_engine.hEngine || !game_engine.hGame) {
    Log("ERROR: game modules not loaded (Core=%x Engine=%x Sam2Game=%x)", (u32)game_engine.hCore,
        (u32)game_engine.hEngine, (u32)game_engine.hGame);
    return false;
  }


  MODULEINFO info = {};

  GetModuleInformation(GetCurrentProcess(), game_engine.hGame, &info, sizeof(info));

  game_engine.gameSize = info.SizeOfImage;

  
  game_engine.gameBase = (u8 *)game_engine.hGame;
  u32 tsGame = GetTimestampForLoadedLibrary(game_engine.hGame),
  tsEng = GetTimestampForLoadedLibrary(game_engine.hEngine);
  Log("Sam2Game.dll at %x (timestamp %u), Engine.dll timestamp %u", (u32)game_engine.gameBase, tsGame, tsEng);
  if (tsGame != SAM2GAME_TIMESTAMP || tsEng != ENGINE_TIMESTAMP) {
    Log("ERROR: unsupported game build (expected Sam2Game %u / Engine %u). Mod disabled.",
        SAM2GAME_TIMESTAMP, ENGINE_TIMESTAMP);
    return false;
  }




  HMODULE C = game_engine.hCore, N = game_engine.hEngine, G = game_engine.hGame;
 
  // Get the address of the functions currently and save them to an extern struct for use in 'injection.cpp'
  // The function signatures you see here were obtained via using Ghidra
  game_engine.get_grenade_item_count = Sym(G, "Sam2Game", "?GetPickupAmount@CHandGrenadesItemEntity@SeriousEngine@@UAEJXZ");

  game_engine.can_receive_health = Sym(G, "Sam2Game", "?CanReceiveHealth@CPuppetEntity@SeriousEngine@@QAEHJH@Z");
  game_engine.can_receive_armor = Sym(G, "Sam2Game", "?CanReceiveArmor@CPuppetEntity@SeriousEngine@@QAEHJH@Z");
  
  game_engine.on_picked_health = Sym(G, "Sam2Game", "?OnPicked@CHealthItemEntity@SeriousEngine@@UAEXV?$Handle@VCPlayerPuppetEntity@SeriousEngine@@@2@H@Z");
  game_engine.on_picked_armor = Sym(G, "Sam2Game", "?OnPicked@CArmorItemEntity@SeriousEngine@@UAEXV?$Handle@VCPlayerPuppetEntity@SeriousEngine@@@2@H@Z");

  game_engine.get_auto_shotgun_name = Sym(G, "Sam2Game", "?GetName@CAutoShotgunItemEntity@SeriousEngine@@UAE?AVCString@2@XZ");
  game_engine.get_uzi_name = Sym(G, "Sam2Game", "?GetName@CUziItemEntity@SeriousEngine@@UAE?AVCString@2@XZ");

  game_engine.get_fov = Sym(G, "Sam2Game", "?GetFOVMultiplier@CPlayerPuppetEntity@SeriousEngine@@UAEMXZ");

  game_engine.get_powerup_active = Sym(G, "Sam2Game", "?IsPowerUpActive@CPlayerPuppetEntity@SeriousEngine@@QAEHW4PowerUpIndex@2@@Z");

  return true;
}
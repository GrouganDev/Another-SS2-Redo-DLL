#include "engine_util.h"
#include "util.h"
#include "Core.h"

Engine game_engine;
extern void (*g_consoleSink)(const char *line);

static void ConsoleSink(const char *line) {
  SeriousEngine::conLogF(const_cast<char*>(line));
}

static u32 PeTimestamp(void *mod) {
  u8 *b = (u8 *)mod;
  u32 pe = *(u32 *)(b + 0x3c);
  return *(u32 *)(b + pe + 8);
}

static bool g_resolveOk = true;
static void *Sym(void *mod, const char *dll, const char *name) {
  void *p = GetProcAddress((HMODULE)mod, name);
  if (!p) {
    Log("ERROR: symbol not found in %s: %s", dll, name);
    g_resolveOk = false;
  }
  return p;
}

bool EngineResolve(void) {
  memset(&game_engine, 0, sizeof(game_engine));
  game_engine.hCore = GetModuleHandleA("Core.dll");
  game_engine.hEngine = GetModuleHandleA("Engine.dll");
  game_engine.hGame = GetModuleHandleA("Sam2Game.dll");
  if (!game_engine.hCore || !game_engine.hEngine || !game_engine.hGame) {
    Log("ERROR: game modules not loaded (Core=%x Engine=%x Sam2Game=%x)", (u32)game_engine.hCore,
        (u32)game_engine.hEngine, (u32)game_engine.hGame);
    return false;
  }

  
  game_engine.gameBase = (u8 *)game_engine.hGame;
  u32 tsGame = PeTimestamp(game_engine.hGame), tsEng = PeTimestamp(game_engine.hEngine);
  Log("Sam2Game.dll at %x (timestamp %u), Engine.dll timestamp %u", (u32)game_engine.gameBase, tsGame, tsEng);
  if (tsGame != SAM2GAME_TIMESTAMP || tsEng != ENGINE_TIMESTAMP) {
    Log("ERROR: unsupported game build (expected Sam2Game %u / Engine %u). Mod disabled.",
        SAM2GAME_TIMESTAMP, ENGINE_TIMESTAMP);
    return false;
  }




  void *C = game_engine.hCore, *N = game_engine.hEngine, *G = game_engine.hGame;
 
  // Get the address of the functions currently and save them to an extern struct for use in 'injection.cpp'
  // The function signatures you see here were obtained via using Ghidra
  game_engine.conLogF = (void (__cdecl *)(const char*, ...))Sym(C, "Core", "?conLogF@SeriousEngine@@YAXPBDZZ");

  game_engine.get_grenade_item_count = Sym(G, "Sam2Game", "?GetPickupAmount@CHandGrenadesItemEntity@SeriousEngine@@UAEJXZ");

  game_engine.double_weapon_default_flags = Sym(G, "Sam2Game", "?samGetDefaultDoubleWeaponFlags@SeriousEngine@@YA?AW4WeaponFlags@1@XZ");

  game_engine.can_recieve_health = Sym(G, "Sam2Game", "?CanReceiveHealth@CPuppetEntity@SeriousEngine@@QAEHJH@Z");
  game_engine.can_recieve_armor = Sym(G, "Sam2Game", "?CanReceiveArmor@CPuppetEntity@SeriousEngine@@QAEHJH@Z");
  
  game_engine.on_picked_health = Sym(G, "Sam2Game", "?OnPicked@CHealthItemEntity@SeriousEngine@@UAEXV?$Handle@VCPlayerPuppetEntity@SeriousEngine@@@2@H@Z");
  game_engine.on_picked_armor = Sym(G, "Sam2Game", "?OnPicked@CArmorItemEntity@SeriousEngine@@UAEXV?$Handle@VCPlayerPuppetEntity@SeriousEngine@@@2@H@Z");

  game_engine.get_auto_shotgun_name = Sym(G, "Sam2Game", "?GetName@CAutoShotgunItemEntity@SeriousEngine@@UAE?AVCString@2@XZ");
  game_engine.get_uzi_name = Sym(G, "Sam2Game", "?GetName@CUziItemEntity@SeriousEngine@@UAE?AVCString@2@XZ");

  return true;
}
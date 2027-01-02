// Serious Engine 2 / Serious Sam 2 v2.224 (Steam build 24849618, 2026) bindings.
// Every address below was recovered by reverse engineering and is checked at startup.
#pragma once
#include <windows.h>
#include "util.h"
#include <dbghelp.h>

// PE TimeDateStamp of the supported build (checked at startup).
#define SAM2GAME_TIMESTAMP 1772656946u
#define ENGINE_TIMESTAMP   1772429639u

struct Engine {
  HMODULE hCore, hEngine, hGame;

  // This is the base address for where the Sam2Game module is held in memory. Use this base plus an offset to get
  // anywhere in the file
  u8   *gameBase;
  size_t gameSize;

  // Updated in EngineResolve to contain the memory addresses of the functions which can then be used for hooking
  // Function attributes were determined through analysis with Ghidra
  void (__thiscall* get_grenade_item_count);

  void (__thiscall* can_receive_health);
  void (__thiscall* can_receive_armor);

  void (__thiscall *on_picked_health);
  void (__thiscall *on_picked_armor);

  void (__thiscall *get_auto_shotgun_name);
  void (__thiscall *get_uzi_name);

  void (__thiscall *get_fov);
  void (__thiscall *get_powerup_active);
};
extern Engine game_engine;

bool EngineResolve(void);              // false if the build is not the supported one

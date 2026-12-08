#include "Sam2Game.h"
#include "engine_util.h"
#include "hook.h"
#include "util.h"

long __thiscall hand_gren_pickup_amount_new(void *item) {
  return 3;
}


SeriousEngine::CString __thiscall get_shotgun_name_new(SeriousEngine::CAutoShotgunItemEntity* this_entity) {
  return SeriousEngine::CString(SeriousEngine::strTranslate("ETRSUziItem.Name=Single Shotgun"));
}

SeriousEngine::CString __thiscall get_uzi_name_new(SeriousEngine::CUziItemEntity* this_entity) {
  return SeriousEngine::CString(SeriousEngine::strTranslate("ETRSUziItem.Name=Tommy-gun"));
}



// The original return value was 0x1010, which acted as a bitmask which checked for both pistols and uzis
// Returning 0x1000 makes it so only pistols are dual-wielded
u32 double_weapon_flags_new(void){
  return 0x1000;
}



int checkPickup(void* this_entity, long pickup_amount, int amount_offset, 
  int overcharge_low, int overcharge_high){
  
  unsigned int current_player_amount = (unsigned int)(*(int *)((int)this_entity + amount_offset));

  // Overcharge if the pickup is either 'overcharge_low' or less or 'overcharge_high' or greater
  bool can_overcharge = (pickup_amount <= overcharge_low || pickup_amount >= overcharge_high); 

  // Leave the item if the player is already maxed out
  if(can_overcharge && current_player_amount != 200){
    return 1;
  }

  // Cap new amount to 100 for non-overcharge items
  else if(current_player_amount < 100){
    if(current_player_amount + pickup_amount > 100){
      *(int *)((int)this_entity + amount_offset) = 100 - pickup_amount;
    }

    return 1;
  }

  return 0;
}



typedef int(__thiscall *original_check_health_and_armor)(void* self, long amount, int unknown);

int __thiscall canReceiveHealth_New(void* this_entity, long pickup_amount, int unknown){
  auto original_func = reinterpret_cast<original_check_health_and_armor>(game_engine.can_receive_health);

  int valid = original_func(this_entity, pickup_amount, unknown);
  int valid_with_cap = checkPickup(this_entity, pickup_amount, 0x488, 5, 100);

  return valid && valid_with_cap;
}


int __thiscall canReceiveArmor_New(void* this_entity, long pickup_amount, int unknown){
  auto original_func = reinterpret_cast<original_check_health_and_armor>(game_engine.can_receive_armor);

  int valid = original_func(this_entity, pickup_amount, unknown);
  int valid_with_cap = checkPickup(this_entity, pickup_amount, 0x48c, 5, 101);

  return valid && valid_with_cap;
}






bool InjectGame() {
  // Example of Hooking functions

  // These three hooks get the original functions address by using getProcAddress and saving that address to a value
  // in the Engine struct instance, game_engine.
  void* hand_grenade_pickup = (game_engine.get_grenade_item_count);

  HookFunction(hand_grenade_pickup, &hand_gren_pickup_amount_new);

  void* uzi_name = (void *) ((u32)game_engine.get_uzi_name);

  HookFunction(uzi_name, &get_uzi_name_new);


  void* shotgun_name = (void *) ((u32)game_engine.get_auto_shotgun_name);

  HookFunction(shotgun_name, &get_shotgun_name_new);



  // Because this is a basic static function in Sam2Game.dll, it's trivial to
  // just bring over its address as below instead of using 'GetProcAddress'
  void* double_weapons = &SeriousEngine::samGetDefaultDoubleWeaponFlags;

  HookFunction(double_weapons, &double_weapon_flags_new);


  
  // These two hooks instead replace the offset of whatever function was calling it, allowing for our own code to run
  // while not changing the original function that we wished to use
  // This is good for when you want to run the original function plus some extra logic
  void* get_health = (void *) ((int)game_engine.on_picked_health + 0x28);

  ReplaceFunctionCallRelativePosition_u32(get_health, (u32)&canReceiveHealth_New);
  

  void* get_armor = (void *) ((int)game_engine.on_picked_armor + 0x28);

  ReplaceFunctionCallRelativePosition_u32(get_armor, (u32)&canReceiveArmor_New);

  return true;
}
#include "engine_util.h"
#include "hook.h"
#include "util.h"

static const char* single_shotgun_name = "Single Shotgun";
static const char* tommygun_name = "Tommygun";

typedef int(__thiscall *original_check_health_and_armor)(void* self, long amount, int unknown);


long __thiscall hand_gren_pickup_amount_new(void *item) {
  return 3;
}

// The original return value was 0x1010, which acted as a bitmask which checked for both pistols and uzis
// Returning 0x1000 makes it so only pistols are dual-wielded
uint32_t double_weapon_flags_new(void){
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

/*
int __thiscall canRecieveHealth_New(void* this_entity, long pickup_amount, int unknown){
  uint8_t *b = game_engine.gameBase;

  // Unhook function to call the original
  // Yes, I am aware of how jank this is
  auto original_func = reinterpret_cast<original_check_health_and_armor>(b + 0x07f580);
  auto original_bytes = GetOriginal(b + 0x07f580);
  auto overwritten_jump = OverwriteMemory(b + 0x07f580, original_bytes, 5);

  //auto original_func = reinterpret_cast<original_check_health_and_armor>(GetOriginal(b + 0x07f580)->arr);

  int valid = original_func(this_entity, pickup_amount, unknown);
  int valid_with_cap = checkPickup(this_entity, pickup_amount, 0x488, 5, 100);

  // Rehook function
  OverwriteMemory(b + 0x07f580, overwritten_jump, 5);

  return valid && valid_with_cap;
}
*/


int __thiscall canRecieveHealth_New(void* this_entity, long pickup_amount, int unknown){
  uint8_t *b = game_engine.gameBase;

  auto original_func = reinterpret_cast<original_check_health_and_armor>(game_engine.can_recieve_health);

  int valid = original_func(this_entity, pickup_amount, unknown);
  int valid_with_cap = checkPickup(this_entity, pickup_amount, 0x488, 5, 100);

  return valid && valid_with_cap;
}


int __thiscall canRecieveArmor_New(void* this_entity, long pickup_amount, int unknown){
  uint8_t *b = game_engine.gameBase;
  auto original_func = reinterpret_cast<original_check_health_and_armor>(game_engine.can_recieve_armor);

  int valid = original_func(this_entity, pickup_amount, unknown);
  int valid_with_cap = checkPickup(this_entity, pickup_amount, 0x48c, 5, 101);

  return valid && valid_with_cap;
}






bool InjectGame(void) {
  uint8_t *b = game_engine.gameBase;

  // Example of Hooking functions

  // These two hooks get the original functions address by using getProcAddress and saving that address to a value
  // in the Engine struct instance, game_engine.
  void* hand_grenade_pickup = (game_engine.get_grenade_item_count);

  HookFunction(hand_grenade_pickup, (void*)&hand_gren_pickup_amount_new);


  void* double_weapons = (game_engine.double_weapon_default_flags);

  HookFunction(double_weapons, (void*)&double_weapon_flags_new);



  // These two hooks instead replace the offset of whatever function was calling it, allowing for our own code to run
  // while not changing the original function that we wished to use
  // This is good for when you want to run the original function plus some extra logic
  void* get_health = (void *) ((int)game_engine.on_picked_health + 0x28);

  ReplaceFunctionCallRelativePosition_u32(get_health, (uint32_t)&canRecieveHealth_New);


  /*
  void* get_health = (game_engine.can_recieve_health);

  HookFunction(get_health, (void*)&canRecieveHealth_New);
  */


  void* get_armor = (void *) ((int)game_engine.on_picked_armor + 0x28);

  ReplaceFunctionCallRelativePosition_u32(get_armor, (uint32_t)&canRecieveArmor_New);



  // Because we are changing a specific set of bytes in the module rather than hooking a function, you may
  // prefer to use gameBase plus an offset here
  // Either method works, you can choose what you'd rather do
  void* uzi_name = (void *) (b + UZI_NAME_PUSHED_LOCATION);

  uint32_t new_uzi_name = (uint32_t)tommygun_name;

  OverwriteMemory_u32(uzi_name, new_uzi_name);




  void* shotgun_name = (void *) (b + SHOTGUN_NAME_PUSHED_LOCATION);

  uint32_t new_shotgun_name = (uint32_t)single_shotgun_name;

  OverwriteMemory_u32(shotgun_name, new_shotgun_name);
  
  return true;
}
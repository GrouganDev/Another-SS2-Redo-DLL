#include "engine.h"
#include "hook.h"
#include "util.h"

static const char* single_shotgun_name = "Single Shotgun";
static const char* tommygun_name = "Tommygun";


long __thiscall hand_gren_pickup_amount_new(void *item) {
  return 3;
}

// The original return value was 0x1010, which acted as a bitmask which checked for both pistols and uzis
// Returning 0x1000 makes it so only pistols are dual-wielded
u32 double_weapon_flags_new(void){
  return 0x1000;
}

// Given that hooking tends to replace an original function, you may need to rewrite the original function along with 
// your changes depending on what you're doing 
int checkPickup(void* this_entity, long pickup_amount, int unknown, int amount_offset, 
  int second_offset_unknown, int overcharge_low, int overcharge_high){
    u8 *b = game_engine.gameBase;
  
    // Get the function that checks if the player is in deathmatch and get its value
    int (*deathmatch_func_ptr)() = (int (*)())(b + 0x20a840);
    int is_deathmatch = deathmatch_func_ptr();

    // Get the player's amount (either health or armor) from a specific offset of their class
    unsigned int current_player_amount = (unsigned int)(*(int *)((int)this_entity + amount_offset));

    // Logic specifically for deathmatch
    // I have not researched this code snippet yet (please excuse the unknowns)
    if((is_deathmatch) && (!unknown)){
      return (unsigned int)(current_player_amount < *(int *)((int)this_entity + second_offset_unknown) / 2);
    }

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

  
int __thiscall canRecieveHealth_New(void* this_entity, long pickup_amount, int unknown){
  return checkPickup(this_entity, pickup_amount, unknown, 0x488, 0xc4, 5, 100);
}


int __thiscall canRecieveArmor_New(void* this_entity, long pickup_amount, int unknown){
  return checkPickup(this_entity, pickup_amount, unknown, 0x48c, 200, 5, 101);
}






bool InjectGame(void) {
  u8 *b = game_engine.gameBase;

  // Example of Hooking functions

  // These four hooks get the original functions address by using getProcAddress and saving that address to a value
  // in the Engine struct instance, game_engine.
  void* hand_grenade_pickup = (void *) (game_engine.get_grenade_item_count);

  HookFunction(hand_grenade_pickup, &hand_gren_pickup_amount_new);


  void* double_weapons = (void *) (game_engine.double_weapon_default_flags);
  
  HookFunction(double_weapons, &double_weapon_flags_new);


  
  void* get_health = (void *) (game_engine.can_recieve_health);

  HookFunction(get_health, &canRecieveHealth_New);



  void* get_armor = (void *) (game_engine.can_recieve_armor);

  HookFunction(get_armor, &canRecieveArmor_New);


  // Because we are changing a specific set of bytes in the module rather than hooking a function, you may
  // prefer to use gameBase plus an offset here
  // Either method works, you can choose what you'd rather do
  void* uzi_name = (void *) (b + UZI_NAME_PUSHED_LOCATION);
  
  u32 new_uzi_name = (u32)tommygun_name;

  OverwriteMemory_u32(uzi_name, new_uzi_name);




  void* shotgun_name = (void *) (b + SHOTGUN_NAME_PUSHED_LOCATION);
  
  u32 new_shotgun_name = (u32)single_shotgun_name;

  OverwriteMemory_u32(shotgun_name, new_shotgun_name);
  
  return true;
}
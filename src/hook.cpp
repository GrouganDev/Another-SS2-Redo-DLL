#include "hook.h"
#include "util.h"

void HookFunction(void* original_function_location, void* hook_func){
  u32 old;
  
  // VirtualProtect is required to change memory to a writable state as it is protected at first
  if (VirtualProtect(original_function_location, 5, PAGE_READWRITE, &old)) {

    // Write a jump command to the beginning of the function
    *(u8*)original_function_location = 0xE9;


    // Calculate the relative position in memory between our hook function and the original function
    // Adding 5 to the original function location skips including the bytes containing the jump command 
    // and its 4-byte memory offset in the calculation
    void* rel = (void*)((int)hook_func - ((int)original_function_location + 5));


    // Write our offset for the jump command starting at the byte after the opcode
    *(u32*)((int)original_function_location + 1) = (u32)rel;
    

    // Change permissions back to original for safety
    VirtualProtect(original_function_location, 5, old, &old);
  }
}


void OverwriteMemory_u32(void* location, u32 bytes) {
  u32 old;

  if (VirtualProtect(location, 4, PAGE_READWRITE, &old)) {
    *(u32*)(location) = bytes;

    VirtualProtect(location, 4, old, &old);
  }

}


void OverwriteMemory_u16(void* location, u16 bytes){
  u32 old;

  if (VirtualProtect(location, 2, PAGE_READWRITE, &old)) {
    *(u16*)(location) = bytes;

    VirtualProtect(location, 2, old, &old);
  }
}


void OverwriteMemory_u8(void* location, u8 bytes){
  u32 old;

  if (VirtualProtect(location, 1, PAGE_READWRITE, &old)) {
    *(u8*)(location) = bytes;

    VirtualProtect(location, 1, old, &old);
  }
}
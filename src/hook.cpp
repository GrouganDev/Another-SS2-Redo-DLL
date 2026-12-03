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

void ReplaceCall_u32(void* call_addr, u32 hook_func_addr){
  // Find what our position is after the call instruction
  int curr = (int)call_addr + 4;

  // Determine the distance between our new function and the instruction after the CALL in memory
  u32 new_func = hook_func_addr - curr;

  // Set the new distance next to the CALL opcode '0xe9' so that the instruction now goes to our function
  OverwriteMemory_u32(call_addr, new_func);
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
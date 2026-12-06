#include "hook.h"
#include "util.h"

void HookFunction(void* original_function_location, void* hook_func){
  // Write a jump command to the beginning of the function
  OverwriteMemory_u8(original_function_location, 0xE9);

  // Overwrite the next four bytes to the be the distance between our original instruction 
  // and our 'hook_func' in memory
  ReplaceFunctionCallRelativePosition_u32((void*)((int)original_function_location + 1), (u32)hook_func);
}

void ReplaceFunctionCallRelativePosition_u32(void* call_addr, u32 hook_func_addr){
  // Find what our position is after the CALL or JMP instruction
  // When an instruction calculates the position between itself and a function, the call's address
  // starts at the byte *after* our original instruction
  int curr = (int)call_addr + 4;

  // Determine the distance between our new function and the instruction after the CALL or JMP in memory
  u32 new_func = hook_func_addr - curr;

  // Set the new distance next to the CALL or JMP opcode, '0xe8' or '0xe9' respectively, so that 
  // the instruction now goes to our function
  OverwriteMemory_u32(call_addr, new_func);
}


void OverwriteMemory_u32(void* location, u32 bytes) {
  DWORD old;

  if (VirtualProtect(location, 4, PAGE_READWRITE, &old)) {
    *(u32*)(location) = bytes;

    VirtualProtect(location, 4, old, &old);
  }

}


void OverwriteMemory_u16(void* location, u16 bytes){
  DWORD old;

  if (VirtualProtect(location, 2, PAGE_READWRITE, &old)) {
    *(u16*)(location) = bytes;

    VirtualProtect(location, 2, old, &old);
  }
}


void OverwriteMemory_u8(void* location, u8 bytes){
  DWORD old;

  if (VirtualProtect(location, 1, PAGE_READWRITE, &old)) {
    *(u8*)(location) = bytes;

    VirtualProtect(location, 1, old, &old);
  }
}
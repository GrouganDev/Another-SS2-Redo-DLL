#include "hook.h"
#include "ldisasm.h"
#include <new>

size_t GetHookSize(void* target) {
  size_t total = 0;

  while (total < 5) {
    // Get the length of each instruction
    size_t len = ldisasm((const u8*)target + total, true);

    // Break if invalid instruction
    if (len == 0) break;
    total += len;
  }
  return total;
}


void HookFunction(void* original_function_location, void* hook_func){

  if (Trampoline::FunctionAddresses == nullptr) {
    Trampoline::FunctionAddresses = (u32*)malloc(sizeof(u32));
    Trampoline::InstructionReserve = (u8**)malloc(sizeof(u8*));
  }
  else {
    Trampoline::FunctionAddresses = (u32*)realloc(Trampoline::FunctionAddresses,sizeof(u32) * (Trampoline::NumHooks + 1));
    Trampoline::InstructionReserve = (u8**)realloc(Trampoline::InstructionReserve, sizeof(u8*) * (Trampoline::NumHooks + 1));
  }


  int hook_size = GetHookSize(original_function_location);


  u8 b_arr[hook_size + 3];


  // Write a jump command to the beginning of the function
  b_arr[0] = OverwriteMemory_u8(original_function_location, 0xE9);

  // Overwrite the next four bytes to the be the distance between our original instruction 
  // and our 'hook_func' in memory
  *(u32*)&b_arr[1] = ReplaceFunctionCallRelativePosition_u32((void*)((int)original_function_location + 1), (u32)hook_func);




  for (int i = 5; i < hook_size; ++i) {
    b_arr[i] = *(u8*)((u32)original_function_location + i);
  }

  // Insert 'EOL' at the end of the array as a 'terminator'
  b_arr[hook_size] = 'E';
  b_arr[hook_size + 1] = 'O';
  b_arr[hook_size + 2] = 'L';

  Trampoline::InstructionReserve[Trampoline::NumHooks] = (u8*)malloc(sizeof(b_arr));

  memcpy(Trampoline::InstructionReserve[Trampoline::NumHooks], b_arr, sizeof(b_arr));
  Trampoline::FunctionAddresses[Trampoline::NumHooks++] = (u32)original_function_location;
}

u8* GetOriginalBytes(void* function_location) {
  int index = -1;
  for (int i = 0; i < Trampoline::NumHooks; i++) {
    if (Trampoline::FunctionAddresses[i] == (u32)function_location) {
      index = i;
      break;
    }
  }
  if (index == -1) {
    return nullptr;
  }

  return Trampoline::InstructionReserve[index];
}


size_t GetInstructionCacheSize(u8* arr){
  // Our array will always be at least 5 bytes
  int total = 5;
  while(!(arr[total] == 'E' && arr[total + 1] == 'O' && arr[total + 2] == 'L')) total++;

  return total;
}


u32 ReplaceFunctionCallRelativePosition_u32(void* call_addr, u32 hook_func_addr){
  // Find what our position is after the CALL or JMP instruction
  // When an instruction calculates the position between itself and a function, the call's address
  // starts at the byte *after* our original instruction
  int curr = (int)call_addr + 4;

  // Determine the distance between our new function and the instruction after the CALL or JMP in memory
  u32 new_func = hook_func_addr - curr;

  // Set the new distance next to the CALL or JMP opcode, '0xe8' or '0xe9' respectively, so that 
  // the instruction now goes to our function
  return OverwriteMemory_u32(call_addr, new_func);
}


u32 OverwriteMemory_u32(void* location, u32 bytes) {
  DWORD old;

  u32 old_bytes = 0xFFFFFF;

  if (VirtualProtect(location, 4, PAGE_READWRITE, &old)) {
    old_bytes = *(u32*)(location);
    *(u32*)(location) = bytes;

    VirtualProtect(location, 4, old, &old);
  }

  return old_bytes;
}


u16 OverwriteMemory_u16(void* location, u16 bytes){
  DWORD old;

  u16 old_bytes = 0xFFFF;

  if (VirtualProtect(location, 2, PAGE_READWRITE, &old)) {
    old_bytes = *(u16*)(location);
    *(u16*)(location) = bytes;

    VirtualProtect(location, 2, old, &old);
  }

  return old_bytes;
}


u8 OverwriteMemory_u8(void* location, u8 bytes){
  DWORD old;

  u8 old_byte = 0xFF;

  if (VirtualProtect(location, 1, PAGE_READWRITE, &old)) {
    old_byte = *(u8*)(location);
    *(u8*)(location) = bytes;

    VirtualProtect(location, 1, old, &old);
  }

  return old_byte;
}

void* FindPattern(void* base, size_t module_size, size_t sequence_size, u8* bytes){
  for(size_t i = 0; i < + module_size - sequence_size; i++){
    bool found = true;

    size_t index = (size_t)base + i;

    for(int j = 0; j < sequence_size && found; j++){
      found = ( (*(u8*)(index + j)) == *(bytes + j));
    }

    if(found){
      return (void*)index;
    } 
  }

  return nullptr;
}
#include "hook.h"

size_t get_hook_size(void* target) {
  size_t total = 0;
  while (total < 5) {
    size_t len = ldisasm((const uint8_t*)target + total, true); // true = x64
    if (len == 0) break; // invalid instruction
    total += len;
  }
  return total;
}

void HookFunction(void* original_function_location, void* hook_func){
  // Write a jump command to the beginning of the function

  if (Trampoline::FunctionAddresses == nullptr) {
    Trampoline::FunctionAddresses = (uint32_t*)malloc(sizeof(uint32_t));
    Trampoline::InstructionReserve = (uint8_t**)malloc(sizeof(ByteArray));
  }
  else {
    Trampoline::FunctionAddresses = (uint32_t*)realloc(Trampoline::FunctionAddresses,sizeof(uint32_t) * (Trampoline::NumHooks + 1));
    Trampoline::InstructionReserve = (uint8_t**)realloc(Trampoline::InstructionReserve, sizeof(ByteArray) * (Trampoline::NumHooks + 1));
  }

  //int hook_size = get_hook_size(original_function_location);

  int hook_size = 5;
  //ByteArray b_arr = ByteArray(hook_size);

  //auto test = new ByteArray(5);

  //delete test;

  uint8_t* b_arr = (uint8_t*)malloc(hook_size);
  b_arr[0] = OverwriteMemory_u8(original_function_location, 0xE9);

  // Overwrite the next four bytes to the be the distance between our original instruction 
  // and our 'hook_func' in memory
  *(uint32_t*)&b_arr[1] = ReplaceFunctionCallRelativePosition_u32((void*)((int)original_function_location + 1), (uint32_t)hook_func);

  /*
  for (int i = 5; i < b_arr.size; ++i) {
    b_arr[i] = *(uint8_t*)((uint32_t)original_function_location + i);
  }


  b_arr[hook_size] = 0xE9;

  Log("Original Func: %x", (uint32_t)original_function_location);
  Log("Arr: %x", (uint32_t)&b_arr);

  Log("Dist: %x", (uint32_t)original_function_location - (uint32_t)&b_arr + 11);

  *(uint32_t*)&b_arr[hook_size + 1] = (uint32_t)original_function_location + hook_size - (uint32_t)&b_arr[hook_size + 5];

  for (int i = 0; i < hook_size + 5; i++) {
    Log("%x", b_arr[i]);
  }
  */

  Trampoline::InstructionReserve[Trampoline::NumHooks] = b_arr;
  Trampoline::FunctionAddresses[Trampoline::NumHooks++] = (uint32_t)original_function_location;
}

uint8_t* GetOriginal(void* function_location) {
  int index = -1;
  for (int i = 0; i < Trampoline::NumHooks; i++) {
    if (Trampoline::FunctionAddresses[i] == (uint32_t)function_location) {
      index = i;
      break;
    }
  }
  if (index == -1) {
    return nullptr;
  }

  return Trampoline::InstructionReserve[index];
}

uint32_t ReplaceFunctionCallRelativePosition_u32(void* call_addr, uint32_t hook_func_addr){
  // Find what our position is after the CALL or JMP instruction
  // When an instruction calculates the position between itself and a function, the call's address
  // starts at the byte *after* our original instruction
  int curr = (int)call_addr + 4;

  // Determine the distance between our new function and the instruction after the CALL or JMP in memory
  uint32_t new_func = hook_func_addr - curr;

  Log("%x", new_func);

  // Set the new distance next to the CALL or JMP opcode, '0xe8' or '0xe9' respectively, so that 
  // the instruction now goes to our function
  return OverwriteMemory_u32(call_addr, new_func);
}


uint32_t OverwriteMemory_u32(void* location, uint32_t bytes) {
  DWORD old;

  uint32_t oldbytes = 0xFFFFFFFF;

  if (VirtualProtect(location, 4, PAGE_READWRITE, &old)) {
    oldbytes = *(uint32_t*)(location);
    *(uint32_t*)(location) = bytes;

    VirtualProtect(location, 4, old, &old);
  }

  return oldbytes;
}


void OverwriteMemory_u16(void* location, uint16_t bytes){
  DWORD old;

  if (VirtualProtect(location, 2, PAGE_READWRITE, &old)) {
    *(uint16_t*)(location) = bytes;

    VirtualProtect(location, 2, old, &old);
  }
}


uint8_t OverwriteMemory_u8(void* location, uint8_t bytes){
  DWORD old;

  uint8_t oldbytes = 0xFF;

  if (VirtualProtect(location, 1, PAGE_READWRITE, &old)) {
    oldbytes = *(uint8_t*)(location);
    *(uint8_t*)(location) = bytes;

    VirtualProtect(location, 1, old, &old);
  }

  return oldbytes;
}

uint8_t* OverwriteMemory(void* location, const uint8_t* bytes, int n) {
  DWORD old;

  uint8_t* oldbytes = (uint8_t*)malloc(n);

  if (VirtualProtect(location, n, PAGE_READWRITE, &old)) {
    for (int i = 0; i < n; ++i) {
      oldbytes[i] = *(uint8_t*)((uint32_t)location + i);
      *(uint8_t*)((uint32_t)location + i) = bytes[i];
    }
  }
  VirtualProtect(location, n, old, &old);

  return oldbytes;
}
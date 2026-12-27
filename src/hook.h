// Code patching helpers (x86).
#pragma once
#include <windows.h>
#include "util.h"
#include "engine_util.h"
#include <unordered_map>
#include <array>

namespace Trampoline {
  static u8** InstructionReserve = nullptr;
  static u32* FunctionAddresses = nullptr;

  static int NumHooks = 0;
}

size_t GetHookSize(void* target);

// Create a hook from the beginning of one function to another through a jump command
void HookFunction(void* original_function_location, void* hook_func);


u8* GetOriginalBytes(void* function_location);

size_t GetInstructionCacheSize(u8* arr);


// Changes what function an x86 call or jump points to
// 'call_addr' is the address which contains the first byte of the 4-byte sequence that
// the CALL or JMP instruction reads from, not the location of the CALL instruction
u32 ReplaceFunctionCallRelativePosition_u32(void* call_addr, u32 hook_func_addr);

// Overwrite a 4-byte region of memory 
u32 OverwriteMemory_u32(void* location, u32 bytes);

// Overwrite a 2-byte region of memory 
u16 OverwriteMemory_u16(void* location, u16 bytes);

// Overwrite a 1-byte region of memory 
u8 OverwriteMemory_u8(void* location, u8 bytes);


void* FindPattern(void* base, size_t module_size, size_t sequence_size, u8* bytes);


// Returns a dynamically allocated array which conatins the first 'hook_size' bytes from the original function before a trampoline
// back to the original function's position

// This function may have problems if any instructions within the first 'hook_size' bytes corresponds to a relative command such as jmp or call

// Note: Because this is dynamically allocated, you MUST free this pointer after use
template<typename T>
T GetOriginal(void* function_location){
  u8* original_bytes = GetOriginalBytes(function_location);
  size_t size = sizeof(u8) * (GetInstructionCacheSize(original_bytes) + 5);
  size_t hook_size = size - 5;

  u8* arr = (u8*)malloc(size);
  
  memcpy(arr, original_bytes, hook_size);

  arr[hook_size] = 0xE9;

  u32 curr = (u32)arr + size;

  u32 rel = ((u32)function_location + hook_size) - curr;

  *(u32*)&arr[hook_size + 1] = rel;

  return (T)arr;
}
// Code patching helpers (x86).
#pragma once
#include <windows.h>
#include "util.h"
#include <unordered_map>
#include <array>

// Create a hook from the beginning of one function to another through a jump command
void HookFunction(void* original_function_location, void* hook_func);

// Changes what function an x86 call or jump points to
// 'call_addr' is the address which contains the first byte of the 4-byte sequence that
// the CALL or JMP instruction reads from, not the location of the CALL instruction
void ReplaceFunctionCallRelativePosition_u32(void* call_addr, u32 hook_func_addr);

// Overwrite a 4-byte region of memory 
void OverwriteMemory_u32(void* location, u32 bytes);

// Overwrite a 2-byte region of memory 
void OverwriteMemory_u16(void* location, u16 bytes);

// Overwrite a 1-byte region of memory 
void OverwriteMemory_u8(void* location, u8 bytes);
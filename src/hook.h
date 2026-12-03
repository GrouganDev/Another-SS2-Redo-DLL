// Code patching helpers (x86).
#pragma once
#include "win32.h"

// Create a hook from the beginning of one function to another through a jump command
void HookFunction(void* original_function_location, void* hook_func);

// Overwrite a 4-byte region of memory 
void OverwriteMemory_u32(void* location, u32 bytes);

// Overwrite a 2-byte region of memory 
void OverwriteMemory_u16(void* location, u16 bytes);

// Overwrite a 1-byte region of memory 
void OverwriteMemory_u8(void* location, u8 bytes);
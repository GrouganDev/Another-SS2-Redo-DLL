// Code patching helpers (x86).
#pragma once
#include <windows.h>
#include "util.h"
#include "ldisasm.h"


struct ByteArray {
  uint8_t* arr;
  size_t size;

  ByteArray(int n) {
    arr = (uint8_t*)malloc(n);
    size = n;
  }

  ~ByteArray() {
    free(arr);
  }

  uint8_t& operator[](int index) {
    return arr[index];
  }

  bool operator!=(const ByteArray& other) const {
    return arr != other.arr || size != other.size;
  }

  ByteArray& operator=(const ByteArray& other) {
    if (*this != other) {
      this->arr = other.arr;
      this->size = other.size;
    }

    return *this;
  }
};

namespace Trampoline {
  static uint8_t** InstructionReserve = nullptr;
  static uint32_t* FunctionAddresses = nullptr;

  static int NumHooks = 0;
}

// Create a hook from the beginning of one function to another through a jump command
void HookFunction(void* original_function_location, void* hook_func);

// Changes what function an x86 call or jump points to
// 'call_addr' is the address which contains the first byte of the 4-byte sequence that
// the CALL or JMP instruction reads from, not the location of the CALL instruction
uint32_t ReplaceFunctionCallRelativePosition_u32(void* call_addr, uint32_t hook_func_addr);

uint8_t* GetOriginal(void* function_location);

// Overwrite a 4-byte region of memory 
uint32_t OverwriteMemory_u32(void* location, uint32_t bytes);

// Overwrite a 2-byte region of memory 
void OverwriteMemory_u16(void* location, uint16_t bytes);

// Overwrite a 1-byte region of memory 
uint8_t OverwriteMemory_u8(void* location, uint8_t bytes);

// Overwrite a n-byte region of memory
uint8_t* OverwriteMemory(void* location, const uint8_t* bytes, int n);


// CRT-less helpers: strings, logging, configuration.
#pragma once
#include <windows.h>
#include <string.h>

typedef unsigned char      u8;
typedef unsigned short     u16;
typedef unsigned int       u32;
typedef int                i32;
typedef unsigned long      ulong;

// Logging to <dll dir>/SS2CoopLobby.log (and the engine console once it is available).
void LogInit(void *hModule, const char* filepath);
void Log(const char *fmt, ...);   // wsprintfA format (%d %u %x %s %c), max ~900 chars

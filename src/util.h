#pragma once
#include <windows.h>
#include "stdint.h"
#include <string.h>

// Logging to <dll dir>/ASS2R_Debug.log (and the engine console once it is available).
void LogInit(void *hModule, const char* filepath);
void Log(const char *fmt, ...);   // wsprintfA format (%d %u %x %s %c), max ~900 chars


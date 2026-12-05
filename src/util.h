#pragma once
#include <windows.h>
#include "stdint.h"
#include <string>

// Logging to <dll dir>/SS2CoopLobby.log (and the engine console once it is available).
void LogInit(void *hModule, const char* filepath);
void Log(const char *fmt, ...);   // wsprintfA format (%d %u %x %s %c), max ~900 chars


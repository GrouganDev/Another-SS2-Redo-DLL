// CRT-less helpers: strings, logging, configuration.
#pragma once
#include "win32.h"

extern "C" void *memset(void *dst, int c, unsigned int n);
extern "C" void *memcpy(void *dst, const void *src, unsigned int n);

int  StrLen(const char *s);
int  StrCmp(const char *a, const char *b);
int  StrNCmp(const char *a, const char *b, int n);
void StrCopy(char *dst, const char *src, int cap);      // always NUL-terminates
void StrCat(char *dst, const char *src, int cap);
const char *StrFileName(const char *path);              // pointer after the last '/' or '\'
void StrFileBase(char *dst, const char *path, int cap); // file name without extension

// Logging to <dll dir>/SS2CoopLobby.log (and the engine console once it is available).
void LogInit(void *hModule, const char* filepath);
void Log(const char *fmt, ...);   // wsprintfA format (%d %u %x %s %c), max ~900 chars

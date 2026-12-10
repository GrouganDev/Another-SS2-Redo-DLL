#include "util.h"
#include <stdarg.h>
#include <stdio.h>

// ---------------------------------------------------------------------------------------------
static char g_dllDir[300];
static char g_logPath[320];
static int  g_logOk = 0;

static void ModuleDir(void *hModule, char *out, int cap) {
  char buf[300];
  u32 n = GetModuleFileNameA((HMODULE)hModule, buf, sizeof(buf));
  if (n == 0 || n >= sizeof(buf)) { strncpy(out, ".\\", cap); return; }
  int cut = 0;
  for (int i = 0; buf[i]; i++)
    if (buf[i] == '\\' || buf[i] == '/') cut = i + 1;
  buf[cut] = 0;
  strncpy(out, buf, cap);
}

void LogInit(void *hModule, const char* filename) {
  ModuleDir(hModule, g_dllDir, sizeof(g_dllDir));
  strncpy(g_logPath, g_dllDir, sizeof(g_logPath));
  strncpy(g_logPath, filename, sizeof(g_logPath));
  void *h = CreateFileA(g_logPath, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0,
                        CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
  if (h != INVALID_HANDLE_VALUE) { CloseHandle(h); g_logOk = 1; }
}

// Engine console hook-up
void (*g_consoleSink)(const char *line) = 0;

void Log(const char *fmt, ...) {
  char msg[1024];
  char line[1100];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(msg, sizeof(msg), fmt, ap);
  va_end(ap);
  SYSTEMTIME st;
  GetLocalTime(&st);
  wsprintfA(line, "[%02d:%02d:%02d.%03d] %s\r\n", st.wHour, st.wMinute, st.wSecond,
            st.wMilliseconds, msg);
  OutputDebugStringA(line);
  if (g_logOk) {
    void *h = CreateFileA(g_logPath, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0,
                          OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (h != INVALID_HANDLE_VALUE) {
      u32 w;
      SetFilePointer(h, 0, 0, FILE_END);
      WriteFile(h, line, strlen(line), LPDWORD(&w), 0);
      CloseHandle(h);
    }
  }
  if (g_consoleSink) {
    // The engine formatter interprets '%': replace it to stay safe.
    for (char *p = msg; *p; p++)
      if (*p == '%') *p = '#';
    strncat(msg, "\n", sizeof(msg));
    g_consoleSink(msg);
  }
}
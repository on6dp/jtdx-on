// ON6DP: see crashreport.h (Windows only)
#include "crashreport.h"
#include <windows.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <exception>

namespace
{
  wchar_t g_file[MAX_PATH * 2];
  char g_version[48];
  char g_stage[64] = "starting";
  LPTOP_LEVEL_EXCEPTION_FILTER g_previous {nullptr};
  volatile LONG g_busy {0};
  bool g_installed {false};

  // unattended runs (the build's own test): no window, no Windows error report
  bool quiet ()
  {
    return 0 != GetEnvironmentVariableA ("JTDXON_CRASH_QUIET", nullptr, 0);
  }

  void put (HANDLE f, char const * text)
  {
    DWORD written;
    WriteFile (f, text, static_cast<DWORD> (strlen (text)), &written, nullptr);
  }

  // "module.dll + 0x1234": enough to find the place again in the build
  void where (HANDLE f, char const * label, void const * address)
  {
    char module[MAX_PATH] = "?";
    unsigned long long offset = reinterpret_cast<unsigned long long> (address);
    HMODULE h {nullptr};
    if (GetModuleHandleExA (GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT
                            , static_cast<LPCSTR> (address), &h) && h)
      {
        char full[MAX_PATH];
        DWORD const len = GetModuleFileNameA (h, full, sizeof full);
        if (len && len < sizeof full)
          {
            char const * base = strrchr (full, '\\');
            strncpy (module, base ? base + 1 : full, sizeof module - 1);
            module[sizeof module - 1] = 0;
          }
        offset -= reinterpret_cast<unsigned long long> (h);
      }
    char line[MAX_PATH + 96];
    snprintf (line, sizeof line, "%s%s + 0x%llx\r\n", label, module, offset);
    put (f, line);
  }

  // the chain of calls that led there, innermost first
  void stack (HANDLE f, CONTEXT const * from)
  {
#ifdef _WIN64
    CONTEXT c = *from;
    for (int i = 0; i < 60 && c.Rip; ++i)
      {
        where (f, "  ", reinterpret_cast<void const *> (c.Rip));
        DWORD64 base {0};
        PRUNTIME_FUNCTION fn = RtlLookupFunctionEntry (c.Rip, &base, nullptr);
        if (fn)
          {
            PVOID data {nullptr};
            DWORD64 frame {0};
            RtlVirtualUnwind (UNW_FLAG_NHANDLER, base, c.Rip, fn, &c, &data, &frame, nullptr);
          }
        else
          {
            // a leaf function: its return address is on top of the stack
            if (IsBadReadPtr (reinterpret_cast<void const *> (c.Rsp), sizeof (DWORD64))) break;
            c.Rip = *reinterpret_cast<DWORD64 const *> (c.Rsp);
            c.Rsp += sizeof (DWORD64);
          }
      }
#else
    (void) f;
    (void) from;
#endif
  }

  void tell ()
  {
    if (quiet ()) return;
    wchar_t text[MAX_PATH * 2 + 256];
    _snwprintf (text, sizeof text / sizeof text[0]
                , L"JTDX-ON s'est arr\u00eat\u00e9 sur une erreur.\nJTDX-ON stopped on an error.\n\nRapport / Report:\n%ls"
                , g_file);
    text[sizeof text / sizeof text[0] - 1] = 0;
    MessageBoxW (nullptr, text, L"JTDX-ON", MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TASKMODAL);
  }

  // one report: a heading, what happened, where, and the call stack
  void report (char const * what, void const * at, CONTEXT const * context)
  {
    HANDLE f = CreateFileW (g_file, FILE_APPEND_DATA, FILE_SHARE_READ, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f != INVALID_HANDLE_VALUE)
      {
        SYSTEMTIME t;
        GetSystemTime (&t);
        char line[160];
        snprintf (line, sizeof line, "==== JTDX-ON %s  %04d-%02d-%02d %02d:%02d:%02d UTC  (%s)\r\n"
                  , g_version, t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, g_stage);
        put (f, line);
        put (f, what);
        put (f, "\r\n");
        if (at) where (f, "at ", at);
        put (f, "call stack:\r\n");
        stack (f, context);
        put (f, "\r\n");
        CloseHandle (f);
      }
    tell ();
  }

  LONG WINAPI on_exception (EXCEPTION_POINTERS * info)
  {
    if (InterlockedExchange (&g_busy, 1)) return EXCEPTION_CONTINUE_SEARCH;   // a fault while reporting one
    EXCEPTION_RECORD const * r = info->ExceptionRecord;
    char what[160];
    if (EXCEPTION_ACCESS_VIOLATION == r->ExceptionCode && r->NumberParameters >= 2)
      {
        snprintf (what, sizeof what, "exception 0x%08lx (access violation %s 0x%llx)"
                  , static_cast<unsigned long> (r->ExceptionCode)
                  , 1 == r->ExceptionInformation[0] ? "writing" : 8 == r->ExceptionInformation[0] ? "executing" : "reading"
                  , static_cast<unsigned long long> (r->ExceptionInformation[1]));
      }
    else
      {
        snprintf (what, sizeof what, "exception 0x%08lx", static_cast<unsigned long> (r->ExceptionCode));
      }
    report (what, r->ExceptionAddress, info->ContextRecord);
    if (quiet ()) return EXCEPTION_EXECUTE_HANDLER;
    // on to what was there before (Windows then records the crash as usual)
    return g_previous && g_previous != on_exception ? g_previous (info) : EXCEPTION_CONTINUE_SEARCH;
  }

  void on_abort (int)
  {
    if (InterlockedExchange (&g_busy, 1)) return;
    CONTEXT c;
    RtlCaptureContext (&c);
    report ("abort () - a fatal error found by the program itself", nullptr, &c);
  }

  void on_terminate ()
  {
    if (!InterlockedExchange (&g_busy, 1))
      {
        char what[240] = "uncaught C++ exception";
        if (auto e = std::current_exception ())
          {
            try
              {
                std::rethrow_exception (e);
              }
            catch (std::exception const& x)
              {
                snprintf (what, sizeof what, "uncaught C++ exception: %s", x.what ());
              }
            catch (...)
              {
              }
          }
        CONTEXT c;
        RtlCaptureContext (&c);
        report (what, nullptr, &c);
      }
    abort ();
  }
}

void crash_report_install (wchar_t const * file, char const * version)
{
  wcsncpy (g_file, file, sizeof g_file / sizeof g_file[0] - 1);
  g_file[sizeof g_file / sizeof g_file[0] - 1] = 0;
  strncpy (g_version, version, sizeof g_version - 1);
  g_version[sizeof g_version - 1] = 0;
  if (g_installed) return;
  g_installed = true;
  g_previous = SetUnhandledExceptionFilter (on_exception);
  signal (SIGABRT, on_abort);
  std::set_terminate (on_terminate);
}

void crash_report_stage (char const * stage)
{
  strncpy (g_stage, stage, sizeof g_stage - 1);
  g_stage[sizeof g_stage - 1] = 0;
}

bool keep_with_parent (unsigned long long pid)
{
  // one job for all the children, never closed by us: Windows closes it when
  // this program ends, and "kill on job close" then stops what is in it
  static HANDLE job {nullptr};
  if (!job)
    {
      job = CreateJobObjectW (nullptr, nullptr);
      if (!job) return false;
      JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits;
      memset (&limits, 0, sizeof limits);
      limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
      if (!SetInformationJobObject (job, JobObjectExtendedLimitInformation, &limits, sizeof limits))
        {
          CloseHandle (job);
          job = nullptr;
          return false;
        }
    }
  HANDLE child = OpenProcess (PROCESS_SET_QUOTA | PROCESS_TERMINATE, FALSE, static_cast<DWORD> (pid));
  if (!child) return false;
  bool const ok = 0 != AssignProcessToJobObject (job, child);
  CloseHandle (child);
  return ok;
}

#ifndef CRASHREPORT_H
#define CRASHREPORT_H
// ON6DP: what JTDX-ON does about its own sudden stops (Windows).
//
//  crash_report_install  from then on an access violation, an abort () or an
//                        uncaught C++ exception appends a report to the file
//                        given - what happened, where, and the call stack as
//                        "module + offset" lines - and tells the operator
//                        where that file is
//  crash_report_stage    a word on what the program is doing (starting,
//                        running, closing...), written at the top of the report
//  keep_with_parent      Windows stops this child process when JTDX-ON ends,
//                        however it ends: a crash used to leave the decoder
//                        (jtdxonjt9.exe) running
//
// Elsewhere these do nothing.
#ifdef _WIN32
void crash_report_install (wchar_t const * file, char const * version);
void crash_report_stage (char const * stage);
bool keep_with_parent (unsigned long long pid);
#else
inline void crash_report_install (wchar_t const *, char const *) {}
inline void crash_report_stage (char const *) {}
inline bool keep_with_parent (unsigned long long) {return false;}
#endif
#endif

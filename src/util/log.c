#include "log.h"

#include <stdarg.h>
#include <stdio.h>
#include <time.h>

#include "types.h"

#define RED(s)     "\x1b[31m"s"\x1b[0m"
#define BRED(s)    "\x1b[91m"s"\x1b[0m"
#define GREEN(s)   "\x1b[32m"s"\x1b[0m"
#define BGREEN(s)  "\x1b[92m"s"\x1b[0m"
#define YELLOW(s)  "\x1b[33m"s"\x1b[0m"
#define BYELLOW(s) "\x1b[93m"s"\x1b[0m"
#define BLUE(s)    "\x1b[34m"s"\x1b[0m"
#define BBLUE(s)   "\x1b[94m"s"\x1b[0m"
#define CYAN(s)    "\x1b[35m"s"\x1b[0m"
#define BWHITE(s)  "\x1b[97m"s"\x1b[0m"

#define DIMMED(s)  "\x1b[2m"s"\x1b[0m"

const cstr levels[] = { BWHITE("TRACE"), BBLUE("DEBUG"), BGREEN(" LOG "), BYELLOW(" WARN"), BRED("ERROR") };

const u32 TRACE = 0;
const u32 DEBUG = 1;
const u32 LOG = 2;
const u32 WARN = 3;
const u32 ERROR = 4;

#ifndef NDEBUG

const u32 MIN_LEVEL = 0;

#else

const u32 MIN_LEVEL = 2;

#endif

static void _logmsg(u32 level, char* message) {

  if (level < MIN_LEVEL) return;

  time_t raw_time;
  const struct tm* time_info;
  char time_str[16];

  time(&raw_time);
  time_info = localtime(&raw_time);
  strftime(time_str, sizeof(time_str), "%T", time_info);

  if (level == 4) {
    fprintf(stderr, "[" DIMMED("%s") "] (" BRED("ERROR") "): %s\n", time_str, message);
    return;
  }

  cstr level_str;

  if (level > 4) level_str = "???";
  else level_str = levels[level];
  
  printf("[" DIMMED("%s") "] (%s): %s\n", time_str, level_str, message);
}

void tracemsg(char* format, ...) {
  char message[512];

  va_list args;
  va_start(args, format);

  if (vsprintf(message, format, args) < 0) {
    perror("#tracemsg(): asprintf error");
    va_end(args);
    return;
  }

  va_end(args);
  _logmsg(TRACE, message);
}

void debugmsg(char* format, ...) {
  char message[512];

  va_list args;
  va_start(args, format);

  if (vsprintf(message, format, args) < 0) {
    perror("#tracemsg(): asprintf error");
    va_end(args);
    return;
  }

  va_end(args);
  _logmsg(DEBUG, message);
}

void logmsg(char* format, ...) {
  char message[512];

  va_list args;
  va_start(args, format);

  if (vsprintf(message, format, args) < 0) {
    perror("#tracemsg(): asprintf error");
    va_end(args);
    return;
  }

  va_end(args);
  _logmsg(LOG, message);
}

void warnmsg(char* format, ...) {
  char message[512];

  va_list args;
  va_start(args, format);

  if (vsprintf(message, format, args) < 0) {
    perror("#tracemsg(): asprintf error");
    va_end(args);
    return;
  }

  va_end(args);
  _logmsg(WARN, message);
}

void errormsg(char* format, ...) {
  char message[512];

  va_list args;
  va_start(args, format);

  if (vsprintf(message, format, args) < 0) {
    perror("#tracemsg(): asprintf error");
    va_end(args);
    return;
  }

  va_end(args);
  _logmsg(ERROR, message);
}

#include "app.h"
#include <sys/time.h>

static const char* const DAY_S[7]  = {"MIN", "SEN", "SEL", "RAB", "KAM", "JUM", "SAB"};
static const char* const DAY_L[7]  = {"MINGGU", "SENIN", "SELASA", "RABU", "KAMIS", "JUMAT", "SABTU"};
static const char* const MON_S[12] = {"JAN", "FEB", "MAR", "APR", "MEI", "JUN",
                                      "JUL", "AGU", "SEP", "OKT", "NOV", "DES"};

const char* dayShort(int w)   { return DAY_S[(unsigned)w % 7]; }
const char* dayLong(int w)    { return DAY_L[(unsigned)w % 7]; }
const char* monthShort(int m) { return MON_S[(unsigned)m % 12]; }

// Bentuk string TZ POSIX dari offset menit. POSIX membalik tanda:
// UTC+7 ditulis "UTC-7", UTC-5:30 ditulis "UTC+5:30".
static void tzString(char* out, size_t n) {
  int off = cfg.tzMin;
  char sign = off > 0 ? '-' : '+';
  int a = abs(off);
  int h = a / 60, m = a % 60;
  if (off == 0)      snprintf(out, n, "UTC0");
  else if (m == 0)   snprintf(out, n, "UTC%c%d", sign, h);
  else               snprintf(out, n, "UTC%c%d:%02d", sign, h, m);
}

static char tzBuf[24] = "UTC-7";

void timeApplyTz() {
  tzString(tzBuf, sizeof(tzBuf));
  setenv("TZ", tzBuf, 1);
  tzset();
}

const char* timeTzString() { return tzBuf; }

void timeInit() { timeApplyTz(); }

time_t timeEpoch() { return time(nullptr); }

bool timeValid() { return timeEpoch() > 1700000000L; }   // lewat 14 Nov 2023

void timeNow(struct tm& t) {
  time_t n = timeEpoch();
  localtime_r(&n, &t);
}

void timeSetEpochMs(int64_t ms) {
  struct timeval tv;
  tv.tv_sec  = (time_t)(ms / 1000);
  tv.tv_usec = (suseconds_t)((ms % 1000) * 1000);
  settimeofday(&tv, nullptr);
}

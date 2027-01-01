#pragma once

#include "types.h"

// A date and a time of day. The names of the fields are guesses.
class CSystemTime {
public:
  CSystemTime();

  static CSystemTime GetCurrentTime();
  static CSystemTime Convert(const long& seconds); // since 1970

private:
  inline CSystemTime(int year, uchar month, uchar day, uchar hour, uchar minute, uchar second)
  : mMonth(month), mDay(day), mYear(year), mHour(hour), mMinute(minute), mSecond(second) {}

  uchar mMonth;
  uchar mDay;
  int mYear;
  uchar mHour;
  uchar mMinute;
  uchar mSecond;
};
CHECK_SIZEOF(CSystemTime, 0xc);

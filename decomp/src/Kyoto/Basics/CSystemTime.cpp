#include "Kyoto/Basics/CSystemTime.hpp"

#include "nn/time.hpp"

struct nn::Result {
  uint value;
};

struct nn::time::CalendarAdditionalInfo {
  int dayOfTheWeek;
  int dayOfTheYear;
  char zone[0x10];
};

CSystemTime::CSystemTime() : mMonth(0), mDay(0), mYear(0), mHour(0), mMinute(0), mSecond(0) {}

CSystemTime CSystemTime::GetCurrentTime() {
  nn::time::PosixTime now;
  nn::time::StandardUserSystemClock::GetCurrentTime(&now);
  return Convert(now.value);
}

CSystemTime CSystemTime::Convert(const long& seconds) {
  nn::time::PosixTime time;
  time.value = seconds;
  nn::time::CalendarTime calendar;
  nn::time::CalendarAdditionalInfo info;
  nn::time::ToCalendarTime(&calendar, &info, time);
  return CSystemTime(calendar.year, uchar(calendar.month), uchar(calendar.day), uchar(calendar.hour),
                     uchar(calendar.minute), uchar(calendar.second));
}

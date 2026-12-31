#pragma once

#include "types.h"

// Only what the game uses.
namespace nn {
struct Result;

namespace time {
struct PosixTime {
  long value; // seconds since 1970
};

struct CalendarTime {
  short year;
  signed char month;
  signed char day;
  signed char hour;
  signed char minute;
  signed char second;
};

struct CalendarAdditionalInfo;

class StandardUserSystemClock {
public:
  static Result GetCurrentTime(PosixTime* time);
};

Result ToCalendarTime(CalendarTime* calendar, CalendarAdditionalInfo* info, const PosixTime& time);
} // namespace time
} // namespace nn

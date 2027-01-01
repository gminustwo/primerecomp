#pragma once

#include "types.h"

// Up to 32 slots that threads take and give back without a lock.
class CConcurrentSlotReservation {
public:
  explicit CConcurrentSlotReservation(uint count);

  void FreeAllSlots();
  bool ReserveSlot(uint& slot);
  bool ReserveLastSlot(uint& slot);
  void FreeSlot(uint slot);
  bool AllSlotsAreFree() const;

private:
  // The count when none is.
  uint FindFreeSlot(uint free, uint count) const;

  uint mCount;
  uint mFree; // a bit for each
};
CHECK_SIZEOF(CConcurrentSlotReservation, 0x8);

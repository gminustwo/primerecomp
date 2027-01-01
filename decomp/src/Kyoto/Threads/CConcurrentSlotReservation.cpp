#include "Kyoto/Threads/CConcurrentSlotReservation.hpp"

CConcurrentSlotReservation::CConcurrentSlotReservation(uint count) : mCount(count), mFree(0) { FreeAllSlots(); }

void CConcurrentSlotReservation::FreeAllSlots() {
  __atomic_store_n(&mFree, uint(~(~0ul << mCount)), __ATOMIC_RELEASE);
}

bool CConcurrentSlotReservation::ReserveSlot(uint& slot) {
  uint free = __atomic_load_n(&mFree, __ATOMIC_ACQUIRE);
  while (true) {
    const uint found = FindFreeSlot(free, mCount);
    if (found == mCount) {
      return false;
    }
    if (__atomic_compare_exchange_n(&mFree, &free, free & ~(1u << found), true, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
      slot = found;
      return true;
    }
  }
}

uint CConcurrentSlotReservation::FindFreeSlot(uint free, uint count) const {
  uint slot = 0;
  while ((free & 1) == 0 && slot < count) {
    free >>= 1;
    ++slot;
  }
  return slot;
}

bool CConcurrentSlotReservation::ReserveLastSlot(uint& slot) {
  uint free = __atomic_load_n(&mFree, __ATOMIC_ACQUIRE);
  const uint last = mCount - 1;
  const uint bit = 1u << last;
  while ((free & bit) != 0) {
    if (__atomic_compare_exchange_n(&mFree, &free, free & ~bit, true, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
      slot = last;
      return true;
    }
  }
  return false;
}

void CConcurrentSlotReservation::FreeSlot(uint slot) {
  const uint bit = uint(1ul << slot);
  uint free = __atomic_load_n(&mFree, __ATOMIC_ACQUIRE);
  while (!__atomic_compare_exchange_n(&mFree, &free, free | bit, false, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
  }
}

bool CConcurrentSlotReservation::AllSlotsAreFree() const {
  return __atomic_load_n(&mFree, __ATOMIC_ACQUIRE) == uint(~(~0ul << mCount));
}

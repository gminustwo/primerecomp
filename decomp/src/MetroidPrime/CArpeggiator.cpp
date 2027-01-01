#include "MetroidPrime/CArpeggiator.hpp"

#include "Kyoto/CRandom16.hpp"

CArpeggiator::CArpeggiator() : mMode(kM_Up), mRepeats(1), mStep(0), mRepeatsLeft(0) {}

void CArpeggiator::Reset() {
  mStep = 0;
  mRepeatsLeft = mRepeats - 1;
}

void CArpeggiator::Advance() {
  if (mRepeatsLeft == 0) {
    mRepeatsLeft = mRepeats - 1;
    ++mStep;
  } else {
    --mRepeatsLeft;
  }
}

int CArpeggiator::GetNoteIndex(CRandom16& random, int count) {
  if (count == 0) {
    mStep = 0;
    return -1;
  }
  if (count == 1) {
    return 0;
  }
  switch (mMode) {
  case kM_Up:
  case kM_AsPlayed:
    return int(mStep % uint(count));
  case kM_Down:
    return count - 1 - int(mStep % uint(count));
  case kM_UpDown: {
    const int around = 2 * (count - 1);
    const int at = int(mStep % uint(around));
    return at < count ? at : around - at;
  }
  case kM_UpDownRepeat: {
    const int at = int(mStep % uint(2 * count));
    return at < count ? at : 2 * (count - 1) + 1 - at;
  }
  case kM_DownUp: {
    const int around = 2 * (count - 1);
    const int at = int(mStep % uint(around));
    return count - 1 - (at < count ? at : around - at);
  }
  case kM_DownUpRepeat: {
    const int at = int(mStep % uint(2 * count));
    return count - 1 - (at < count ? at : 2 * (count - 1) + 1 - at);
  }
  case kM_Random:
    return random.Next() % count;
  default:
    return -1;
  }
}

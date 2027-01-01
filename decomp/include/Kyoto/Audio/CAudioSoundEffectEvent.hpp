#pragma once

#include "Kyoto/CObjectId.hpp"
#include "types.h"

class CInputStream;

// What a sound tells those who listen, when it comes to some point.
class CAudioSoundEffectEvent {
public:
  CAudioSoundEffectEvent(CInputStream& in, const CObjectId& sound);
  CAudioSoundEffectEvent(const CObjectId& id, uint value, const CObjectId& sound);

  // These are guesses.
  inline const CObjectId& GetId() const { return mId; }
  inline uint GetValue() const { return mValue; }
  inline bool operator==(const CAudioSoundEffectEvent& other) const {
    return mValue == other.mValue && mId == other.mId;
  }

private:
  CObjectId mId;
  uint mValue;
};
CHECK_SIZEOF(CAudioSoundEffectEvent, 0x14);

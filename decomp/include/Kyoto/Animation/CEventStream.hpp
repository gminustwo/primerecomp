#pragma once

#include "Kyoto/Animation/CEventId.hpp"
#include "types.h"

class CChar;
class CGraphAnim;
class CGraphNodePath;

// The events of an animation, one after the other by time. The names of the fields are guesses.
class CEventStream {
public:
  static const float skEventTimeScale;

  void SignalEvents(CChar& chr, const CGraphAnim* anim, const CGraphNodePath& path) const;

  inline uint GetCount() const { return mCount; } // 0: there are no more
  inline float GetTime() const { return float(mTime) * skEventTimeScale; }
  inline const CEventId& GetEvent(uint i) const { return mEvents[i]; }
  inline const CEventStream* GetNext() const {
    return reinterpret_cast< const CEventStream* >(reinterpret_cast< const uint* >(this) + 1 + mCount);
  }

private:
  uint mTime : 24;
  uint mCount : 8;
  CEventId mEvents[1]; // as many as there are
};

// Where in them an animation is. The names of the fields are guesses.
class CEventStreamInst {
public:
  CEventStreamInst(const CEventStream* stream);

  // Time is in the pass through the animation that loop counts.
  void Update(float time, int loop, CChar& chr, const CGraphAnim* anim, const CGraphNodePath& path);
  void Skip(float time, int loop);
  float FindUserEvent_Deprecate(const CChar& chr, uint event); // its time, or -1

  // The same, inlined by the game elsewhere; the name is a guess.
  inline void SkipTo(float time, int loop) {
    const CEventStream* at = GetCurrent();
    if (mLoop < loop) {
      mOffset = 0;
      at = mStream;
    }
    mLoop = loop;
    while (at->GetTime() < time) {
      at = at->GetNext();
      SetCurrent(at);
    }
  }

private:
  inline const CEventStream* GetCurrent() const {
    return reinterpret_cast< const CEventStream* >(reinterpret_cast< const char* >(mStream) + mOffset);
  }
  inline void SetCurrent(const CEventStream* at) {
    mOffset = uint(reinterpret_cast< const char* >(at) - reinterpret_cast< const char* >(mStream));
  }

  int mLoop;
  uint mOffset;
  const CEventStream* mStream;
};
CHECK_SIZEOF(CEventStreamInst, 0x10);

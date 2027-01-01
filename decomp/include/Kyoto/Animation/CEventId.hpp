#pragma once

#include "types.h"

// An event of an animation or of a state: what it does and when. The names are guesses.
struct CEventId {
  inline uint GetAction() const { return mId & 0x7ffffff; }
  inline bool HasAction() const { return (~mId & 0x7ffffff) != 0; }
  inline uint GetQueue() const { return mId >> 27 & 3; } // 3 is as good as 0
  inline bool IsForFading() const { return int(mId) >= 0; } // also from an animation that fades out

  uint mId;
};
CHECK_SIZEOF(CEventId, 0x4);

// One that is to be done.
struct SQueuedEvent {
  inline SQueuedEvent(const CEventId& id, int anim) : mId(id), mAnim(anim) {}

  CEventId mId;
  int mAnim; // the graph's node, -1 if it's from a state
};
CHECK_SIZEOF(SQueuedEvent, 0x8);

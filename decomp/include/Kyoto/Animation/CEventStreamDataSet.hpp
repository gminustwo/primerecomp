#pragma once

#include "types.h"

class CDataStream;
class CEventStream;

// The events of all animations of a character. The names of the fields are guesses.
class CEventStreamDataSet {
public:
  struct SNode {
    inline SNode(short anim, short size) : mAnim(anim), mSize(size) {}
    static SNode* New(short anim, short size);

    inline const CEventStream* GetStream() const { return reinterpret_cast< const CEventStream* >(this + 1); }

    short mAnim;
    short mSize; // of the stream that follows
  };

  CEventStreamDataSet(int count);
  ~CEventStreamDataSet();
  static CEventStreamDataSet* New(int count);
  static CEventStreamDataSet* Load(CDataStream& in);

  inline int GetCount() const { return mCount; }
  inline const SNode* GetNode(int i) const { return mNodes[i]; }

private:
  int mCount;
  SNode** mNodes;
};
CHECK_SIZEOF(CEventStreamDataSet, 0x10);

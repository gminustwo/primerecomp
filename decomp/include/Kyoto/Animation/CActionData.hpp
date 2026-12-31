#pragma once

#include "Kyoto/Animation/CEventId.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CActionData;
class CActionStream;
class CDataStream;

// Which effects an action may start. The names of the fields are guesses.
class CActionInfo {
public:
  CActionInfo(CDataStream& in);

  bool GatherEffectIds(const CActionData* data, rstl::vector< int >& ids) const; // whether there are any

private:
  short mFirstEffect;
  short mEffectCount;
};
CHECK_SIZEOF(CActionInfo, 0x4);

// What a character's events do. The names of the fields are guesses.
class CActionData {
public:
  CActionData(int actionCount, int effectIdCount, int eventCount, int extCount, int extTextSize);
  ~CActionData();
  static CActionData* New(int actionCount, int effectIdCount, int eventCount, int extCount, int extTextSize);
  static CActionData* Load(CDataStream& in);

  const CActionStream* GetExtActionByIdx(int idx, int which) const;
  int GetExtIdxByHash(uint hash) const; // -1: none

  // The game inlines these; the names are guesses.
  inline const CActionStream* GetAction(const CEventId& event) const { return mActions[event.GetAction()]; }
  inline const CActionStream* GetAction(int idx) const { return mActions[idx]; }
  inline const CActionInfo& GetInfo(int idx) const { return mInfos[idx]; }
  inline const int* GetEffectIds() const { return mEffectIds; }
  // Of a state: which is 0 when it comes, 1 when it goes.
  inline const CEventId& GetStateEvent(int state, int which) const { return mEventIds[(state << 1) | which]; }
  inline bool HasParticles() const { return mHasParticles; }
  inline bool HasSounds() const { return mHasSounds; }
  inline bool HasUserEvents() const { return mHasUserEvents; }
  inline bool HasScriptEvents() const { return mHasScriptEvents; }

private:
  CActionStream** mActions;
  short mActionCount;
  short mEventCount;
  ushort mHasParticles : 1; // which kinds of events there are
  ushort mHasSounds : 1;
  ushort mHasUserEvents : 1;
  ushort mHasScriptEvents : 1;
  ushort mUnused : 12;
  short mEffectIdCount;
  CActionInfo* mInfos;
  int* mEffectIds;
  CEventId* mEventIds;
  short mExtCount; // actions that others start by name
  short mExtTextSize;
  uint* mExtHashes; // the start of the block with these three
  ushort (*mExtActions)[2];
  const char** mExtNames;
};
CHECK_SIZEOF(CActionData, 0x48);

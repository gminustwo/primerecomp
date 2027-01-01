#pragma once

#include "Kyoto/SResTag.hpp"
#include "types.h"

class CDataStream;
class CObjectId;
class COutputStream;
class CParamSet32;
class CToken;
class IObjectStore;

// The effects that a character's animations start. The names of the fields are guesses.
class CEffectSet {
public:
  CEffectSet(short effectCount, short paramSetCount);
  ~CEffectSet();
  static CEffectSet* New(short effectCount, short paramSetCount);
  static CEffectSet* Load(CDataStream& in);
  void PutTo(COutputStream& out) const;

  bool LockTokens(IObjectStore& store, const CObjectId& requester);
  void ReleaseTokens() const;
  bool SetEffectByIdx(int idx, CToken* token) const; // now owns it, or deletes it
  bool SetParamSetByIdx(int idx, CParamSet32* set);  // the same
  CToken* GetEffectByIdx(int idx) const;
  const SResTag* GetTagByIdx(int idx) const;
  const CParamSet32* GetParamSetByIdx(int idx) const;

  inline int GetEffectCount() const { return mEffectCount; }

private:
  short mEffectCount;
  short mParamSetCount;
  CToken** mEffects; // all three are in one block, the first one that isn't empty starts it
  CParamSet32** mParamSets;
  SResTag* mTags; // of the effects
};
CHECK_SIZEOF(CEffectSet, 0x20);

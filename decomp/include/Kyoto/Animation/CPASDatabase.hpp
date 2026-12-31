#pragma once

#include "Kyoto/Animation/CPASAnimState.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;
class CPASAnimParmData;
class CRandom16;

// A character's animations, by what they are for.
class CPASDatabase {
public:
  CPASDatabase();
  CPASDatabase(const CPASDatabase& other);
  explicit CPASDatabase(CInputStream& in);

  void AddAnimState(CPASAnimState&& state);
  CPASSearchResult FindFirstAnimation(const CPASAnimParmData& data, float weight, int ignore) const;
  CPASSearchResult FindBestAnimation(const CPASAnimParmData& data, CRandom16& random, int ignore) const;
  bool HasAnimState(int id) const;
  const CPASAnimState* GetAnimState(int id) const;  // has to be there
  const CPASAnimState* FindAnimState(int id) const; // null: none
  void PutTo(COutputStream& out) const;

  inline int GetNumAnimStates() const { return mStates.size(); }
  inline const CPASAnimState& GetAnimStateByIndex(int index) const { return mStates[index]; }

private:
  typedef rstl::vector< CPASAnimState > TStates;

  // The game inlines it; the name is a guess.
  inline TStates::const_iterator Find(int id) const;

  TStates mStates; // sorted by their ids
};
CHECK_SIZEOF(CPASDatabase, 0x10);

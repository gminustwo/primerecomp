#pragma once

#include "Kyoto/Animation/CPASAnimInfo.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASParmInfo.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;
class CRandom16;

// How well an animation fits, and which one it is. The game's symbols have the name, but not that this is it.
class CPASSearchResult : public rstl::pair< float, int > {
public:
  inline CPASSearchResult(float weight, int anim, int index, int others = 0)
  : rstl::pair< float, int >(weight, anim), mIndex(index), mOthers(others) {}

  int mIndex;  // in the state's list
  int mOthers; // how many more fit as well
};
CHECK_SIZEOF(CPASSearchResult, 0x10);

// The animations of one state.
class CPASAnimState {
public:
  typedef rstl::reserved_vector< CPASAnimParm, 8 > Parms;

  CPASAnimState(int id);
  CPASAnimState(int id, uint parmCount);
  CPASAnimState(NPASDatabase::EFileVersion version, CInputStream& in);
  CPASAnimState(const CPASAnimState& other);
  inline CPASAnimState(CPASAnimState&& other) = default;
  ~CPASAnimState();

  const CPASParmInfo& GetParameterInfo(uint index) const;
  void SetParameterInfo(uint index, const CPASParmInfo& info);
  const CPASAnimInfo& GetAnimInfoByIndex(uint index) const;
  CPASAnimParm GetAnimParmDataByIndex(uint anim, uint parm) const;
  void AddAnimParmData(int anim, const Parms& parms);
  // The first one that fits well enough.
  CPASSearchResult FindFirstAnimation(const Parms& parms, float weight, int ignore) const;
  CPASSearchResult FindBestAnimation(const Parms& parms, CRandom16& random, int ignore) const;
  CPASSearchResult PickRandomAnimation(CRandom16& random) const;
  void PutTo(NPASDatabase::EFileVersion version, COutputStream& out) const;

  inline int GetStateId() const { return mStateId; }
  inline int GetNumAnims() const { return mAnims.size(); }
  inline int GetNumParameters() const { return mParmInfos.size(); } // the name is a guess
  inline bool operator<(const CPASAnimState& other) const { return mStateId < other.mStateId; }

private:
  static const int skAnyValue = -2; // of an animation, for an enum; the name is a guess

  float ComputeExactMatchWeight(const CPASParmInfo& info, const CPASAnimParm& parm,
                                CPASAnimParm::UParmValue value) const;
  float ComputePercentErrorWeight(const CPASParmInfo& info, const CPASAnimParm& parm,
                                  CPASAnimParm::UParmValue value) const;
  float ComputeAngularPercentErrorWeight(const CPASParmInfo& info, const CPASAnimParm& parm,
                                         CPASAnimParm::UParmValue value) const;
  // The game inlines it; the name is a guess.
  inline float ComputeWeight(const CPASParmInfo& info, const CPASAnimParm& parm,
                             const CPASAnimParm::UParmValue& value) const;

  int mStateId;
  rstl::vector< CPASParmInfo > mParmInfos;
  rstl::vector< CPASAnimInfo > mAnims;
  mutable rstl::vector< CPASSearchResult > mSelectionCache;
  NPASDatabase::EFileVersion mVersion;
};
CHECK_SIZEOF(CPASAnimState, 0x40);

#pragma once

#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CChar;
class CInputStream;
class CRandom16;

// The animation a state wants: a state of the character's animation database and the parameters to choose by.
class CFSMParameterData {
public:
  typedef rstl::reserved_vector< CPASAnimParm, 8 > Parms;

  inline CFSMParameterData() : mStateId(-1), mParms(8, CPASAnimParm::NoParameter()) {}
  CFSMParameterData(int stateId, const Parms& parms);
  explicit CFSMParameterData(CInputStream& in);

  CPASSearchResult GetFirstAnimationId(const CChar& character, float time) const;
  CPASSearchResult GetAnimationId(const CChar& character, CRandom16& random) const;

  inline int GetStateId() const { return mStateId; }
  inline const Parms& GetParms() const { return mParms; }

private:
  int mStateId;
  Parms mParms;
};
CHECK_SIZEOF(CFSMParameterData, 0x48);

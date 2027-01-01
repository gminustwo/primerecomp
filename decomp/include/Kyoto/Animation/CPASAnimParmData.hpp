#pragma once

#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// Asks for an animation: the state it belongs to and what else it should be like.
class CPASAnimParmData {
public:
  typedef rstl::reserved_vector< CPASAnimParm, 8 > Parms;

  inline explicit CPASAnimParmData(int stateId,
                                   const CPASAnimParm& parm1 = CPASAnimParm::NoParameter(),
                                   const CPASAnimParm& parm2 = CPASAnimParm::NoParameter(),
                                   const CPASAnimParm& parm3 = CPASAnimParm::NoParameter(),
                                   const CPASAnimParm& parm4 = CPASAnimParm::NoParameter(),
                                   const CPASAnimParm& parm5 = CPASAnimParm::NoParameter(),
                                   const CPASAnimParm& parm6 = CPASAnimParm::NoParameter(),
                                   const CPASAnimParm& parm7 = CPASAnimParm::NoParameter(),
                                   const CPASAnimParm& parm8 = CPASAnimParm::NoParameter())
  : mStateId(stateId) {
    mParms.push_back(parm1);
    mParms.push_back(parm2);
    mParms.push_back(parm3);
    mParms.push_back(parm4);
    mParms.push_back(parm5);
    mParms.push_back(parm6);
    mParms.push_back(parm7);
    mParms.push_back(parm8);
  }

  inline CPASAnimParmData(int stateId, const Parms& parms) : mStateId(stateId), mParms(parms) {}

  inline int GetStateId() const { return mStateId; }
  inline const Parms& GetParms() const { return mParms; }
  inline const Parms& GetAnimParmData() const { return mParms; }

private:
  int mStateId;
  Parms mParms;
};
CHECK_SIZEOF(CPASAnimParmData, 0x48);

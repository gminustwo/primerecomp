#pragma once

#include "Kyoto/Animation/CEvalData.hpp"
#include "Kyoto/Animation/CEvalId.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"

// Data and what moves it along. The names of the fields are guesses.
class CEvalSystem {
public:
  CEvalSystem(CInputStream& in);
  ~CEvalSystem();

  rstl::single_ptr< CEvalDataContext > mContext;
  CEvalId mUpdate; // for sTimeSet, like the others
  CEvalId mSetTime;
  CEvalId mSetPhase;
};
CHECK_SIZEOF(CEvalSystem, 0x18);

class CEvalSystemInst {
public:
  CEvalSystemInst();
  ~CEvalSystemInst();
  void Init(const rstl::rc_ptr< CEvalSystem >& system);
  bool Update(double dt);
  bool SetTime(double time);
  bool SetPhase(double phase);

  inline CEvalDataContext* GetContext() { return &mContext; } // the name is a guess

private:
  CEvalDataContext mContext;
  CEvalId mUpdate;
  CEvalId mSetTime;
  CEvalId mSetPhase;
  rstl::rc_ptr< CEvalSystem > mSystem;
};
CHECK_SIZEOF(CEvalSystemInst, 0x40);

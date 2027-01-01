#pragma once

#include "rstl/pair.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAiMP1;
class CStateManager;

enum EStateMsg { kStateMsg_Activate, kStateMsg_Update, kStateMsg_Deactivate };

typedef void (CAiMP1::*CAiStateFuncMP1)(CStateManager& mgr, EStateMsg msg, float arg);
typedef bool (CAiMP1::*CAiTriggerFuncMP1)(CStateManager& mgr, float arg);

// The functions that a state machine's file names, in the order of their names.
class CAiFuncMapMP1 {
public:
  CAiFuncMapMP1();

  CAiStateFuncMP1 GetStateFunc(const char* name) const;
  CAiTriggerFuncMP1 GetTriggerFunc(const char* name) const;

private:
  enum { kStateCount = 56, kTriggerCount = 68 };
  static const char* const skStateNames[kStateCount];
  static const CAiStateFuncMP1 skStateFuncs[kStateCount];
  static const char* const skTriggerNames[kTriggerCount];
  static const CAiTriggerFuncMP1 skTriggerFuncs[kTriggerCount];

  rstl::vector< rstl::pair< const char*, CAiStateFuncMP1 > > mStates;
  rstl::vector< rstl::pair< const char*, CAiTriggerFuncMP1 > > mTriggers;
};
CHECK_SIZEOF(CAiFuncMapMP1, 0x20);

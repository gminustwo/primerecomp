#pragma once

#include "MetroidPrime/Enemies/CAiFuncMapMP1.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAiMP1;
class CAiStateMP1;
class CInputStream;
class CStateManager;

// A condition for leaving a state: a function's answer, or its opposite. Several can be chained;
// the last of them has the state to go to.
class CAiTriggerMP1 {
public:
  inline CAiTriggerMP1()
  : mFunc(nullptr), mArg(0.f), mAndTrigger(nullptr), mState(nullptr), mNot(false) {}

  inline CAiTriggerMP1* GetAnd() const { return mAndTrigger; }
  inline CAiStateMP1* GetState() const { return mState; }
  inline bool CallFunc(CStateManager& mgr, CAiMP1& ai) const {
    if (mFunc != nullptr) {
      const bool result = (ai.*mFunc)(mgr, mArg);
      return mNot ? !result : result;
    }
    return true;
  }
  inline void Setup(CAiTriggerFuncMP1 func, bool lnot, float arg, CAiTriggerMP1* andTrigger) {
    mFunc = func;
    mArg = arg;
    mAndTrigger = andTrigger;
    mNot = lnot;
  }
  inline void Setup(CAiTriggerFuncMP1 func, bool lnot, float arg, CAiStateMP1* state) {
    mFunc = func;
    mArg = arg;
    mState = state;
    mNot = lnot;
  }

private:
  CAiTriggerFuncMP1 mFunc;
  float mArg;
  CAiTriggerMP1* mAndTrigger;
  CAiStateMP1* mState;
  bool mNot;
};
CHECK_SIZEOF(CAiTriggerMP1, 0x30);

// What an enemy does, until one of the triggers says to do something else.
class CAiStateMP1 {
public:
  inline CAiStateMP1(CAiStateFuncMP1 func, const char* name)
  : mFunc(func), mTriggerCount(0), mTriggers(nullptr) {
    __builtin_strncpy(mName, name, sizeof(mName) - 1);
  }

  inline CAiTriggerMP1* GetTrig(int i) const { return mTriggers != nullptr ? &mTriggers[i] : nullptr; }
  inline const char* GetName() const { return mName; }
  inline void SetTriggers(CAiTriggerMP1* triggers) { mTriggers = triggers; }
  inline void SetNumTriggers(int count) { mTriggerCount = count; }
  inline int GetNumTriggers() const { return mTriggerCount; }
  inline void CallFunc(CStateManager& mgr, CAiMP1& ai, EStateMsg msg, float arg) const {
    if (mFunc != nullptr) {
      (ai.*mFunc)(mgr, msg, arg);
    }
  }

private:
  CAiStateFuncMP1 mFunc;
  char mName[32];
  int mTriggerCount;
  CAiTriggerMP1* mTriggers;
};
CHECK_SIZEOF(CAiStateMP1, 0x40);

// A resource (AFSM): the states of an enemy.
class CStateMachineMP1 {
public:
  CStateMachineMP1(CInputStream& in);

  int GetStateIndex(const rstl::string& name) const;
  inline const rstl::vector< CAiStateMP1 >& GetStateVector() const { return mStates; }

private:
  rstl::vector< CAiStateMP1 > mStates;
  rstl::vector< CAiTriggerMP1 > mTriggers;
};
CHECK_SIZEOF(CStateMachineMP1, 0x20);

// Where in it one enemy is.
class CStateMachineStateMP1 {
public:
  CStateMachineStateMP1();

  void Update(CStateManager& mgr, CAiMP1& ai, float dt);
  void SetState(CStateManager& mgr, CAiMP1& ai, int index);
  void SetState(CStateManager& mgr, CAiMP1& ai, const CStateMachineMP1* machine,
                const rstl::string& name);
  void Setup(const CStateMachineMP1* machine);
  const char* GetName() const;

  // The names are the GameCube game's.
  inline const CStateMachineMP1* GetMachine() const { return mMachine; }
  inline const CAiStateMP1* GetActorState() const { return mState; }
  inline float GetTime() const { return mTime; }
  inline float GetRandom() const { return mRandom; }
  inline float GetDelay() const { return mDelay; }
  inline void SetDelay(float delay) { mDelay = delay; }
  inline float GetFixedRandom() const { return mFixedRandom; }
  inline bool GetCodeTrigger() const { return mCodeTrigger; }
  inline void SetCodeTrigger() { mCodeTrigger = true; }

private:
  const CStateMachineMP1* mMachine;
  const CAiStateMP1* mState;
  float mTime;
  float mRandom;
  float mDelay;
  float mFixedRandom;
  bool mCodeTrigger : 1;
};
CHECK_SIZEOF(CStateMachineStateMP1, 0x28);

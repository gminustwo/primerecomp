#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/NAnimationController.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimationController;
class CFSMProperties;
class CStateManager;
struct SLdrFSMEditorPASMasterSlaveCycle;
enum EFSMStateMsg : int;

// The part of an animation controller that enters something, stays in it and leaves it. The names of the fields are
// guesses.
class CAnimCtrlState_Cycle {
public:
  enum ECycleState { kCS_Enter, kCS_Cycle, kCS_Exit, kCS_Over }; // the names come from what the state machines ask

  class CParameters {
  public:
    CParameters(CAnimationController& controller, int anim, rstl::vector< CAnimationController* >& slaves,
                const rstl::vector< int >& slaveAnims,
                const rstl::optional_object< CFSMParameterData >& slaveParameters,
                NAnimationController::EMirroringMode mirroring, bool waitForEnd, bool faceDirection);
    // The game inlines this one: without slaves.
    inline CParameters(CAnimationController& controller, int anim, NAnimationController::EMirroringMode mirroring,
                       bool waitForEnd, bool faceDirection)
    : mController(controller)
    , mAnim(anim)
    , mMirroring(mirroring)
    , mWaitForEnd(waitForEnd)
    , mFaceDirection(faceDirection) {}

    static CParameters CreateFromFSMProperties(CStateManager& mgr, CAnimationController& controller,
                                               rstl::vector< CAnimationController* >& slaves,
                                               const CFSMProperties& properties, ECycleState state);
    static CParameters CreateFromPASMasterSlaveCycle(CStateManager& mgr, CAnimationController& controller,
                                                     rstl::vector< CAnimationController* >& slaves,
                                                     const SLdrFSMEditorPASMasterSlaveCycle& properties,
                                                     ECycleState state);

    CAnimationController& mController;
    int mAnim; // -1 for none
    rstl::vector< CAnimationController* > mSlaves;
    rstl::vector< int > mSlaveAnims;
    rstl::optional_object< CFSMParameterData > mSlaveParameters;
    NAnimationController::EMirroringMode mMirroring;
    bool mWaitForEnd;
    bool mFaceDirection;
  };
  CHECK_SIZEOF(CParameters, 0x88);

  CAnimCtrlState_Cycle();

  void Reset();
  void Update(CStateManager& mgr, EFSMStateMsg msg, CAnimationController& controller,
              rstl::vector< CAnimationController* >& slaves, const CFSMProperties& properties, float dt);
  bool PlayEnterAnimation(CStateManager& mgr, CAnimationController& controller,
                          rstl::vector< CAnimationController* >& slaves, const CFSMProperties& properties);
  void PlayCycleAnimation(CStateManager& mgr, CAnimationController& controller,
                          rstl::vector< CAnimationController* >& slaves, const CFSMProperties& properties);
  void PlayExitAnimation(CStateManager& mgr, CAnimationController& controller,
                         rstl::vector< CAnimationController* >& slaves, const CFSMProperties& properties);
  void CacheAndPlaySlaveAnimations(CParameters& parameters, NAnimationController::ELoopAnimation loop,
                                   rstl::optional_object< CVector2f > gridParameters);

  // The game inlines these.
  inline ECycleState GetState() const { return mState; }
  inline void SetStartState(ECycleState state) { mStartState = state; }

private:
  ECycleState mState;
  ECycleState mStartState;
  bool mCyclePlaying;
  bool mExitRequested;
  bool mWaitForEnd; // of the cycle, before leaving it
};
CHECK_SIZEOF(CAnimCtrlState_Cycle, 0xc);

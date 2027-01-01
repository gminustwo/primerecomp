#include "MetroidPrime/CAnimCtrlState_Cycle.hpp"

#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorCycle.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveCycle.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASCycle.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveCycle.hpp"

using namespace NAnimationController;

CAnimCtrlState_Cycle::CAnimCtrlState_Cycle()
: mState(kCS_Enter), mStartState(kCS_Enter), mCyclePlaying(false), mExitRequested(false), mWaitForEnd(false) {}

void CAnimCtrlState_Cycle::Reset() { mStartState = kCS_Enter; }

void CAnimCtrlState_Cycle::Update(CStateManager& mgr, EFSMStateMsg msg, CAnimationController& controller,
                                  rstl::vector< CAnimationController* >& slaves, const CFSMProperties& properties,
                                  float dt) {
  switch (msg) {
  case kFSM_Activate:
    mState = mStartState;
    mCyclePlaying = false;
    mExitRequested = false;
    switch (mState) {
    case kCS_Enter:
      if (!PlayEnterAnimation(mgr, controller, slaves, properties)) {
        PlayCycleAnimation(mgr, controller, slaves, properties);
      }
      break;
    case kCS_Cycle:
      PlayCycleAnimation(mgr, controller, slaves, properties);
      break;
    case kCS_Exit:
      PlayExitAnimation(mgr, controller, slaves, properties);
      break;
    default:
      break;
    }
    break;
  case kFSM_Update: {
    switch (mState) {
    case kCS_Enter:
      if (controller.IsAnimOver()) {
        if (mExitRequested) {
          PlayExitAnimation(mgr, controller, slaves, properties);
        } else {
          PlayCycleAnimation(mgr, controller, slaves, properties);
        }
      }
      if (controller.IsLoopBroken()) {
        mExitRequested = true;
      }
      break;
    case kCS_Cycle:
      if (controller.IsLoopBroken() && (!mWaitForEnd || controller.IsAnimOver())) {
        PlayExitAnimation(mgr, controller, slaves, properties);
      } else {
        PlayCycleAnimation(mgr, controller, slaves, properties);
      }
      break;
    case kCS_Exit:
      if (controller.IsAnimOver()) {
        mState = kCS_Over;
      }
      break;
    default:
      break;
    }
    const CParameters parameters =
        CParameters::CreateFromFSMProperties(mgr, controller, slaves, properties, kCS_Enter);
    if (dt > 0.f && parameters.mFaceDirection) {
      controller.FaceDirection(mgr, controller.GetTargetFacing(), dt, dt);
    }
    break;
  }
  default:
    break;
  }
}

bool CAnimCtrlState_Cycle::PlayEnterAnimation(CStateManager& mgr, CAnimationController& controller,
                                              rstl::vector< CAnimationController* >& slaves,
                                              const CFSMProperties& properties) {
  CParameters parameters = CParameters::CreateFromFSMProperties(mgr, controller, slaves, properties, kCS_Enter);
  if (parameters.mAnim == -1) {
    return false;
  }
  const rstl::optional_object< CVector2f > grid = controller.SelectGridParameters(controller.GetGridParameters());
  controller.SetCurrentAnimation(CAnimationController::SAnimationParameters(
      CAnimPlaybackParms(parameters.mAnim, grid), kLA_No, parameters.mMirroring));
  CacheAndPlaySlaveAnimations(parameters, kLA_No, grid);
  mState = kCS_Enter;
  return true;
}

void CAnimCtrlState_Cycle::PlayCycleAnimation(CStateManager& mgr, CAnimationController& controller,
                                              rstl::vector< CAnimationController* >& slaves,
                                              const CFSMProperties& properties) {
  CParameters parameters = CParameters::CreateFromFSMProperties(mgr, controller, slaves, properties, kCS_Cycle);
  mWaitForEnd = parameters.mWaitForEnd;
  if (parameters.mAnim == -1) {
    return;
  }
  if (mCyclePlaying && parameters.mAnim == controller.GetCurrentAnim() &&
      (!parameters.mWaitForEnd || !controller.IsAnimOver())) {
    return; // it is still playing
  }
  const ELoopAnimation loop = parameters.mWaitForEnd ? kLA_No : kLA_Yes;
  const rstl::optional_object< CVector2f > grid = controller.SelectGridParameters(controller.GetGridParameters());
  controller.SetCurrentAnimation(CAnimationController::SAnimationParameters(
      CAnimPlaybackParms(parameters.mAnim, grid), loop, parameters.mMirroring));
  CacheAndPlaySlaveAnimations(parameters, loop, grid);
  mState = kCS_Cycle;
  mCyclePlaying = true;
}

void CAnimCtrlState_Cycle::PlayExitAnimation(CStateManager& mgr, CAnimationController& controller,
                                             rstl::vector< CAnimationController* >& slaves,
                                             const CFSMProperties& properties) {
  CParameters parameters = CParameters::CreateFromFSMProperties(mgr, controller, slaves, properties, kCS_Exit);
  if (parameters.mAnim != -1) {
    const rstl::optional_object< CVector2f > grid = controller.SelectGridParameters(controller.GetGridParameters());
    controller.SetCurrentAnimation(CAnimationController::SAnimationParameters(
        CAnimPlaybackParms(parameters.mAnim, grid), kLA_No, parameters.mMirroring));
    CacheAndPlaySlaveAnimations(parameters, kLA_No, grid);
    mState = kCS_Exit;
  } else {
    mState = kCS_Over;
  }
}

// The one of the state, from a structure that has all three.
template < typename T >
static inline const T& SelectAnimation(CAnimCtrlState_Cycle::ECycleState state, const T& enter, const T& cycle,
                                       const T& exit) {
  switch (state) {
  case CAnimCtrlState_Cycle::kCS_Enter:
    return enter;
  case CAnimCtrlState_Cycle::kCS_Cycle:
    return cycle;
  default:
    return exit;
  }
}

CAnimCtrlState_Cycle::CParameters
CAnimCtrlState_Cycle::CParameters::CreateFromFSMProperties(CStateManager& mgr, CAnimationController& controller,
                                                           rstl::vector< CAnimationController* >& slaves,
                                                           const CFSMProperties& properties, ECycleState state) {
  if (properties.IsDataType(FSM_CRC("Cycle"))) {
    if (const SLdrFSMEditorCycle* data = SLdrFSMEditorCycle::GetProperties(properties)) {
      return CParameters(controller, SelectAnimation(state, data->mEnter, data->mCycle, data->mExit),
                         EMirroringMode(data->mMirroring), data->mBreakWhenOver, data->mFaceDirection);
    }
  } else if (properties.IsDataType(FSM_CRC("PASCycle"))) {
    if (const SLdrFSMEditorPASCycle* data = SLdrFSMEditorPASCycle::GetProperties(properties)) {
      const int anim =
          controller.ResolveAnimationId(mgr, SelectAnimation(state, data->mEnter, data->mCycle, data->mExit)).second;
      return CParameters(controller, anim, EMirroringMode(data->mMirroring), data->mBreakWhenOver,
                         data->mFaceDirection);
    }
  } else if (properties.IsDataType(FSM_CRC("MasterSlaveCycle"))) {
    if (const SLdrFSMEditorMasterSlaveCycle* data = SLdrFSMEditorMasterSlaveCycle::GetProperties(properties)) {
      const int anim = SelectAnimation(state, data->mEnter, data->mCycle, data->mExit);
      const rstl::vector< int > slaveAnims(
          slaves.size(), SelectAnimation(state, data->mSlaveEnter, data->mSlaveCycle, data->mSlaveExit));
      return CParameters(controller, anim, slaves, slaveAnims, rstl::optional_object< CFSMParameterData >(),
                         EMirroringMode(data->mMirroring), data->mBreakWhenOver, data->mFaceDirection);
    }
  } else if (properties.IsDataType(FSM_CRC("PASMasterSlaveCycle"))) {
    if (const SLdrFSMEditorPASMasterSlaveCycle* data =
            SLdrFSMEditorPASMasterSlaveCycle::GetProperties(properties)) {
      return CreateFromPASMasterSlaveCycle(mgr, controller, slaves, *data, state);
    }
  }
  return CParameters(controller, -1, kMM_None, false, false);
}

void CAnimCtrlState_Cycle::CacheAndPlaySlaveAnimations(CParameters& parameters, ELoopAnimation loop,
                                                       rstl::optional_object< CVector2f > gridParameters) {
  if (parameters.mSlaveParameters.valid()) {
    parameters.mController.CacheSlaveAnimation(CAnimationInfo(*parameters.mSlaveParameters, parameters.mMirroring),
                                               loop);
  } else if (!parameters.mSlaveAnims.empty()) {
    parameters.mController.CacheSlaveAnimation(CAnimationInfo(parameters.mSlaveAnims[0], parameters.mMirroring),
                                               loop);
  }
  rstl::vector< int >::iterator anim = parameters.mSlaveAnims.begin();
  for (rstl::vector< CAnimationController* >::iterator it = parameters.mSlaves.begin();
       it != parameters.mSlaves.end() && anim != parameters.mSlaveAnims.end(); ++it, ++anim) {
    if (*it != nullptr && *anim != -1) {
      (*it)->RequestSlaveAnimation(CAnimationController::SAnimationParameters(
          CAnimPlaybackParms(*anim, gridParameters), loop, parameters.mMirroring));
    }
  }
}

CAnimCtrlState_Cycle::CParameters CAnimCtrlState_Cycle::CParameters::CreateFromPASMasterSlaveCycle(
    CStateManager& mgr, CAnimationController& controller, rstl::vector< CAnimationController* >& slaves,
    const SLdrFSMEditorPASMasterSlaveCycle& properties, ECycleState state) {
  const CFSMParameterData& parameters =
      SelectAnimation(state, properties.mEnter, properties.mCycle, properties.mExit);
  const CFSMParameterData& slaveParameters =
      SelectAnimation(state, properties.mSlaveEnter, properties.mSlaveCycle, properties.mSlaveExit);
  rstl::vector< int > slaveAnims;
  slaveAnims.reserve(slaves.size());
  for (rstl::vector< CAnimationController* >::iterator it = slaves.begin(); it != slaves.end(); ++it) {
    if (*it != nullptr) {
      slaveAnims.push_back((*it)->ResolveAnimationId(mgr, slaveParameters).second);
    }
  }
  const int anim = controller.ResolveAnimationId(mgr, parameters).second;
  return CParameters(controller, anim, slaves, slaveAnims,
                     rstl::optional_object< CFSMParameterData >(slaveParameters),
                     EMirroringMode(properties.mMirroring), properties.mBreakWhenOver, properties.mFaceDirection);
}

CAnimCtrlState_Cycle::CParameters::CParameters(CAnimationController& controller, int anim,
                                               rstl::vector< CAnimationController* >& slaves,
                                               const rstl::vector< int >& slaveAnims,
                                               const rstl::optional_object< CFSMParameterData >& slaveParameters,
                                               EMirroringMode mirroring, bool waitForEnd, bool faceDirection)
: mController(controller)
, mAnim(anim)
, mSlaves(slaves)
, mSlaveAnims(slaveAnims)
, mSlaveParameters(slaveParameters)
, mMirroring(mirroring)
, mWaitForEnd(waitForEnd)
, mFaceDirection(faceDirection) {}

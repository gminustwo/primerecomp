#include "MetroidPrime/CRumbleManager.hpp"

#include "Kyoto/Input/CVibration.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CInputGenerator.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/new.hpp"

// What kind of controller it is comes as buttons that are always held; the names are guesses.
static const int skKindWithFirstMultiplier = 145;
static const int skKindWithSecondMultiplier = 146;

CRumbleManager::CRumbleManager(int controller)
: mController(CInputGenerator::GetControllerPtr())
, mControllerIndex(controller)
, xc_(0)
, x10_(0)
, mIsRumbling(false)
, mWasRumbling(false) {}

CRumbleManager::~CRumbleManager() { HardStop(); }

void CRumbleManager::HardStop() {
  mIsRumbling = false;
  mWasRumbling = false;
  if (mControllerIndex != -1) {
    mController->StopVibration(mControllerIndex);
  }
}

inline void CRumbleManager::NoteStrength(const NController::SLRAState& left, const NController::SLRAState& right) {
  if (right.mLowAmplitude > 0.f || left.mLowAmplitude > 0.f || left.mHighAmplitude > 0.f || right.mHighAmplitude > 0.f) {
    mIsRumbling = true;
  }
}

void CRumbleManager::VibrateGlobal(CStateManager& mgr, CVibration& vibration, IController::EVibrationType type,
                                   const NController::SLRAState& left, const NController::SLRAState& right) {
  mController->Vibrate(mControllerIndex, vibration, type, mPauseSignal);
  UpdateGlobalVibration(mgr, vibration, left, right);
}

void CRumbleManager::UpdateGlobalVibration(CStateManager&, CVibration& vibration, const NController::SLRAState& left,
                                           const NController::SLRAState& right) {
  const float multiplier = GetControllerTypeAmplitudeMultiplier();
  NController::SLRAState newLeft = left;
  newLeft.mLowAmplitude *= multiplier;
  newLeft.mHighAmplitude *= multiplier;
  NController::SLRAState newRight = right;
  newRight.mLowAmplitude *= multiplier;
  newRight.mHighAmplitude *= multiplier;
  NoteStrength(newLeft, newRight);
  vibration.SetModulation(newLeft, newRight);
}

void CRumbleManager::Vibrate(CStateManager& mgr, CVibration& vibration, IController::EVibrationType type,
                             const CMayaSpline& highAttenuation, const CMayaSpline& lowAttenuation,
                             const NController::SLRAState& left, const NController::SLRAState& right,
                             const CVector3f& position, ERumbleLocationTarget target) {
  mController->Vibrate(mControllerIndex, vibration, type, mPauseSignal);
  UpdateVibration(mgr, vibration, highAttenuation, lowAttenuation, left, right, position, target);
}

void CRumbleManager::UpdateVibration(CStateManager& mgr, CVibration& vibration, const CMayaSpline& highAttenuation,
                                     const CMayaSpline& lowAttenuation, const NController::SLRAState& left,
                                     const NController::SLRAState& right, const CVector3f& position,
                                     ERumbleLocationTarget target) {
  NController::SLRAState newLeft = {};
  NController::SLRAState newRight = {};
  float leftLow;
  float leftHigh;
  float rightLow;
  float rightHigh;
  if (CalculateAttenuations(mgr, highAttenuation, lowAttenuation, position, target, leftLow, leftHigh, rightLow,
                            rightHigh)) {
    newLeft = left;
    newLeft.mLowAmplitude *= leftLow;
    newLeft.mHighAmplitude *= leftHigh;
    newRight = right;
    newRight.mLowAmplitude *= rightLow;
    newRight.mHighAmplitude *= rightHigh;
    NoteStrength(newLeft, newRight);
  }
  vibration.SetModulation(newLeft, newRight);
}

float CRumbleManager::GetControllerTypeAmplitudeMultiplier() const {
  const SSensoryDefinition* const definition = GetSensoryDefinition();
  if (definition != nullptr) {
    if (mController->GetGamepadData(mControllerIndex).IsHeld(skKindWithFirstMultiplier)) {
      return GetSensoryDefinition()->xe0_;
    }
    if (mController->GetGamepadData(mControllerIndex).IsHeld(skKindWithSecondMultiplier)) {
      return GetSensoryDefinition()->xe4_;
    }
  }
  return 1.f;
}

// False when there is nobody.
static inline bool GetTargetTransform(const CStateManager& mgr, CRumbleManager::ERumbleLocationTarget target,
                                      const CTransform4f*& transform) {
  if (target == CRumbleManager::kRLT_Camera) {
    transform = &mgr.GetDisplayManager()->GetCurrentNonCinematicCameraTransform(mgr);
    return true;
  }
  if (target == CRumbleManager::kRLT_Player) {
    if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
      transform = &player->Placement().mTransform;
      return true;
    }
  }
  return false;
}

static inline float EvaluateAtDistance(const CStateManager& mgr, const CMayaSpline& spline, const CVector3f& position,
                                       CRumbleManager::ERumbleLocationTarget target) {
  const CTransform4f* transform;
  if (!GetTargetTransform(mgr, target, transform)) {
    return 0.f;
  }
  return spline.EvaluateAt((transform->GetTranslation() - position).Magnitude(), nullptr);
}

bool CRumbleManager::CalculateAttenuations(const CStateManager& mgr, const CMayaSpline& highAttenuation,
                                           const CMayaSpline& lowAttenuation, const CVector3f& position,
                                           ERumbleLocationTarget target, float& leftLow, float& leftHigh,
                                           float& rightLow, float& rightHigh) {
  const float high = EvaluateAtDistance(mgr, highAttenuation, position, target);
  const float low = EvaluateAtDistance(mgr, lowAttenuation, position, target);
  if (!(high > 0.f || low > 0.f)) {
    return false;
  }
  if (GetSensoryDefinition() == nullptr) {
    return false;
  }
  const CTransform4f* transform;
  if (!GetTargetTransform(mgr, target, transform)) {
    return false;
  }

  // The angle around the vertical axis, to one side above zero
  const CVector3f offset = position - transform->GetTranslation();
  const CVector3f forward = transform->GetColumn(1);
  const CVector3f flat = offset - forward * CVector3f::Dot(offset, forward);
  const float difference = CVector3f::GetAngleDiff(transform->GetColumn(2), flat);
  const float angle = CVector3f::Dot(offset, -transform->GetColumn(0)) >= 0.f ? difference : -difference;

  const float lowEverywhere = EvaluateAtDistance(mgr, GetSensoryDefinition()->xa8_, position, target);
  leftLow = low * CMath::FastMax(lowEverywhere, GetSensoryDefinition()->x38_.EvaluateAt(-angle, nullptr));
  rightLow = low * CMath::FastMax(lowEverywhere, GetSensoryDefinition()->x38_.EvaluateAt(angle, nullptr));
  const float highEverywhere = EvaluateAtDistance(mgr, GetSensoryDefinition()->x70_, position, target);
  leftHigh = high * CMath::FastMax(highEverywhere, GetSensoryDefinition()->x0_.EvaluateAt(-angle, nullptr));
  rightHigh = high * CMath::FastMax(highEverywhere, GetSensoryDefinition()->x0_.EvaluateAt(angle, nullptr));

  const float multiplier = GetControllerTypeAmplitudeMultiplier();
  leftLow *= multiplier;
  leftHigh *= multiplier;
  rightLow *= multiplier;
  rightHigh *= multiplier;
  return true;
}

void CRumbleManager::GlobalRumbleSingleFrame(CStateManager&, const NController::SLRAState& left,
                                             const NController::SLRAState& right, float strength) {
  const float scale = GetControllerTypeAmplitudeMultiplier() * strength;
  if (scale > 0.f) {
    NController::SLRAState newLeft = left;
    newLeft.mLowAmplitude *= scale;
    newLeft.mHighAmplitude *= scale;
    NController::SLRAState newRight = right;
    newRight.mLowAmplitude *= scale;
    newRight.mHighAmplitude *= scale;
    NoteStrength(newLeft, newRight);
    mController->AppendLRAStates(mControllerIndex, newLeft, newRight);
  }
}

void CRumbleManager::RumbleSingleFrame(CStateManager& mgr, float highFrequency, float highAmplitude, float lowFrequency,
                                       float lowAmplitude, const CMayaSpline& highAttenuation,
                                       const CMayaSpline& lowAttenuation, const NController::SLRAState& left,
                                       const NController::SLRAState& right, const CVector3f& position,
                                       ERumbleLocationTarget target) {
  float leftLow;
  float leftHigh;
  float rightLow;
  float rightHigh;
  if (CalculateAttenuations(mgr, highAttenuation, lowAttenuation, position, target, leftLow, leftHigh, rightLow,
                            rightHigh)) {
    const NController::SLRAState newLeft = {leftLow * lowAmplitude * left.mLowAmplitude, left.mLowFrequency * lowFrequency,
                                            leftHigh * highAmplitude * left.mHighAmplitude,
                                            left.mHighFrequency * highFrequency};
    const NController::SLRAState newRight = {
        rightLow * lowAmplitude * right.mLowAmplitude, right.mLowFrequency * lowFrequency,
        rightHigh * highAmplitude * right.mHighAmplitude, right.mHighFrequency * highFrequency};
    NoteStrength(newLeft, newRight);
    mController->AppendLRAStates(mControllerIndex, newLeft, newRight);
  }
}

void CRumbleManager::SetMixModes(IController::EVibrationMixMode first, IController::EVibrationMixMode second) {
  mController->SetVibrationMixModes(mControllerIndex, first, second);
}

void CRumbleManager::UpdateRumbleState(CStateManager&, float) {
  mWasRumbling = mIsRumbling;
  mIsRumbling = false;
}

void CRumbleManager::EnterPause() { mPauseSignal.Send(true); }

void CRumbleManager::ExitPause() { mPauseSignal.Send(false); }

void CRumbleManager::AddSensoryDefinition(float priority, const rstl::rc_ptr< SSensoryDefinition >& definition) {
  mSensoryDefinitions.insert_sorted(priority, definition);
}

void CRumbleManager::RemoveSensoryDefinition(const rstl::rc_ptr< SSensoryDefinition >& definition) {
  mSensoryDefinitions.remove_value(definition);
}

static inline CMayaSpline WithTimesInRadians(const CMayaSpline& spline) {
  CMayaSpline::KnotVector knots(spline.GetKnots());
  for (CMayaSplineKnot& knot : knots) {
    knot.ScaleTime(0.017453292f);
  }
  return CMayaSpline(rstl::move(knots), spline.GetMinAmplitude(), spline.GetMaxAmplitude(), spline.GetClampMode(),
                     spline.GetPreInfinity(), spline.GetPostInfinity());
}

CRumbleManager::SSensoryDefinition::SSensoryDefinition(const CMayaSpline& a, const CMayaSpline& b, const CMayaSpline& c,
                                                       const CMayaSpline& d, float e, float f)
: x70_(c), xa8_(d), xe0_(e), xe4_(f) {
  x0_ = WithTimesInRadians(a);
  x38_ = WithTimesInRadians(b);
}

CRumbleManager::SAttenuatedEffectDefinition::SAttenuatedEffectDefinition(SAttenuatedEffectDefinition&& other) = default;

CRumbleManagerList::CRumbleManagerList(CStateManager& mgr) {
  mManagers.emplace_back(NEW CRumbleManager(0));
  mGameFlowSlot = mgr.Signals().mGameFlowEvent.Connect(
      TFunctorR< void, CStateManager&, const NGameFlow::EGameFlowEvents >(this, &CRumbleManagerList::GameFlowEventCallback));
}

CRumbleManagerList::~CRumbleManagerList() {}

void CRumbleManagerList::GameFlowEventCallback(CStateManager& mgr, NGameFlow::EGameFlowEvents event) {
  if (event == NGameFlow::kGFE_ExitPauseMenu) {
    for (rstl::single_ptr< CRumbleManager >& manager : mManagers) {
      manager->ExitPause();
    }
  } else if (event == NGameFlow::kGFE_EnterPauseMenu) {
    for (rstl::single_ptr< CRumbleManager >& manager : mManagers) {
      manager->EnterPause();
    }
  }
}

CRumbleManager* CRumbleManagerList::RumbleManager(NPlayerState::EPlayerIndex player) { return mManagers[player].get(); }

const CRumbleManager* CRumbleManagerList::GetRumbleManager(NPlayerState::EPlayerIndex player) const {
  return mManagers[player].get();
}

void CRumbleManagerList::VibrateGlobal(CStateManager& mgr, CVibration& vibration, NPlayerState::EPlayerIndex player,
                                       IController::EVibrationType type, const NController::SLRAState& left, const
                                       NController::SLRAState& right) {
  if (player != NPlayerState::kPI_Invalid) {
    mManagers[player]->VibrateGlobal(mgr, vibration, type, left, right);
    return;
  }
  for (rstl::single_ptr< CRumbleManager >& manager : mManagers) {
    manager->VibrateGlobal(mgr, vibration, type, left, right);
  }
}

void CRumbleManagerList::Vibrate(CStateManager& mgr, CVibration& vibration, NPlayerState::EPlayerIndex player,
                                 IController::EVibrationType type, const CMayaSpline& highAttenuation, const
                                 CMayaSpline& lowAttenuation, const NController::SLRAState& left, const
                                 NController::SLRAState& right, const CVector3f& position,
                                 CRumbleManager::ERumbleLocationTarget target) {
  if (player != NPlayerState::kPI_Invalid) {
    mManagers[player]->Vibrate(mgr, vibration, type, highAttenuation, lowAttenuation, left, right, position, target);
    return;
  }
  for (rstl::single_ptr< CRumbleManager >& manager : mManagers) {
    manager->Vibrate(mgr, vibration, type, highAttenuation, lowAttenuation, left, right, position, target);
  }
}

void CRumbleManagerList::UpdateGlobalVibration(CStateManager& mgr, CVibration& vibration, NPlayerState::EPlayerIndex
                                               player, const NController::SLRAState& left, const NController::SLRAState&
                                               right) {
  if (player != NPlayerState::kPI_Invalid) {
    mManagers[player]->UpdateGlobalVibration(mgr, vibration, left, right);
    return;
  }
  for (rstl::single_ptr< CRumbleManager >& manager : mManagers) {
    manager->UpdateGlobalVibration(mgr, vibration, left, right);
  }
}

void CRumbleManagerList::UpdateVibration(CStateManager& mgr, CVibration& vibration, NPlayerState::EPlayerIndex player,
                                         const CMayaSpline& highAttenuation, const CMayaSpline& lowAttenuation, const
                                         NController::SLRAState& left, const NController::SLRAState& right, const
                                         CVector3f& position, CRumbleManager::ERumbleLocationTarget target) {
  if (player != NPlayerState::kPI_Invalid) {
    mManagers[player]->UpdateVibration(mgr, vibration, highAttenuation, lowAttenuation, left, right, position, target);
    return;
  }
  for (rstl::single_ptr< CRumbleManager >& manager : mManagers) {
    manager->UpdateVibration(mgr, vibration, highAttenuation, lowAttenuation, left, right, position, target);
  }
}

void CRumbleManagerList::GlobalRumbleSingleFrame(CStateManager& mgr, NPlayerState::EPlayerIndex player, const
                                                 NController::SLRAState& left, const NController::SLRAState& right) {
  if (player != NPlayerState::kPI_Invalid) {
    mManagers[player]->GlobalRumbleSingleFrame(mgr, left, right, 1.f);
    return;
  }
  for (rstl::single_ptr< CRumbleManager >& manager : mManagers) {
    manager->GlobalRumbleSingleFrame(mgr, left, right, 1.f);
  }
}

void CRumbleManagerList::RumbleSingleFrame(CStateManager& mgr, NPlayerState::EPlayerIndex player, float highFrequency,
                                           float highAmplitude, float lowFrequency, float lowAmplitude, const
                                           CMayaSpline& highAttenuation, const CMayaSpline& lowAttenuation, const
                                           NController::SLRAState& left, const NController::SLRAState& right, const
                                           CVector3f& position, CRumbleManager::ERumbleLocationTarget target) {
  if (player != NPlayerState::kPI_Invalid) {
    mManagers[player]->RumbleSingleFrame(mgr, highFrequency, highAmplitude, lowFrequency, lowAmplitude, highAttenuation,
                                         lowAttenuation, left, right, position, target);
    return;
  }
  for (rstl::single_ptr< CRumbleManager >& manager : mManagers) {
    manager->RumbleSingleFrame(mgr, highFrequency, highAmplitude, lowFrequency, lowAmplitude, highAttenuation,
                               lowAttenuation, left, right, position, target);
  }
}

rstl::single_ptr< ISlot > CRumbleManagerList::ConnectRumbleEventCallback(
    TFunctorR< void, CStateManager&, const CRumbleManager::ERumbleEventType, const CDataEnumValue&, const float >
        callback) {
  return mRumbleEvent.Connect(callback);
}

void CRumbleManagerList::QueueRumbleEvent(CStateManager& mgr, CRumbleManager::ERumbleEventType type,
                                          const CDataEnumValue& effect, float strength) {
  mRumbleEvent.Send(mgr, type, effect, strength);
}

void CRumbleManagerList::Update(CStateManager& mgr, float dt) {
  for (rstl::single_ptr< CRumbleManager >& manager : mManagers) {
    manager->UpdateRumbleState(mgr, dt);
  }
}

void CRumbleManagerList::HardStop() {
  for (rstl::single_ptr< CRumbleManager >& manager : mManagers) {
    manager->HardStop();
  }
}

void CRumbleManagerList::AddSensoryDefinition(
    NPlayerState::EPlayerIndex player, float priority,
    const rstl::rc_ptr< CRumbleManager::SSensoryDefinition >& definition) {
  mManagers[player]->AddSensoryDefinition(priority, definition);
}

void CRumbleManagerList::RemoveSensoryDefinition(
    NPlayerState::EPlayerIndex player, const rstl::rc_ptr< CRumbleManager::SSensoryDefinition >& definition) {
  mManagers[player]->RemoveSensoryDefinition(definition);
}

void CRumbleManagerList::AddEffectsDefinition(
    float priority, const rstl::rc_ptr< CRumbleManager::SRumbleEffectsDefinition >& definition) {
  mEffectsDefinitions.insert_sorted(priority, definition);
}

void CRumbleManagerList::RemoveEffectsDefinition(
    const rstl::rc_ptr< CRumbleManager::SRumbleEffectsDefinition >& definition) {
  mEffectsDefinitions.remove_value(definition);
}

rstl::rc_ptr< CRumbleManager::SRumbleEffectsDefinition > CRumbleManagerList::GetRumbleEffectsDefinition() const {
  if (mEffectsDefinitions.size() == 0) {
    return rstl::rc_ptr< CRumbleManager::SRumbleEffectsDefinition >();
  }
  return mEffectsDefinitions.values().back();
}

bool CRumbleManagerList::IsRumbling(NPlayerState::EPlayerIndex player) const {
  if (player != NPlayerState::kPI_Invalid) {
    return mManagers[player]->IsRumbling();
  }
  for (const rstl::single_ptr< CRumbleManager >& manager : mManagers) {
    if (manager->IsRumbling()) {
      return true;
    }
  }
  return false;
}

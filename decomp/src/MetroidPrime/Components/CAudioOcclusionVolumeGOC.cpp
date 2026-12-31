#include "MetroidPrime/Components/CAudioOcclusionVolumeGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioOcclusionVolume.hpp"

static NScriptMsg::EScriptEvent skClosed = {0x9ca4a302};
static NScriptMsg::EScriptEvent skOpened = {0x166f07c8};

COMPONENT_CASTS_SOURCE(CAudioOcclusionVolumeGOC, 0xc3049839)

COMPONENT_TYPE_SOURCE(CAudioOcclusionVolumeGOC, 0xc3049839)

CAudioOcclusionVolumeGOC::CAudioOcclusionVolumeGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info)
, mThinkSlot(*this, &CAudioOcclusionVolumeGOC::Think)
, mComputeBoundsSlot(*this, &CAudioOcclusionVolumeGOC::ComputeBounds)
, mClosing(CTimePlaybackManager::kP_No, CTimePlaybackManager::kD_Forward, CTimePlaybackManager::kL_No, 0.f, 1.f)
, mExternallyDriven(false)
, mBox(CTransform4f::skIdentity, CVector3f::skZeroVector)
, mVolume(0) {}

CAudioOcclusionVolumeGOC::~CAudioOcclusionVolumeGOC() {}

void CAudioOcclusionVolumeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mExternallyDriven = false;
  RemoveOcclusionVolume();
  mComputeBoundsSlot.Disconnect();
}

void CAudioOcclusionVolumeGOC::OnAction_Open(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Open(mgr);
  }
}

void CAudioOcclusionVolumeGOC::OnAction_Close(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Close(mgr);
  }
}

void CAudioOcclusionVolumeGOC::Think(CStateManager& mgr, float dt) {
  const float duration = Properties< SLdrAudioOcclusionVolume >().x40_;
  const CTimePlaybackManager::EResult result =
      mClosing.Update(__builtin_fabsf(duration) < 1e-5f ? mClosing.GetMaxTime() - mClosing.GetMinTime()
                                                        : dt / duration);
  if (result == CTimePlaybackManager::kR_ReachedBeginning) {
    QueueScriptMsgs(skOpened, mgr);
  } else if (result == CTimePlaybackManager::kR_ReachedEnd) {
    QueueScriptMsgs(skClosed, mgr);
  }
  UpdateThinkStatus();
  UpdateOcclusionVolume();
}

void CAudioOcclusionVolumeGOC::ComputeBounds(const CEntityGOC& entity) {
  const CEntityGOC::SPlacement& placement = entity.Placement();
  const CVector3f extents = HalfExtentsOf(placement);
  mBox = COBBox::FromAABox(CAABox(-extents, extents), placement.mTransform);
}

void CAudioOcclusionVolumeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    InitOcclusionVolume(mgr);
  } else {
    RemoveOcclusionVolume();
  }
  UpdateThinkStatus();
}

void CAudioOcclusionVolumeGOC::RemoveOcclusionVolume() {
  if (mVolume != 0) {
    CAudioManager::RemoveOcclusionVolume(mVolume);
    mVolume = 0;
  }
}

inline void CAudioOcclusionVolumeGOC::SetInitialState(CStateManager& mgr) {
  if (Properties< SLdrAudioOcclusionVolume >().x44_) {
    ForceClose(mgr);
  } else {
    ForceOpen(mgr);
  }
}

void CAudioOcclusionVolumeGOC::InitOcclusionVolume(CStateManager& mgr) {
  SetInitialState(mgr);
  AddOcclusionVolume();
}

void CAudioOcclusionVolumeGOC::UpdateThinkStatus() {
  mThinkSlot.SetActive(IsReallyActive() && mClosing.IsPlaying() && !mExternallyDriven && mVolume != 0);
}

void CAudioOcclusionVolumeGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  ComputeBounds(*EntityGOC());
  if (IsReallyActive()) {
    InitOcclusionVolume(mgr);
  }
}

void CAudioOcclusionVolumeGOC::UpdateOcclusionVolume() {
  if (mVolume != 0) {
    CAudioManager::UpdateOcclusionVolume(mVolume, mBox, GetOcclusionFactor());
  }
}

void CAudioOcclusionVolumeGOC::Open(CStateManager& mgr) {
  if (mVolume == 0 || mClosing.GetTime() <= mClosing.GetMinTime()) {
    return;
  }
  if (Properties< SLdrAudioOcclusionVolume >().x40_ > 0.f) {
    mClosing.SetDirection(CTimePlaybackManager::kD_Backward);
    mClosing.SetPlaying(true);
    UpdateThinkStatus();
  } else {
    ForceOpen(mgr);
  }
}

void CAudioOcclusionVolumeGOC::Close(CStateManager& mgr) {
  if (mVolume == 0 || mClosing.GetTime() >= mClosing.GetMaxTime()) {
    return;
  }
  if (Properties< SLdrAudioOcclusionVolume >().x40_ > 0.f) {
    mClosing.SetDirection(CTimePlaybackManager::kD_Forward);
    mClosing.SetPlaying(true);
    UpdateThinkStatus();
  } else {
    ForceClose(mgr);
  }
}

void CAudioOcclusionVolumeGOC::SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator,
                                        const CDataEnumValue& tag, int index, const TTags& tags) {
  if (!IsReallyActive()) {
    return;
  }
  const CTimePlaybackManager::EResult result = mClosing.SetPhase(phase);
  if (result == CTimePlaybackManager::kR_ReachedBeginning) {
    QueueScriptMsgs(skOpened, mgr);
  } else if (result == CTimePlaybackManager::kR_ReachedEnd) {
    QueueScriptMsgs(skClosed, mgr);
  }
  UpdateOcclusionVolume();
}

void CAudioOcclusionVolumeGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven,
                                                   const CDataEnumValue& tag, int index, const TTags& tags) {
  if (IsReallyActive()) {
    mExternallyDriven = driven == kED_Yes;
    UpdateThinkStatus();
  }
}

void CAudioOcclusionVolumeGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  if (IsReallyActive()) {
    SetInitialState(mgr);
  }
}

void CAudioOcclusionVolumeGOC::ForceClose(CStateManager& mgr) {
  mClosing.SetDirection(CTimePlaybackManager::kD_Forward);
  if (!(mClosing.GetTime() >= mClosing.GetMaxTime())) {
    mClosing.SetTime(mClosing.GetMaxTime());
    QueueScriptMsgs(skClosed, mgr);
  }
  UpdateOcclusionVolume();
}

void CAudioOcclusionVolumeGOC::ForceOpen(CStateManager& mgr) {
  mClosing.SetDirection(CTimePlaybackManager::kD_Backward);
  if (!(mClosing.GetTime() <= mClosing.GetMinTime())) {
    mClosing.SetTime(mClosing.GetMinTime());
    QueueScriptMsgs(skOpened, mgr);
  }
  UpdateOcclusionVolume();
}

float CAudioOcclusionVolumeGOC::GetOcclusionFactor() const {
  return Properties< SLdrAudioOcclusionVolume >().mSpline.EvaluateAt(mClosing.GetTime(), nullptr);
}

void CAudioOcclusionVolumeGOC::AddOcclusionVolume() {
  if (mVolume == 0) {
    mVolume = CAudioManager::AddOcclusionVolume(mBox, GetOcclusionFactor());
  }
}

void CAudioOcclusionVolumeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xadce7c14:
    OnAction_Open(mgr, msg);
    break;
  case 0xcb9d4353:
    OnAction_Close(mgr, msg);
    break;
  }
}

void CAudioOcclusionVolumeGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
  EntityGOC()->TransformSignal().Connect(mComputeBoundsSlot);
}

COMPONENT_CONSTRUCT(CAudioOcclusionVolumeGOC)
COMPONENT_SIZE(CAudioOcclusionVolumeGOC)

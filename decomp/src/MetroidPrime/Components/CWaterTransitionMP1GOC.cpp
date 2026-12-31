#include "MetroidPrime/Components/CWaterTransitionMP1GOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CWaterMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterTransitionMP1.hpp"

// The name is a guess.
static const NScriptMsg::EScriptLink skSL_Water = {0x797d7c1c};

COMPONENT_CASTS_SOURCE(CWaterTransitionMP1GOC, 0xdf22bd66)

COMPONENT_TYPE_SOURCE(CWaterTransitionMP1GOC, 0xdf22bd66)

COMPONENT_INTERFACE_SOURCE(CWaterTransitionMP1GOC, 0xdf22bd66)

void CWaterTransitionMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x4235ab23:
    OnAction_ResetAndStart(mgr, msg);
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
  case 0x9c96fe71:
    OnAction_Start(mgr, msg);
    break;
  case 0xc795e327:
    OnAction_Stop(mgr, msg);
    break;
  }
}

void CWaterTransitionMP1GOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CWaterTransitionMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

COMPONENT_CONSTRUCT(CWaterTransitionMP1GOC)
COMPONENT_SIZE(CWaterTransitionMP1GOC)

CWaterTransitionMP1GOC::CWaterTransitionMP1GOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mThinkSlot(this, &CWaterTransitionMP1GOC::Think), mFrom() {
  const SLdrWaterTransitionMP1& properties = Properties< SLdrWaterTransitionMP1 >();
  if (properties.mWaterTransitonSelectionsMP1.x0_) {
    mTo.mColor = properties.x48_;
  }
  if (properties.mWaterTransitonSelectionsMP1.x1_) {
    mTo.mFogColor = properties.x58_;
  }
}

CWaterTransitionMP1GOC::~CWaterTransitionMP1GOC() {}

void CWaterTransitionMP1GOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  CheckOnLoad(mgr);
}

void CWaterTransitionMP1GOC::OnActivationStateChange(CStateManager&, const CScriptMsg&) { UpdateThinkState(); }

void CWaterTransitionMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg&) { Start(mgr); }

void CWaterTransitionMP1GOC::OnAction_Stop(CStateManager&, const CScriptMsg&) { Stop(); }

void CWaterTransitionMP1GOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg&) {
  Reset();
  Start(mgr);
}

void CWaterTransitionMP1GOC::CheckOnLoad(const CStateManager& mgr) {
  const SLdrWaterTransitionMP1& properties = Properties< SLdrWaterTransitionMP1 >();
  mPlayback = CTimePlaybackManager(CTimePlaybackManager::kP_No, CTimePlaybackManager::kD_Forward,
                                   CTimePlaybackManager::ELoop(properties.mWaterTransitionOptionsMP1.x1_),
                                   properties.mSpline.GetMinTime(), properties.mSpline.GetMaxTime());
  if (properties.mWaterTransitionOptionsMP1.x0_) {
    Start(mgr);
  }
}

// From the colors the water has now.
void CWaterTransitionMP1GOC::Start(const CStateManager& mgr) {
  mPlayback.SetPlaying(true);
  if (const CWaterMP1GOC* const water = GetTarget(mgr)) {
    mFrom = water->GetWaterSurfaceTransitionState(mgr);
  }
  UpdateThinkState();
}

void CWaterTransitionMP1GOC::Stop() {
  mPlayback.SetPlaying(false);
  mThinkSlot.SetActive(false);
}

void CWaterTransitionMP1GOC::Reset() {
  mPlayback.ResetTime();
  mPlayback.SetPlaying(false);
}

void CWaterTransitionMP1GOC::UpdateThinkState() { mThinkSlot.SetActive(IsReallyActive() && mPlayback.IsPlaying()); }

const CWaterMP1GOC* CWaterTransitionMP1GOC::GetTarget(const CStateManager& mgr) const {
  return CWaterMP1GOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(
      FindOneLinkedComponent(mgr.GetObjectManager(), skSL_Water, EComponentInterfaceType(0x9461a096))));
}

CWaterMP1GOC* CWaterTransitionMP1GOC::Target(CStateManager& mgr) {
  return CWaterMP1GOC::CastToPtr(mgr.ObjectManager().ComponentById(
      FindOneLinkedComponent(mgr.GetObjectManager(), skSL_Water, EComponentInterfaceType(0x9461a096))));
}

// One color on its way to another; with only one of them, that one.
static rstl::optional_object< CColor4f > Blend(const rstl::optional_object< CColor4f >& from,
                                               const rstl::optional_object< CColor4f >& to, float t) {
  if (from.valid() && to.valid()) {
    return CColor4f::Lerp(*from, *to, t);
  }
  return from.valid() ? from : to;
}

void CWaterTransitionMP1GOC::Think(CStateManager& mgr, float dt) {
  if (mPlayback.IsPlaying()) {
    if (CWaterMP1GOC* const water = Target(mgr)) {
      const SLdrWaterTransitionMP1& properties = Properties< SLdrWaterTransitionMP1 >();
      mPlayback.Update(dt);
      const float t = CMath::Clamp(0.f, properties.mSpline.EvaluateAt(mPlayback.GetTime(), nullptr), 1.f);
      SWaterTransitionState state;
      state.mColor = Blend(mFrom.mColor, mTo.mColor, t);
      state.mFogColor = Blend(mFrom.mFogColor, mTo.mFogColor, t);
      water->SetWaterSurfaceTransitionState(mgr, state);
    }
  }
  UpdateThinkState();
}

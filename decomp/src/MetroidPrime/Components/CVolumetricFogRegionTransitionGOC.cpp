#include "MetroidPrime/Components/CVolumetricFogRegionTransitionGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CVolumetricFogRegionGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVolumetricFogRegionTransition.hpp"

static const NScriptMsg::EScriptLink skSL_Region = {0xeb14b1d4}; // the name is a guess

static inline float Interpolate(const float& from, const float& to, float t) { return from + t * (to - from); }
static inline CColor4f Interpolate(const CColor4f& from, const CColor4f& to, float t) { return CColor4f::Lerp(from, to, t); }

// Between the two, or the one there is.
template < typename T >
static inline rstl::optional_object< T > Interpolate(const rstl::optional_object< T >& from,
                                                      const rstl::optional_object< T >& to, float t) {
  rstl::optional_object< T > result;
  if (from.valid() && to.valid()) {
    return Interpolate(*from, *to, t);
  }
  if (from.valid()) {
    return from;
  }
  if (to.valid()) {
    return to;
  }
  return rstl::optional_object< T >();
}

COMPONENT_CASTS_SOURCE(CVolumetricFogRegionTransitionGOC, 0xdf95ac1a)

COMPONENT_TYPE_SOURCE(CVolumetricFogRegionTransitionGOC, 0xdf95ac1a)

COMPONENT_INTERFACE_SOURCE(CVolumetricFogRegionTransitionGOC, 0xdf95ac1a)

void CVolumetricFogRegionTransitionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x4208824e:
    OnAction_Stop(mgr, msg);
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
  case 0x6c4d551c:
    OnAction_Start(mgr, msg);
    break;
  case 0xfb05eadb:
    OnAction_ResetAndStart(mgr, msg);
    break;
  }
}

void CVolumetricFogRegionTransitionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CVolumetricFogRegionTransitionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CVolumetricFogRegionTransitionGOC::CVolumetricFogRegionTransitionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mThinkSlot(*this, &CVolumetricFogRegionTransitionGOC::Think), mFrom() {
  const SLdrVolumetricFogRegionTransition& properties = Properties< SLdrVolumetricFogRegionTransition >();
  if (properties.mVolumetricFogRegionTransitionSelections.x0_) {
    mTo.mDensity = properties.x58_;
  }
  if (properties.mVolumetricFogRegionTransitionSelections.x1_) {
    mTo.x8_ = properties.x5c_;
  }
  if (properties.mVolumetricFogRegionTransitionSelections.x2_) {
    mTo.mColor = CColor4f::ScaleRGB(properties.x48_, properties.x60_);
  }
  if (properties.mVolumetricFogRegionTransitionSelections.x3_) {
    mTo.x24_ = properties.x64_;
  }
}

CVolumetricFogRegionTransitionGOC::~CVolumetricFogRegionTransitionGOC() {}

void CVolumetricFogRegionTransitionGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Start(mgr);
  }
}

void CVolumetricFogRegionTransitionGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Stop();
  }
}

void CVolumetricFogRegionTransitionGOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Reset();
    Start(mgr);
  }
}

void CVolumetricFogRegionTransitionGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  CheckOnLoad(mgr);
}

void CVolumetricFogRegionTransitionGOC::CheckOnLoad(const CStateManager& mgr) {
  const SLdrVolumetricFogRegionTransition& properties = Properties< SLdrVolumetricFogRegionTransition >();
  mTime = CTimePlaybackManager(CTimePlaybackManager::kP_No, CTimePlaybackManager::kD_Forward,
                               CTimePlaybackManager::ELoop(properties.mVolumetricFogRegionTransitionOptions.x1_),
                               properties.mSpline.GetMinTime(), properties.mSpline.GetMaxTime());
  if (properties.mVolumetricFogRegionTransitionOptions.x0_) {
    Start(mgr);
  }
}

void CVolumetricFogRegionTransitionGOC::Reset() {
  mTime.ResetTime();
  mTime.SetPlaying(false);
}

void CVolumetricFogRegionTransitionGOC::Start(const CStateManager& mgr) {
  mTime.SetPlaying(true);
  if (const CVolumetricFogRegionGOC* const region = GetTarget(mgr)) {
    mFrom = region->GetTransitionState();
  }
  UpdateThinkState();
}

const CVolumetricFogRegionGOC* CVolumetricFogRegionTransitionGOC::GetTarget(const CStateManager& mgr) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  return CVolumetricFogRegionGOC::CastToConstPtr(objects.GetComponentById(FindOneLinkedComponent(objects, skSL_Region, EComponentInterfaceType(0xaffe9cf9))));
}

void CVolumetricFogRegionTransitionGOC::UpdateThinkState() { mThinkSlot.SetActive(IsReallyActive() && mTime.IsPlaying()); }

void CVolumetricFogRegionTransitionGOC::Stop() {
  mTime.SetPlaying(false);
  mThinkSlot.SetActive(false);
}

CVolumetricFogRegionGOC* CVolumetricFogRegionTransitionGOC::Target(CStateManager& mgr) { return const_cast< CVolumetricFogRegionGOC* >(GetTarget(mgr)); }

void CVolumetricFogRegionTransitionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) { UpdateThinkState(); }

void CVolumetricFogRegionTransitionGOC::Think(CStateManager& mgr, float dt) {
  if (mTime.IsPlaying()) {
    if (CVolumetricFogRegionGOC* const region = Target(mgr)) {
      const SLdrVolumetricFogRegionTransition& properties = Properties< SLdrVolumetricFogRegionTransition >();
      mTime.Update(dt);
      const float t = CMath::Clamp(0.f, properties.mSpline.EvaluateAt(mTime.GetTime(), nullptr), 1.f);
      const SVolumetricFogRegionTransitionState state = {
          Interpolate(mFrom.mDensity, mTo.mDensity, t), Interpolate(mFrom.x8_, mTo.x8_, t),
          Interpolate(mFrom.mColor, mTo.mColor, t), Interpolate(mFrom.x24_, mTo.x24_, t)};
      region->SetTransitionState(state);
    }
  }
  UpdateThinkState();
}

COMPONENT_CONSTRUCT(CVolumetricFogRegionTransitionGOC)
COMPONENT_SIZE(CVolumetricFogRegionTransitionGOC)

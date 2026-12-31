#include "MetroidPrime/Components/CFogVolumeGOC.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/SceneNodeHelpers.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFogVolume.hpp"
#include "rstl/optional_object.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skReachedBeginning = {0xf8ad2a75};
static const NScriptMsg::EScriptEvent skReachedEnd = {0xbc6d8d4f};
static const CDisplayManager::EExclusiveEntity skFogEntity = CDisplayManager::EExclusiveEntity(3);

static inline NRenderGOC::ERenderTargetScene SceneOf(const SLdrFogVolume& properties) {
  return NRenderGOC::ERenderTargetScene(int(properties.mRenderTargetScene));
}

static inline float OneBy(float v) {
  return !(__builtin_fabsf(v) < 1e-5f) ? FastReciprocalF(v) : 1.f;
}

inline void CFogVolumeGOC::SendTimeEvents(CStateManager& mgr, CTimePlaybackManager::EResult result) {
  if (result == CTimePlaybackManager::kR_ReachedBeginning) {
    QueueScriptMsgs(skReachedBeginning, mgr);
  } else if (result == CTimePlaybackManager::kR_ReachedEnd) {
    QueueScriptMsgs(skReachedEnd, mgr);
  }
  if (mSceneNode.get() != nullptr) {
    UpdateColor(*mSceneNode);
  }
}

COMPONENT_CASTS_SOURCE(CFogVolumeGOC, 0x73aecd92)

COMPONENT_TYPE_SOURCE(CFogVolumeGOC, 0x73aecd92)

COMPONENT_INTERFACE_SOURCE(CFogVolumeGOC, 0x73aecd92)

void CFogVolumeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x4aeb52ca:
    OnAction_Reset(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x838333ac:
    OnAction_ResetAndStart(mgr, msg);
    break;
  case 0x88a46462:
    OnAction_Start(mgr, msg);
    break;
  case 0xa1cf902f:
    OnAction_PlayForward(mgr, msg);
    break;
  case 0xaba5f5be:
    OnAction_Stop(mgr, msg);
    break;
  case 0xd2e5cf42:
    OnAction_TogglePlaybackDirection(mgr, msg);
    break;
  case 0xf4ae6a33:
    OnAction_PlayBackward(mgr, msg);
    break;
  }
}

CFogVolumeGOC::CFogVolumeGOC(SGOComponentInfo& info)
: CGameObjectComponent((info.mActive &= static_cast< const SLdrFogVolume& >(*info.mProperties).x1cc_, info))
, mUpdateRenderStateSlot(*this, &CFogVolumeGOC::UpdateRenderState)
, mThinkSlot(*this, &CFogVolumeGOC::Think)
, mShowFog(true) {
  ResetTimeMgr(Properties< SLdrFogVolume >());
}

CFogVolumeGOC::~CFogVolumeGOC() {}

void CFogVolumeGOC::ResetTimeMgr(const SLdrFogVolume& properties) {
  mTime = CTimePlaybackManager();
  mTime.SetMaxTime(AsReal(properties.mFogDynamicAttributes.x0_));
  mTime.SetLooping(properties.mFogDynamicAttributes.x6_);
  mTime.SetPlaying(properties.mFogDynamicAttributes.x5_);
}

void CFogVolumeGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  const bool active = IsReallyActive();
  RebuildRenderNode(mgr, active);
  UpdateExclusiveActivation(mgr, active);
}

[[gnu::weak]] void CFogVolumeGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool active = IsReallyActive();
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(active);
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(active && Properties< SLdrFogVolume >().mFogDynamicAttributes.x4_);
}

void CFogVolumeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  CFogVolumeGOC::ConnectAreaFunctorsInternal(mgr); // not by the table
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetActive(active);
  }
  UpdateExclusiveActivation(mgr, active);
}

void CFogVolumeGOC::UpdateExclusiveActivation(CStateManager& mgr, bool active) {
  const SLdrFogVolume& properties = Properties< SLdrFogVolume >();
  if (!properties.mFogVolumeFlags.x2_) {
    return;
  }
  const TUniqueId id = GetEntityUniqueId();
  if (active && mShowFog) {
    mgr.DisplayManager()->ActivatedExclusiveEntity(mgr, skFogEntity, SceneOf(properties), id);
  } else {
    mgr.DisplayManager()->DeactivatedExclusiveEntity(skFogEntity, SceneOf(properties), id);
  }
}

void CFogVolumeGOC::SetShowFog(CStateManager& mgr, bool show) {
  mShowFog = show;
  UpdateExclusiveActivation(mgr, IsReallyActive());
}

void CFogVolumeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mSceneNode.reset();
  mUpdateRenderStateSlot.Disconnect();
  mThinkSlot.Disconnect();
  UpdateExclusiveActivation(mgr, false);
}

void CFogVolumeGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetPlaying(true);
  }
}

void CFogVolumeGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetPlaying(false);
  }
}

void CFogVolumeGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.ResetTime();
  }
}

void CFogVolumeGOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.ResetTime();
    mTime.SetPlaying(true);
  }
}

void CFogVolumeGOC::OnAction_PlayForward(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(CTimePlaybackManager::kD_Forward);
  }
}

void CFogVolumeGOC::OnAction_PlayBackward(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(CTimePlaybackManager::kD_Backward);
  }
}

void CFogVolumeGOC::OnAction_TogglePlaybackDirection(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(CTimePlaybackManager::EDirection(mTime.GetDirection() != CTimePlaybackManager::kD_Forward));
  }
}

void CFogVolumeGOC::UpdateRenderState(const CStateManager& mgr) {
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetActive(IsReallyActive() && mShowFog);
    mSceneNode->SetTransform(ScaledTransformOf(*EntityGOC()));
  }
}

void CFogVolumeGOC::Think(CStateManager& mgr, float dt) {
  SendTimeEvents(mgr, mTime.Update(dt));
}

void CFogVolumeGOC::SetPhase(CStateManager& mgr, float phase) {
  SendTimeEvents(mgr, mTime.SetPhase(phase));
}

void CFogVolumeGOC::UpdateColor(CFogVolumeSceneNodeProxy& node) {
  const SLdrFogVolume& properties = Properties< SLdrFogVolume >();
  node.SetFogColor(properties.mFogColorDynamic.mColorGradient.EvaluateAt(
      properties.mFogColorDynamic.mSpline.EvaluateAt(mTime.GetTime(), nullptr)));
}

void CFogVolumeGOC::RebuildRenderNode(CStateManager& mgr, bool active) {
  const SLdrFogVolume& properties = Properties< SLdrFogVolume >();
  if (properties.x10_ == CObjectId::Invalid()) {
    return;
  }
  const CEntityGOC& entity = *EntityGOC();
  const CTransform4f xf = ScaledTransformOf(entity);
  const CMayaSpline* density = &properties.mSpline;
  rstl::optional_object< CMayaSpline > defaultDensity;
  if (density->GetKnotCount() == 0) {
    CMayaSpline::KnotVector knots; // it gets denser over 50 units
    knots.reserve(2);
    knots.push_back(CMayaSplineKnot(0.f, 0.f, CMayaSplineKnot::kTT_Smooth, CMayaSplineKnot::kTT_Smooth));
    knots.push_back(CMayaSplineKnot(50.f, 1.f, CMayaSplineKnot::kTT_Smooth, CMayaSplineKnot::kTT_Smooth));
    defaultDensity = CMayaSpline(rstl::move(knots), -3.4028235e+38f, 3.4028235e+38f, CMayaSpline::EClampMode(0),
                                 CMayaSpline::EInfinityType(0), CMayaSpline::EInfinityType(0));
    density = &*defaultDensity;
  }
  const SLdrFogVolumeTexture& texture = properties.mFogVolumeTexture;
  const SLdrFogVolumeFresnel& fresnel = properties.mFogVolumeFresnel;
  CFogVolumeSceneNodeCreateData::TVolumeFlags flags;
  flags.Set(CFogVolumeSceneNodeCreateData::kVF_TileX, texture.mFogVolumeTileOptions.x0_);
  flags.Set(CFogVolumeSceneNodeCreateData::kVF_TileY, texture.mFogVolumeTileOptions.x1_);
  flags.Set(CFogVolumeSceneNodeCreateData::kVF_TileZ, texture.mFogVolumeTileOptions.x2_);
  flags.Set(CFogVolumeSceneNodeCreateData::kVF_Unknown3, properties.mFogVolumeFlags.x0_);
  flags.Set(CFogVolumeSceneNodeCreateData::kVF_Unknown4, properties.mFogVolumeFlags.x1_);
  flags.Set(CFogVolumeSceneNodeCreateData::kVF_Fresnel, fresnel.x8_);
  const CVector3f textureScale(OneBy(texture.x4_.GetX()), OneBy(texture.x4_.GetY()), OneBy(texture.x4_.GetZ()));
  const float fresnelStart = fresnel.x8_ ? CMath::FastCosR(fresnel.x0_ * 0.017453292f) : 0.f;
  const float fresnelEnd = fresnel.x8_ ? CMath::FastCosR(fresnel.x4_ * 0.017453292f) : 0.f;
  const CFogVolumeSceneNodeCreateData data(CRenderSceneNodeCreateData(""), gpResourceStore, properties.x10_,
                                           entity.GetAreaAssetId(), properties.x58_, properties.x1c4_, *density,
                                           texture.x1c_, textureScale, texture.x10_, fresnelStart, fresnelEnd, flags);
  mSceneNode.reset(
      CFogVolumeSceneNodeProxy::Build(NGOCUtils::get_render_scene(mgr, *this, SceneOf(properties)), data, xf, false));
  mSceneNode->SetActive(active);
}

void CFogVolumeGOC::Interpolate_Position(CFogVolumeGOC& out, const CFogVolumeGOC& from, const CFogVolumeGOC& to,
                                         float t) {
  if (out.mSceneNode.get() != nullptr && from.mSceneNode.get() != nullptr && to.mSceneNode.get() != nullptr) {
    out.EntityGOC()->SetTranslation(from.EntityGOC()->Placement().mTranslation * (1.f - t) +
                                    to.EntityGOC()->Placement().mTranslation * t);
  }
}

void CFogVolumeGOC::Interpolate(CFogVolumeGOC& out, const CFogVolumeGOC& from, const CFogVolumeGOC& to, float t) {
  if (out.mSceneNode.get() != nullptr && from.mSceneNode.get() != nullptr && to.mSceneNode.get() != nullptr) {
    out.mSceneNode->SetFogColor(CColor4f::Lerp(from.mSceneNode->GetFogColor(), to.mSceneNode->GetFogColor(), t));
    out.mSceneNode->DoDensitySplineBlend(SFogDensitySplineBlendParams(from.Properties< SLdrFogVolume >().mSpline,
                                                                      to.Properties< SLdrFogVolume >().mSpline, t));
    Interpolate_Position(out, from, to, t);
  }
}

COMPONENT_CONSTRUCT(CFogVolumeGOC)
COMPONENT_SIZE(CFogVolumeGOC)

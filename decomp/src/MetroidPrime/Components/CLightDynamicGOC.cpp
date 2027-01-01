#include "MetroidPrime/Components/CLightDynamicGOC.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightDynamic.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skReset = {0x360ef3eb};
static const NScriptMsg::EScriptEvent skReachedBeginning = {0xeb2a4a08};
static const NScriptMsg::EScriptEvent skReachedEnd = {0xc6ef90ff};
static const CDisplayManager::EExclusiveEntity skNotExclusive = CDisplayManager::EExclusiveEntity(-1);
static const CColor4f skBlack(0.f, 0.f, 0.f, 1.f);

static inline NRenderGOC::ERenderTargetScene SceneOf(const SLdrLightDynamic& properties) {
  return NRenderGOC::ERenderTargetScene(int(properties.mRenderTargetScene));
}

static inline CDisplayManager::EExclusiveEntity ExclusiveKindOf(const SLdrLightDynamic& properties) {
  return properties.mLightFlags.x3_   ? CDisplayManager::kEE_0
         : properties.mLightFlags.x4_ ? CDisplayManager::kEE_2
                                      : skNotExclusive;
}

COMPONENT_CASTS_SOURCE(CLightDynamicGOC, 0x9ee5541d)

COMPONENT_TYPE_SOURCE(CLightDynamicGOC, 0x9ee5541d)

COMPONENT_INTERFACE_SOURCE(CLightDynamicGOC, 0x9ee5541d)

void CLightDynamicGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1bedeb9:
    OnAction_Start(mgr, msg);
    break;
  case 0x2bebd3d6:
    OnAction_PlayForward(mgr, msg);
    break;
  case 0x2ebaa1ae:
    OnAction_Stop(mgr, msg);
    break;
  case 0x360ef3eb:
    OnAction_Reset(mgr, msg);
    break;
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
  case 0x65a5300e:
    OnAction_PlayBackward(mgr, msg);
    break;
  case 0x91651688:
    OnAction_TogglePlaybackDirection(mgr, msg);
    break;
  }
}

CLightDynamicGOC::CLightDynamicGOC(SGOComponentInfo& info)
: CGameObjectComponent((info.mActive = static_cast< const SLdrLightDynamic& >(*info.mProperties).x394_, info))
, mUpdateRenderStateSlot(*this, &CLightDynamicGOC::UpdateRenderState)
, mThinkSlot(*this, &CLightDynamicGOC::Think)
, mIntensity(1.f)
, mExternalIntensity(1.f)
, mUseExternalTime(false)
, mChanged(false)
, mShowLight(true) {
  ResetTimeMgr(Properties< SLdrLightDynamic >());
}

CLightDynamicGOC::~CLightDynamicGOC() {}

NScriptMsg::EScriptAction CLightDynamicGOC::GetResetAction() {
  return skReset;
}

void CLightDynamicGOC::ResetTimeMgr(const SLdrLightDynamic& properties) {
  mTime = CTimePlaybackManager(
      CTimePlaybackManager::EPlaying(properties.mLightDynamicAttributes.x5_), CTimePlaybackManager::kD_Forward,
      CTimePlaybackManager::ELoop(properties.mLightDynamicAttributes.x6_), 0.f, properties.mLightDynamicAttributes.x0_);
}

NGeneration::EResetResult CLightDynamicGOC::ResetForGeneration(CStateManager& mgr,
                                                               const NGeneration::SGenerateOptions& options) {
  mIntensity = 1.f;
  mExternalIntensity = 1.f;
  mUseExternalTime = false;
  mChanged = false;
  mShowLight = true;
  ResetTimeMgr(Properties< SLdrLightDynamic >());
  return NGeneration::EResetResult(0);
}

void CLightDynamicGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!NLightLoaders::is_runtime_light(Properties< SLdrLightDynamic >().x388_)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  const bool active = IsReallyActive();
  RebuildLightProxy(mgr, Properties< SLdrLightDynamic >());
  UpdateExclusiveActivation(mgr, active);
}

void CLightDynamicGOC::RebuildLightProxy(CStateManager& mgr, const SLdrLightDynamic& properties) {
  const CEntityGOC* const entity = EntityGOC();
  const bool active = IsReallyActive();
  const CEntityGOC::SPlacement& placement = entity->Placement();
  CLight light = NLightLoaders::build_light(*this, properties.x388_, placement.mScale, properties.mLightColors,
                                            properties.mLightIntensity.x0_, properties.mLightDistanceAttenuation,
                                            properties.mLightAngleAttenuation);
  light.Set74(properties.x38c_);
  TLightSceneNodeFlags flags;
  flags.Set(kLSNF_Fill, properties.mLightFlags.x4_);
  CLightSceneNodeCreateData data("", flags, gpResourceStore->GetStoreId(), entity->GetAreaAssetId());
  NLightLoaders::build_gobo_map_data(data.mGobo, properties.mLightGobo);
  NLightLoaders::build_point_shadow_map_data(data.mPointShadow, light, properties.mLightFlags,
                                             properties.mPointShadowMapData);
  NLightLoaders::build_spot_shadow_map_data(data.mSpotShadow, light, properties.mLightFlags,
                                            properties.mSpotShadowMapData);
  NLightLoaders::build_directional_shadow_map_data(data.mDirectionalShadow, light, properties.mLightFlags,
                                                   properties.mDirectionalShadowMapData);
  mLight.reset(
      CLightSceneNodeProxy::Build(NGOCUtils::get_render_scene(mgr, *this, SceneOf(Properties< SLdrLightDynamic >())),
                                  data, light, placement.mTransform, active));
  mLight->SetCastsShadows(properties.mLightFlags.x0_);
  mTime.ResetTime();
  mIntensity = mLight->GetLight().GetIntensity().mValue;
  UpdateLight(EntityGOC()->Placement().mScale, *mLight);
}

void CLightDynamicGOC::UpdateExclusiveActivation(CStateManager& mgr, bool active) {
  const SLdrLightDynamic& properties = Properties< SLdrLightDynamic >();
  const CDisplayManager::EExclusiveEntity kind = ExclusiveKindOf(properties);
  const TUniqueId id = GetEntityUniqueId();
  if (kind == skNotExclusive) {
    return;
  }
  if (active && mShowLight) {
    mgr.DisplayManager()->ActivatedExclusiveEntity(mgr, kind, SceneOf(properties), id);
  } else {
    mgr.DisplayManager()->DeactivatedExclusiveEntity(kind, SceneOf(properties), id);
  }
}

inline bool CLightDynamicGOC::ShouldThink() const {
  return mTime.IsPlaying() && !mUseExternalTime && IsReallyActive() &&
         Properties< SLdrLightDynamic >().mLightDynamicAttributes.x4_;
}

void CLightDynamicGOC::UpdateThinkStatus() {
  mThinkSlot.SetActive(ShouldThink());
}

void CLightDynamicGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool active = IsReallyActive();
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(active);
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkStatus();
}

void CLightDynamicGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mUpdateRenderStateSlot.SetActive(active);
  UpdateThinkStatus();
  mChanged = true;
  mLight->SetActive(active);
  UpdateExclusiveActivation(mgr, active);
}

void CLightDynamicGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mUpdateRenderStateSlot.Disconnect();
  mLight.reset();
  mThinkSlot.Disconnect();
  UpdateExclusiveActivation(mgr, false);
}

void CLightDynamicGOC::OnAction_PlayForward(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(CTimePlaybackManager::kD_Forward);
  }
}

void CLightDynamicGOC::OnAction_PlayBackward(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(CTimePlaybackManager::kD_Backward);
  }
}

void CLightDynamicGOC::OnAction_TogglePlaybackDirection(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetDirection(CTimePlaybackManager::EDirection(mTime.GetDirection() != CTimePlaybackManager::kD_Forward));
  }
}

void CLightDynamicGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetPlaying(true);
    UpdateThinkStatus();
  }
}

void CLightDynamicGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.SetPlaying(false);
    UpdateThinkStatus();
  }
}

void CLightDynamicGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime.ResetTime();
  }
}

void CLightDynamicGOC::UpdateRenderState(const CStateManager& mgr) {
  const CEntityGOC* const entity = EntityGOC();
  const bool active = IsReallyActive();
  if (mChanged) {
    mChanged = false;
    if (mLight.get() != nullptr) {
      UpdateLight(entity->Placement().mScale, *mLight);
    }
  }
  mLight->SetActive(active && mShowLight && mLight->GetLight().GetIntensity().mValue > 0.f);
  mLight->SetTransform(entity->Placement().mTransform);
}

void CLightDynamicGOC::Think(CStateManager& mgr, float dt) {
  if (!Properties< SLdrLightDynamic >().mLightDynamicAttributes.x4_ || !mTime.IsPlaying()) {
    return;
  }
  const CTimePlaybackManager::EResult result = mTime.Update(dt);
  if (result == CTimePlaybackManager::kR_ReachedBeginning) {
    UpdateThinkStatus();
    QueueScriptMsgs(skReachedBeginning, mgr);
  } else if (result == CTimePlaybackManager::kR_ReachedEnd) {
    UpdateThinkStatus();
    QueueScriptMsgs(skReachedEnd, mgr);
  }
  mChanged = true;
}

void CLightDynamicGOC::SetUseExternalTime(const CStateManager& mgr, bool use) {
  mUseExternalTime = use;
  UpdateThinkStatus();
}

void CLightDynamicGOC::SetPhase(CStateManager& mgr, float phase) {
  const CTimePlaybackManager::EResult result = mTime.SetPhase(phase);
  if (result == CTimePlaybackManager::kR_ReachedBeginning) {
    QueueScriptMsgs(skReachedBeginning, mgr);
  } else if (result == CTimePlaybackManager::kR_ReachedEnd) {
    QueueScriptMsgs(skReachedEnd, mgr);
  }
  mChanged = true;
}

void CLightDynamicGOC::SetExternalIntensity(float intensity) {
  mExternalIntensity = intensity;
  mChanged = true;
}

void CLightDynamicGOC::SetShowLight(CStateManager& mgr, bool show) {
  mShowLight = show;
  UpdateExclusiveActivation(mgr, IsReallyActive());
}

const CLight* CLightDynamicGOC::GetLight() const {
  return mLight.get() != nullptr ? &mLight->GetLight() : nullptr;
}

ELightType CLightDynamicGOC::GetLightType() const {
  return mLight.get() != nullptr ? mLight->GetLight().GetType() : kLT_Invalid;
}

bool CLightDynamicGOC::GetCastsShadows() const {
  return mLight.get() != nullptr && mLight->GetCastsShadows();
}

bool CLightDynamicGOC::GetLightProxyActive() const {
  return mLight.get() != nullptr && mLight->IsActive();
}

const CColor4f& CLightDynamicGOC::GetLightDiffuseColor() const {
  return mLight.get() != nullptr ? mLight->GetLight().GetScaledColor() : skBlack;
}

void CLightDynamicGOC::GetLightDirectionAndDiffuseColor(CVector3f& direction, CColor4f& color) const {
  if (mLight.get() != nullptr) {
    direction = mLight->GetLight().GetDirection();
    color = mLight->GetLight().GetScaledColor();
  }
}

void CLightDynamicGOC::Interpolate(CLightDynamicGOC& result, const CLightDynamicGOC& from, const CLightDynamicGOC& to,
                                   float t) {
  result.EntityGOC()->SetTransform(NGOCUtils::build_interpolated_transform_no_scale(from, to, t));
  const CLight& a = from.mLight->GetLight();
  const CLight& b = to.mLight->GetLight();
  SLightColors colors = SLightColors::Black();
  SLightColors::Lerp(colors, a.GetColors(), b.GetColors(), t);
  result.mLight->SetLightColors(colors);
  const float intensity = a.GetIntensity().mValue + (b.GetIntensity().mValue - a.GetIntensity().mValue) * t;
  result.mLight->SetLightIntensity(SLightIntensity(intensity));
  result.mIntensity = 1.f;
  result.mExternalIntensity = intensity;
}

void CLightDynamicGOC::UpdateLight(const CVector3f& scale, CLightSceneNodeProxy& light) {
  if (!Properties< SLdrLightDynamic >().mLightDynamicAttributes.x4_) {
    light.SetLightIntensity(NLightLoaders::build_light_intensity(mIntensity * mExternalIntensity));
    return;
  }
  switch (light.GetLight().GetType()) {
  case kLT_Ambient:
  case kLT_Directional:
    break;
  case kLT_Point:
    UpdateDistanceAttn(scale, light);
    break;
  case kLT_Spot:
    UpdateDistanceAttn(scale, light);
    UpdateAngleAttn(light);
    break;
  default:
    return;
  }
  UpdateIntensity(light);
  UpdateColor(light);
}

void CLightDynamicGOC::UpdateIntensity(CLightSceneNodeProxy& light) {
  const float intensity =
      Properties< SLdrLightDynamic >().mLightIntensityDynamic.mSpline.EvaluateAt(mTime.GetTime(), nullptr);
  light.SetLightIntensity(NLightLoaders::build_light_intensity(intensity * mExternalIntensity));
}

void CLightDynamicGOC::UpdateColor(CLightSceneNodeProxy& light) {
  const float at = Properties< SLdrLightDynamic >().mLightColorsDynamic.mSpline.EvaluateAt(mTime.GetTime(), nullptr);
  light.SetLightColors(SLightColors(Properties< SLdrLightDynamic >().mLightColorsDynamic.mColorGradient.EvaluateAt(
      CMath::FastMin(CMath::FastMax(0.f, at), 1.f))));
}

void CLightDynamicGOC::UpdateDistanceAttn(const CVector3f& scale, CLightSceneNodeProxy& light) {
  const float time = mTime.GetTime();
  const float start = Properties< SLdrLightDynamic >().mLightDistanceAttenuationDynamic.x0_.EvaluateAt(time, nullptr);
  const float end = Properties< SLdrLightDynamic >().mLightDistanceAttenuationDynamic.x38_.EvaluateAt(time, nullptr);
  light.SetDistanceAttn(NLightLoaders::build_light_distance_attenuation(
      scale,
      ELightDistanceAttn(
          int(Properties< SLdrLightDynamic >().mLightDistanceAttenuationDynamic.mLightDistanceAttenuationType)),
      start, end));
}

void CLightDynamicGOC::UpdateAngleAttn(CLightSceneNodeProxy& light) {
  const float time = mTime.GetTime();
  const float inner = Properties< SLdrLightDynamic >().mLightAngleAttenuationDynamic.x0_.EvaluateAt(time, nullptr);
  const float outer = Properties< SLdrLightDynamic >().mLightAngleAttenuationDynamic.x38_.EvaluateAt(time, nullptr);
  light.SetAngleAttn(NLightLoaders::build_light_angle_attenuation(inner, outer));
}

COMPONENT_CONSTRUCT(CLightDynamicGOC)
COMPONENT_SIZE(CLightDynamicGOC)

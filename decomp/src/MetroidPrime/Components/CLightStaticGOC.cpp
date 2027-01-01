#include "MetroidPrime/Components/CLightStaticGOC.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightStatic.hpp"

COMPONENT_CASTS_SOURCE(CLightStaticGOC, 0x2be8bc19)

CLightStaticGOC::CLightStaticGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CLightStaticGOC, 0x2be8bc19)

COMPONENT_INTERFACE_SOURCE(CLightStaticGOC, 0x2be8bc19)

void CLightStaticGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
}

void CLightStaticGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CLightStaticGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

CLightStaticGOC::~CLightStaticGOC() {}

void CLightStaticGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RebuildBuildLightProxy(mgr, Properties< SLdrLightStatic >());
}

void CLightStaticGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateActivationState(mgr);
}

void CLightStaticGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mLight.reset();
}

void CLightStaticGOC::UpdateActivationState(CStateManager& mgr) {
  if (mLight.get() != nullptr) {
    mLight->SetActive(IsReallyActive());
  }
}

void CLightStaticGOC::RebuildBuildLightProxy(CStateManager& mgr, const SLdrLightStatic& properties) {
  const CEntityGOC* const entity = EntityGOC();
  const bool active = IsReallyActive();
  const CLight light = NLightLoaders::build_light(
      *this, properties.x160_, entity->Placement().mScale, properties.mLightColors, properties.mLumaIntensity.x0_,
      properties.mLightDistanceAttenuation, properties.mLightAngleAttenuation);
  const bool runtime = NLightLoaders::is_runtime_light(properties.x160_);
  if (properties.x168_ && runtime) {
    TLightSceneNodeFlags flags;
    flags.Set(kLSNF_Baked, properties.x169_);
    flags.Set(kLSNF_Static, true);
    flags.Set(kLSNF_Fill, properties.mLightFlags.x4_);
    CLightSceneNodeCreateData data("", flags, gpResourceStore->GetStoreId(), entity->GetAreaAssetId());
    NLightLoaders::build_gobo_map_data(data.mGobo, properties.mLightGobo);
    NLightLoaders::build_point_shadow_map_data(data.mPointShadow, light, properties.mLightFlags,
                                               properties.mPointShadowMapData);
    NLightLoaders::build_spot_shadow_map_data(data.mSpotShadow, light, properties.mLightFlags,
                                              properties.mSpotShadowMapData);
    NLightLoaders::build_directional_shadow_map_data(data.mDirectionalShadow, light, properties.mLightFlags,
                                                     properties.mDirectionalShadowMapData);
    mLight.reset(CLightSceneNodeProxy::Build(
        NGOCUtils::get_render_scene(mgr, *this,
                                    NRenderGOC::ERenderTargetScene(Properties< SLdrLightStatic >().mRenderTargetScene)),
        data, light, entity->Placement().mTransform, active));
    mLight->SetCastsShadows(properties.mLightFlags.x0_);
  } else {
    mLight.reset();
  }
}

const CLight* CLightStaticGOC::GetLight() const {
  return mLight.get() != nullptr ? &mLight->GetLight() : nullptr;
}

ELightType CLightStaticGOC::GetLightType() const {
  return mLight.get() != nullptr ? mLight->GetLight().GetType() : ELightType(0xff);
}

bool CLightStaticGOC::GetCastsShadows() const {
  return mLight.get() != nullptr && mLight->GetCastsShadows();
}

bool CLightStaticGOC::GetLightProxyActive() const {
  return mLight.get() != nullptr && mLight->IsActive();
}

COMPONENT_CONSTRUCT(CLightStaticGOC)
COMPONENT_SIZE(CLightStaticGOC)

#include "MetroidPrime/NEffectUtils.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CEffectModule.hpp"
#include "Kyoto/Particles/CParticleElectric.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NGameWaterUtilities.hpp"

namespace NEffectUtils {

static NParticle::TUpdateFlags sUpdateFlags; // for every effect

static inline CParticleExternalData* NewExternalData() {
  return new (CMemoryPooled::AllocPooled(0x34, true, IAllocator::ECategory(15), nullptr)) CParticleExternalData();
}

static CParticleGen* Construct(const TLockedToken< CParticleDescription >& effect, CStateManager& mgr,
                               const CGameObjectComponent& owner,
                               const rstl::intrusive_ptr< CParticleExternalData >& data,
                               const CModelLightingData* lighting, NRenderGOC::ERenderTargetScene scene) {
  CParticleSystemParms parms(CParticleSystemParms::kSI_Default);
  CGameArea& area = *owner.EntityGOC()->GetArea();
  parms.mAreaAssetId = area.GetAssetId();
  parms.mOwnerId = owner.GetEntityUniqueId().GetRaw();
  if (mgr.GetScriptMsgsAllowed()) {
    parms.mSeed = area.Random().GetSeed();
    area.Random().Next();
  }
  if (lighting != nullptr) {
    parms.mLighting = *lighting;
  }
  parms.mExternalData = data;
  return CParticleGen::ConstructNewParticleSystem(NGOCUtils::get_render_scene(mgr, owner, scene), effect, parms);
}

CParticleGen* construct_effect(const CObjectId& effect, CStateManager& mgr, const CGameObjectComponent& owner,
                               const rstl::intrusive_ptr< CParticleExternalData >& data,
                               const CModelLightingData* lighting, NRenderGOC::ERenderTargetScene scene) {
  if (effect == CObjectId::Invalid()) {
    return nullptr;
  }
  const uint type = gpResourceFactory->GetTypeById(effect);
  const TLockedToken< CParticleDescription > token(gpResourceStore->GetObj(
      CObjectTag(type, effect, owner.EntityGOC()->GetAreaAssetId(), nullptr)));
  return Construct(token, mgr, owner, data, lighting, scene);
}

CElementGen* construct_effect(const CToken& effect, CStateManager& mgr, const CGameObjectComponent& owner,
                              const rstl::intrusive_ptr< CParticleExternalData >& data,
                              const CModelLightingData* lighting, NRenderGOC::ERenderTargetScene scene) {
  return static_cast< CElementGen* >(
      Construct(TLockedToken< CParticleDescription >(effect), mgr, owner, data, lighting, scene));
}

CParticleGen* construct_effect_generic(const CToken& effect, CStateManager& mgr, const CGameObjectComponent& owner,
                                       const rstl::intrusive_ptr< CParticleExternalData >& data,
                                       const CModelLightingData* lighting, NRenderGOC::ERenderTargetScene scene) {
  return Construct(TLockedToken< CParticleDescription >(effect), mgr, owner, data, lighting, scene);
}

CParticleSwoosh* construct_effect_swoosh(const CToken& effect, CStateManager& mgr, const CGameObjectComponent& owner,
                                         const rstl::intrusive_ptr< CParticleExternalData >& data,
                                         const CModelLightingData* lighting, NRenderGOC::ERenderTargetScene scene) {
  return static_cast< CParticleSwoosh* >(
      Construct(TLockedToken< CParticleDescription >(effect), mgr, owner, data, lighting, scene));
}

CParticleElectric* construct_effect_electric(const CToken& effect, CStateManager& mgr,
                                             const CGameObjectComponent& owner,
                                             const rstl::intrusive_ptr< CParticleExternalData >& data,
                                             const CModelLightingData* lighting,
                                             NRenderGOC::ERenderTargetScene scene) {
  return static_cast< CParticleElectric* >(
      Construct(TLockedToken< CParticleDescription >(effect), mgr, owner, data, lighting, scene));
}

void update_effect_transform(CParticleGen& effect, const CTransform4f& xf, const CVector3f& scale) {
  effect.SetExternalCoords(CCoords(CQuaternion::FromMatrix(xf), scale, xf.GetTranslation()));
}

NParticle::TUpdateFlags get_update_flags(const CStateManager& mgr) {
  NParticle::TUpdateFlags flags = sUpdateFlags;
  flags.Set(NParticle::EUpdateFlag(0), mgr.GetUpdateFlags().Has(CStateManager::kUF_Unknown0));
  return flags;
}

void setup_actor_info_proxy(CActorInfoProxy& proxy, const CStateManager& mgr, CGameObjectComponent* component) {
  proxy.Set(&mgr, component, &CEffectModule::GetSurfaceInfoCallback, &CEffectModule::GetMIDIBeatInfoCallback,
            &NGameWaterUtilities::get_water_info_eval_proxy, &CEffectModule::GetStateManagerIdCallback);
}

TActorInfoProxyPtr build_actor_info_proxy(const CStateManager& mgr, CGameObjectComponent& component) {
  TActorInfoProxyPtr proxy(new CActorInfoProxy);
  setup_actor_info_proxy(*proxy, mgr, &component);
  return proxy;
}

const CGameCamera* get_current_camera_for_particle_system_evaluators(const CStateManager& mgr) {
  return mgr.DisplayManager()->GetCameraManager()->GetCurrentCamera(mgr);
}

SExternalDataHelper::SExternalDataHelper() : mData(NewExternalData()) { mData->mActorInfoProxy = &mProxy; }

SExternalDataHelper::SExternalDataHelper(const CStateManager& mgr) : mData(NewExternalData()) {
  mData->mActorInfoProxy = &mProxy;
  SetupProxyWithoutGOC(mgr);
}

void SExternalDataHelper::SetupProxyWithoutGOC(const CStateManager& mgr) {
  setup_actor_info_proxy(mProxy, mgr, nullptr);
}

SExternalDataHelper::SExternalDataHelper(const CStateManager& mgr, CGameObjectComponent& owner)
: mData(NewExternalData()) {
  mData->mActorInfoProxy = &mProxy;
  SetupProxy(mgr, owner);
}

void SExternalDataHelper::SetupProxy(const CStateManager& mgr, CGameObjectComponent& owner) {
  setup_actor_info_proxy(mProxy, mgr, &owner);
}

} // namespace NEffectUtils

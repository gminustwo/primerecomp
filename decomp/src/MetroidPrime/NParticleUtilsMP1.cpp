#include "MetroidPrime/NParticleUtilsMP1.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CManagedEmitterEffectModule.hpp"
#include "Kyoto/Particles/CParticleElectric.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CParticleGroupSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CParticleSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileWeapon.hpp"
#include "MetroidPrime/Weapons/CProjectileWeaponMP1.hpp"

CHECK_SIZEOF(TObjOwnerDerivedFromIObj< CElectricDescription >, 0x10);
CHECK_SIZEOF(TObjOwnerDerivedFromIObj< CGenDescription >, 0x10);
CHECK_SIZEOF(TObjOwnerDerivedFromIObj< CParticleElectric2Description >, 0x10);
CHECK_SIZEOF(TObjOwnerDerivedFromIObj< CSwooshDescription >, 0x10);
CHECK_SIZEOF(TObjOwnerDerivedFromIObj< CWeaponDescription >, 0x10);

// The names of the file's own variables and functions are guesses.
static const uint skSubtractiveBlendFlag = 1 << 16;
static bool sUseSubtractiveBlend;

namespace NParticleUtilsMP1 {

class CParticleRenderNodeBuilder_EngineMP1 : public IParticleRenderNodeBuilder {
public:
  constexpr CParticleRenderNodeBuilder_EngineMP1() {}
  CParticleSceneNodeProxy* BuildNode(const CParticleSceneNodeCreateData& data, const rstl::ncrc_ptr< CSceneProxy >& scene,
                                     bool active) const override;
  CParticleGroupSceneNodeProxy* BuildGroupNode(const CParticleGroupSceneNodeCreateData& data,
                                               const rstl::ncrc_ptr< CSceneProxy >& scene, bool active) const override;
};

static const CParticleRenderNodeBuilder_EngineMP1 sNodeBuilder;

const IParticleRenderNodeBuilder* particle_render_node_builder() { return &sNodeBuilder; }

static inline void SetupParams(CParticleSystemParms& parms, CGameArea& area, const CGameObjectComponent* owner,
                               const rstl::intrusive_ptr< CParticleExternalData >& data) {
  parms.mExternalData = data;
  parms.mAreaAssetId = area.GetAssetId();
  if (owner != nullptr) {
    parms.mOwnerId = owner->GetEntityUniqueId().GetRaw();
  }
  parms.mSeed = area.Random().GetSeed();
  area.Random().Next();
}

CParticleSystemParms build_params(const CStateManager&, CGameArea& area, const char*,
                                  const rstl::intrusive_ptr< CParticleExternalData >& data) {
  CParticleSystemParms parms(CParticleSystemParms::kSI_Default);
  SetupParams(parms, area, nullptr, data);
  return parms;
}

CParticleSystemParms build_params(const CStateManager&, CGameArea& area, const CEntityMP1* entity,
                                  const rstl::intrusive_ptr< CParticleExternalData >& data) {
  CParticleSystemParms parms(CParticleSystemParms::kSI_Default);
  SetupParams(parms, area, entity != nullptr ? entity->GetOwnerGOC() : nullptr, data);
  return parms;
}

CParticleSystemParms build_params(const CStateManager&, CGameArea& area, const CGameObjectComponent* component,
                                  const rstl::intrusive_ptr< CParticleExternalData >& data) {
  CParticleSystemParms parms(CParticleSystemParms::kSI_Default);
  SetupParams(parms, area, component, data);
  return parms;
}

CParticleSystemParms build_params(const CStateManager&, CGameArea& area, const CEntityInfoMP1* info,
                                  const rstl::intrusive_ptr< CParticleExternalData >& data) {
  CParticleSystemParms parms(CParticleSystemParms::kSI_Default);
  SetupParams(parms, area, info != nullptr ? info->GetOwner() : nullptr, data);
  return parms;
}

CParticleSystemParms build_params(const CStateManager&, CGameArea& area, const CEntityInfoMP1& info,
                                  const rstl::intrusive_ptr< CParticleExternalData >& data,
                                  EOptionalSystemFlags flags) {
  CParticleSystemParms parms(CParticleSystemParms::kSI_Default);
  SetupParams(parms, area, info.GetOwner(), data);
  parms.x0_6_ = (flags & kOSF_Unknown2) != 0;
  return parms;
}

CParticleSystemParms build_params_non_random_seed(const char*, const rstl::intrusive_ptr< CParticleExternalData >& data) {
  CParticleSystemParms parms(CParticleSystemParms::kSI_Default);
  parms.mExternalData = data;
  return parms;
}

template < typename T, typename TTokenType >
static inline TTokenType FindByName(const char* name) {
  if (const CObjectTag* tag = gpResourceFactory->GetResourceIdByName(name)) {
    return TTokenType(gpResourceStore->GetObj(*tag));
  }
  return TTokenType(static_cast< T* >(nullptr));
}

TLockedToken< CGenDescription > build_gen_description(const CObjectId& id, const CObjectId& owner) {
  return build_unlocked_gen_description(id, owner);
}

TToken< CGenDescription > build_unlocked_gen_description(const CObjectId& id,
                                                         const CObjectId& owner) {
  return gpResourceStore->GetObj(CObjectTag('GENP', id, owner, nullptr));
}

TLockedToken< CGenDescription > build_gen_description_by_name(const char* name) {
  return build_unlocked_gen_description_by_name(name);
}

TToken< CGenDescription > build_unlocked_gen_description_by_name(const char* name) {
  return FindByName< CGenDescription, TToken< CGenDescription > >(name);
}

TLockedToken< CSwooshDescription > build_swoosh_description(const CObjectId& id,
                                                            const CObjectId& owner) {
  return gpResourceStore->GetObj(CObjectTag('SWSH', id, owner, nullptr));
}

TLockedToken< CSwooshDescription > build_swoosh_description_by_name(const char* name) {
  return FindByName< CSwooshDescription, TLockedToken< CSwooshDescription > >(name);
}

TToken< CWeaponDescription > build_unlocked_weapon_description(const CObjectId& id,
                                                               const CObjectId& owner) {
  return gpResourceStore->GetObj(CObjectTag(CProjectileWeapon::ResType(), id, owner, nullptr));
}

TLockedToken< CWeaponDescription > build_weapon_description(const CObjectId& id,
                                                            const CObjectId& owner) {
  return build_unlocked_weapon_description(id, owner);
}

TLockedToken< CWeaponDescription > build_weapon_description_by_name(const char* name) {
  return FindByName< CWeaponDescription, TLockedToken< CWeaponDescription > >(name);
}

TLockedToken< CElectricDescription > electric_build_description(const char* name) {
  return FindByName< CElectricDescription, TLockedToken< CElectricDescription > >(name);
}

TLockedToken< CElectricDescription > electric_build_description(const CObjectId& id,
                                                                const CObjectId& owner) {
  if (id == CObjectId::Invalid()) {
    return TLockedToken< CElectricDescription >(static_cast< CElectricDescription* >(nullptr));
  }
  return gpResourceStore->GetObj(
      CObjectTag(CParticleElectric::StaticResType(), id, owner, nullptr));
}

TToken< CElectricDescription > electric_build_unlocked_description(const CObjectId& id,
                                                                   const CObjectId& owner) {
  if (id == CObjectId::Invalid()) {
    return TToken< CElectricDescription >(static_cast< CElectricDescription* >(nullptr));
  }
  return gpResourceStore->GetObj(
      CObjectTag(CParticleElectric::StaticResType(), id, owner, nullptr));
}

TLockedToken< CParticleElectric2Description > electric2_build_description(const char* name) {
  return FindByName< CParticleElectric2Description, TLockedToken< CParticleElectric2Description > >(
      name);
}

void particlegen_set_orientation(CParticleGen& gen, const CTransform4f& xf) { gen.MPT_SetOrientation(xf); }

void particlegen_update(CParticleGen& gen, float dt) { gen.Update(dt, NParticle::TUpdateFlags(1)); }

void particlegen_update(CParticleGen* gen, float dt) {
  if (gen != nullptr) {
    particlegen_update(*gen, dt);
  }
}

void particlegen_set_global_translation(CParticleGen& gen, const CVector3f& translation) {
  gen.MPT_SetGlobalTranslation(translation);
}

void particlegen_set_global_translation(CParticleGen* gen, const CVector3f& translation) {
  if (gen != nullptr) {
    particlegen_set_global_translation(*gen, translation);
  }
}

void particlegen_set_global_orientation(CParticleGen& gen, const CTransform4f& xf) { gen.MPT_SetGlobalOrientation(xf); }

void particlegen_set_global_orientation(CParticleGen* gen, const CTransform4f& xf) {
  if (gen != nullptr) {
    particlegen_set_global_orientation(*gen, xf);
  }
}

void particlegen_set_global_scale(CParticleGen& gen, const CVector3f& scale) { gen.MPT_SetGlobalScale(scale); }

static inline rstl::optional_object< CAABox > GetBounds(const CParticleGen& gen) {
  const CAABoxOptional& bounds = gen.GetRenderBounds();
  if (bounds.valid()) {
    return rstl::optional_object< CAABox >(*bounds);
  }
  return rstl::optional_object< CAABox >();
}

rstl::optional_object< CAABox > particlegen_get_bounds(CParticleGen& gen) { return GetBounds(gen); }

void particlegen_set_modulation_color(CParticleGen& gen, const CColor4i& color) { gen.SetModulationColor(color, true); }

void elementgen_set_translation(CElementGen& gen, const CVector3f& translation) { gen.MPT_SetTranslation(translation); }

const CVector3f& elementgen_get_translation(const CElementGen& gen) { return gen.MPT_GetTranslation(); }

void elementgen_set_orientation(CElementGen& gen, const CTransform4f& xf) { gen.MPT_SetOrientation(xf); }

CTransform4f elementgen_get_orientation(const CElementGen& gen) { return gen.MPT_GetOrientation(); }

void elementgen_set_global_translation(CElementGen& gen, const CVector3f& translation) {
  gen.MPT_SetGlobalTranslation(translation);
}

void elementgen_set_global_orientation(CElementGen& gen, const CTransform4f& xf) { gen.MPT_SetGlobalOrientation(xf); }

void elementgen_set_global_orientation_and_translation(CElementGen& gen, const CTransform4f& xf) {
  gen.MPT_SetGlobalOrientation(xf);
  gen.MPT_SetGlobalTranslation(xf.GetTranslation());
}

void elementgen_set_global_scale(CElementGen& gen, const CVector3f& scale) { gen.MPT_SetGlobalScale(scale); }

const CVector3f& elementgen_get_global_scale(CElementGen& gen) { return gen.MPT_GetGlobalScale(); }

rstl::optional_object< CAABox > elementgen_get_bounds(CElementGen& gen) { return GetBounds(gen); }

CElementGen* elementgen_build(const TLockedToken< CGenDescription >& desc, const rstl::ncrc_ptr< CSceneProxy >& scene,
                              const CParticleSystemParms& parms) {
  return new CElementGen(scene, desc, parms);
}

CElementGen* elementgen_build(const rstl::ncrc_ptr< CSceneProxy >& scene, const TLockedToken< CGenDescription >& desc,
                              const CParticleSystemParms& parms) {
  return new CElementGen(scene, desc, parms);
}

void swoosh_set_translation(CParticleSwoosh& swoosh, const CVector3f& translation) {
  swoosh.MPT_SetTranslation(translation);
}

void swoosh_set_orientation(CParticleSwoosh& swoosh, const CTransform4f& xf) { swoosh.MPT_SetOrientation(xf); }

void swoosh_set_global_translation(CParticleSwoosh& swoosh, const CVector3f& translation) {
  swoosh.MPT_SetGlobalTranslation(translation);
}

void swoosh_set_global_orientation(CParticleSwoosh& swoosh, const CTransform4f& xf) {
  swoosh.MPT_SetGlobalOrientation(xf);
}

void swoosh_set_global_scale(CParticleSwoosh& swoosh, const CVector3f& scale) { swoosh.MPT_SetGlobalScale(scale); }

void swoosh_update(CParticleSwoosh& swoosh, float dt) { swoosh.Update(dt, NParticle::TUpdateFlags(1)); }

void swoosh_force_update(CParticleSwoosh& swoosh, float dt) {
  swoosh.SetForceTick(true);
  swoosh.Update(dt, NParticle::TUpdateFlags(1));
}

rstl::optional_object< CAABox > swoosh_get_bounds(CParticleSwoosh& swoosh) { return GetBounds(swoosh); }

TParticlePooledBuffer< SSwooshData >& swoosh_swoosh_list(CParticleSwoosh& swoosh) { return swoosh.Nodes(); }

const TParticlePooledBuffer< SSwooshData >& swoosh_get_swoosh_list(CParticleSwoosh& swoosh) { return swoosh.Nodes(); }

int swoosh_get_current_emitter_index(CParticleSwoosh& swoosh) { return swoosh.GetCurrentNode(); }

CParticleSwoosh* swoosh_build(const TLockedToken< CSwooshDescription >& desc, const rstl::ncrc_ptr< CSceneProxy >& scene,
                              const CParticleSystemParms& parms) {
  return new CParticleSwoosh(scene, desc, parms, 0);
}

CParticleGen* electric_build(const rstl::ncrc_ptr< CSceneProxy >& scene, const TLockedToken< CElectricDescription >& desc,
                             const CParticleSystemParms& parms) {
  return new ("NA", nullptr) CParticleElectric(scene, desc, parms);
}

CParticleGen* electric2_build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                              const TLockedToken< CParticleElectric2Description >& desc,
                              const CParticleSystemParms& parms, bool noStartSystems) {
  return new ("NA", nullptr) CParticleElectric2(scene, desc, parms, noStartSystems);
}

bool is_render_hot_thermal(const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  return gameLogic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Thermal &&
         gameLogic.GetThermalFlag() == 0;
}

template < typename TProxy >
static inline void QueueRender(const CStateManager& mgr, CGameRenderCommandState& state, TProxy& proxy,
                               const CModelFlagsMPT& flags, float heat) {
  if (is_render_hot_thermal(mgr)) {
    proxy.QueueRenderThermal(state, flags, heat);
  } else {
    proxy.QueueRenderDefault_Unsorted(state, flags);
    proxy.QueueRenderDefault_Sorted(state, flags);
  }
}

void render_particle(const CStateManager& mgr, CGameRenderCommandState& state, CParticleGen& gen,
                     const CModelFlagsMPT& flags, float heat) {
  const rstl::ncrc_ptr< CRenderSceneNodeProxy > proxy = gen.RenderProxy();
  CModelFlagsMPT drawFlags = flags;
  if (sUseSubtractiveBlend) {
    drawFlags = drawFlags.WithOtherFlags(CModelFlagsMPT::TFlags(skSubtractiveBlendFlag));
  }
  if (gen.GetGroupNodeProxy()) {
    if (proxy && proxy->IsActive()) {
      QueueRender(mgr, state, static_cast< CParticleGroupSceneNodeProxyMP1& >(*proxy), drawFlags, heat);
    }
  } else if (proxy && proxy->IsActive()) {
    QueueRender(mgr, state, static_cast< CParticleSceneNodeProxyMP1& >(*proxy), drawFlags, heat);
  }
}

void render_particle(const CStateManager& mgr, CGameRenderCommandState& state, CParticleGen& gen, float heat) {
  render_particle(mgr, state, gen, CModelFlagsMPT::Normal(), heat);
}

void render_weapon_particle(const CStateManager& mgr, CGameRenderCommandState& state,
                            const CProjectileWeaponMP1& weapon) {
  CParticleGroupSceneNodeProxyMP1* const proxy =
      static_cast< CParticleGroupSceneNodeProxyMP1* >(weapon.GetGroupNodeProxy().get());
  if (proxy == nullptr || !proxy->IsActive()) {
    return;
  }
  CModelFlagsMPT flags = CModelFlagsMPT::Normal();
  if (sUseSubtractiveBlend) {
    flags = flags.WithOtherFlags(CModelFlagsMPT::TFlags(skSubtractiveBlendFlag));
  }
  QueueRender(mgr, state, *proxy, flags, weapon.GetThermalHeat());
}

void render_hud_particle(CGuiRenderCommandState& state, CParticleGen& gen, const CModelFlagsMPT& flags) {
  const rstl::ncrc_ptr< CRenderSceneNodeProxy > proxy = gen.RenderProxy();
  if (gen.GetGroupNodeProxy()) {
    if (proxy && proxy->IsActive()) {
      static_cast< CParticleGroupSceneNodeProxyMP1& >(*proxy).QueueRenderHUD_VisorEffect(state, flags);
    }
  } else if (proxy && proxy->IsActive()) {
    static_cast< CParticleSceneNodeProxyMP1& >(*proxy).QueueRenderHUD_VisorEffect(state, flags);
  }
}

void render_particle_effect_module(const CStateManager& mgr, CGameRenderCommandState& state, CEffectModule& effect) {
  for (CParticleGen* const gen : effect.GetParticleGens()) {
    render_particle(mgr, state, *gen, CModelFlagsMPT::Normal(), 1.f);
  }
}

void add_particle_to_renderer(const CStateManagerGameLogicMP1& gameLogic, CParticleGen& gen) {
  gameLogic.AddParticleGen(gen, 0.f);
}

void add_effect_module_to_renderer(const CStateManagerGameLogicMP1& gameLogic, CEffectModule& effect) {
  for (CParticleGen* const gen : effect.GetParticleGens()) {
    gameLogic.AddParticleGen(*gen, 0.f);
  }
}

void set_particle_use_subtractive_blend(bool use) { sUseSubtractiveBlend = use; }

void enable_particle_render_in_depth_pre_pass(CParticleGen& gen) {
  if (gen.mNode) {
    static_cast< CParticleSceneNodeProxyMP1& >(*gen.mNode).EnableQueueForDepthPrePass();
  }
  if (CParticleGroupSceneNodeProxy* const group = gen.GetGroupNodeProxy().get()) {
    static_cast< CParticleGroupSceneNodeProxyMP1* >(group)->EnableQueueForDepthPrePass();
  }
}

CElementGen* build_elementgen_use_system_orientation_at_time_of_particle_creation(
    const TLockedToken< CGenDescription >& desc, const rstl::ncrc_ptr< CSceneProxy >& scene,
    const CParticleSystemParms& parms) {
  return new CElementGen(scene, desc, parms);
}

void _elementgen_force_particle_creation_after_external_transform_data_was_set(CElementGen& gen, int count,
                                                                               CParticleGen::ERecursive recursive) {
  gen.xa0_1_ = false;
  gen.HACK_ForceUpdateSysAndEmitter(recursive);
  gen.ForceParticleCreation(count, recursive);
}

void elementgen_force_particle_creation_after_external_transform_data_was_set(CElementGen& gen, int count) {
  _elementgen_force_particle_creation_after_external_transform_data_was_set(gen, count, CParticleGen::ERecursive(0));
}

void elementgen_force_recursive_particle_creation_after_external_transform_data_was_set(CElementGen& gen) {
  _elementgen_force_particle_creation_after_external_transform_data_was_set(gen, -1, CParticleGen::ERecursive(1));
}

void elementgen_set_modulation_color(CElementGen& gen, const CColor4i& color) { gen.SetModulationColor(color, true); }

CParticleSceneNodeProxy* CParticleRenderNodeBuilder_EngineMP1::BuildNode(const CParticleSceneNodeCreateData& data,
                                                                         const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                                         bool active) const {
  return CParticleSceneNodeProxyMP1::Build(data, scene, active);
}

CParticleGroupSceneNodeProxy*
CParticleRenderNodeBuilder_EngineMP1::BuildGroupNode(const CParticleGroupSceneNodeCreateData& data,
                                                     const rstl::ncrc_ptr< CSceneProxy >& scene, bool active) const {
  return CParticleGroupSceneNodeProxyMP1::Build(data, scene, active);
}
} // namespace NParticleUtilsMP1

#pragma once

#include "Kyoto/CToken.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CEffectModule;
class CStateManagerGameLogicMP1;
class CAABox;
class CColor4i;
class CElectricDescription;
class CElementGen;
class CEntityInfoMP1;
class CEntityMP1;
class CGameArea;
class CGameObjectComponent;
class CGameRenderCommandState;
class CGenDescription;
class CGuiRenderCommandState;
class CModelFlagsMPT;
class CObjectId;
class CParticleElectric2Description;
class CParticleExternalData;
class CParticleGen;
class CParticleSystemParms;
class CProjectileWeaponMP1;
class IParticleRenderNodeBuilder;
class CSceneProxy;
class CStateManager;
class CParticleSwoosh;
class CSwooshDescription;
class CTransform4f;
class CVector3f;
class CWeaponDescription;
struct SSwooshData;
template < typename T >
class TParticlePooledBuffer;

// Short ways to make, move and draw particle effects.
namespace NParticleUtilsMP1 {
void render_particle(const CStateManager& mgr, CGameRenderCommandState& state, CParticleGen& gen,
                     const CModelFlagsMPT& flags, float heat);
void render_particle(const CStateManager& mgr, CGameRenderCommandState& state, CParticleGen& gen,
                     float heat);
void render_hud_particle(CGuiRenderCommandState& state, CParticleGen& gen, const CModelFlagsMPT& flags);
void set_particle_use_subtractive_blend(bool use);
bool is_render_hot_thermal(const CStateManager& mgr); // something hot, seen through the thermal visor
void render_weapon_particle(const CStateManager& mgr, CGameRenderCommandState& state, const CProjectileWeaponMP1& weapon);
void add_particle_to_renderer(const CStateManagerGameLogicMP1& gameLogic, CParticleGen& gen);
const IParticleRenderNodeBuilder* particle_render_node_builder();

enum EOptionalSystemFlags : int { kOSF_Unknown1 = 1, kOSF_Unknown2 = 2 };
CParticleSystemParms build_params(const CStateManager& mgr, CGameArea& area,
                                  const CEntityInfoMP1* info,
                                  const rstl::intrusive_ptr< CParticleExternalData >& data);
CParticleSystemParms build_params(const CStateManager& mgr, CGameArea& area, const char* name,
                                  const rstl::intrusive_ptr< CParticleExternalData >& data);
CParticleSystemParms build_params(const CStateManager& mgr, CGameArea& area,
                                  const CEntityMP1* entity,
                                  const rstl::intrusive_ptr< CParticleExternalData >& data);
CParticleSystemParms build_params(const CStateManager& mgr, CGameArea& area,
                                  const CGameObjectComponent* component,
                                  const rstl::intrusive_ptr< CParticleExternalData >& data);
CParticleSystemParms build_params(const CStateManager& mgr, CGameArea& area,
                                  const CEntityInfoMP1& info,
                                  const rstl::intrusive_ptr< CParticleExternalData >& data,
                                  EOptionalSystemFlags flags);
CParticleSystemParms build_params_non_random_seed(const char* name,
                                                  const rstl::intrusive_ptr< CParticleExternalData >& data);
CElementGen* elementgen_build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                               const TLockedToken< CGenDescription >& desc,
                               const CParticleSystemParms& parms);
CElementGen* elementgen_build(const TLockedToken< CGenDescription >& desc,
                               const rstl::ncrc_ptr< CSceneProxy >& scene,
                               const CParticleSystemParms& parms);
CElementGen* build_elementgen_use_system_orientation_at_time_of_particle_creation(
    const TLockedToken< CGenDescription >& desc, const rstl::ncrc_ptr< CSceneProxy >& scene,
    const CParticleSystemParms& parms);
void elementgen_force_particle_creation_after_external_transform_data_was_set(CElementGen& gen,
                                                                              int count);
void elementgen_force_recursive_particle_creation_after_external_transform_data_was_set(
    CElementGen& gen);
CParticleGen* electric_build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                             const TLockedToken< CElectricDescription >& desc,
                             const CParticleSystemParms& parms);
CParticleGen* electric2_build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                              const TLockedToken< CParticleElectric2Description >& desc,
                              const CParticleSystemParms& parms, bool b);
CParticleSwoosh* swoosh_build(const TLockedToken< CSwooshDescription >& desc, const rstl::ncrc_ptr< CSceneProxy >& scene,
                              const CParticleSystemParms& parms);
void elementgen_set_translation(CElementGen& gen, const CVector3f& translation);
void elementgen_set_orientation(CElementGen& gen, const CTransform4f& xf);
const CVector3f& elementgen_get_translation(const CElementGen& gen);
CTransform4f elementgen_get_orientation(const CElementGen& gen);
void enable_particle_render_in_depth_pre_pass(CParticleGen& gen);
void elementgen_set_global_translation(CElementGen& gen, const CVector3f& translation);
void elementgen_set_global_orientation(CElementGen& gen, const CTransform4f& xf);
void elementgen_set_global_scale(CElementGen& gen, const CVector3f& scale);
const CVector3f& elementgen_get_global_scale(CElementGen& gen);
rstl::optional_object< CAABox > elementgen_get_bounds(CElementGen& gen);
void elementgen_set_modulation_color(CElementGen& gen, const CColor4i& color);
rstl::optional_object< CAABox > swoosh_get_bounds(CParticleSwoosh& swoosh);
void swoosh_update(CParticleSwoosh& swoosh, float dt);
TParticlePooledBuffer< SSwooshData >& swoosh_swoosh_list(CParticleSwoosh& swoosh);
const TParticlePooledBuffer< SSwooshData >& swoosh_get_swoosh_list(CParticleSwoosh& swoosh);
int swoosh_get_current_emitter_index(CParticleSwoosh& swoosh);
void swoosh_force_update(CParticleSwoosh& swoosh, float dt);
void swoosh_set_translation(CParticleSwoosh& swoosh, const CVector3f& translation);
void swoosh_set_orientation(CParticleSwoosh& swoosh, const CTransform4f& xf);
void swoosh_set_global_translation(CParticleSwoosh& swoosh, const CVector3f& translation);
void swoosh_set_global_orientation(CParticleSwoosh& swoosh, const CTransform4f& xf);
void swoosh_set_global_scale(CParticleSwoosh& swoosh, const CVector3f& scale);
CParticleSwoosh* swoosh_build(const TLockedToken< CSwooshDescription >& desc,
                              const rstl::ncrc_ptr< CSceneProxy >& scene, const CParticleSystemParms& parms);
void particlegen_update(CParticleGen& gen, float dt);
void particlegen_set_global_translation(CParticleGen& gen, const CVector3f& translation);
void particlegen_set_orientation(CParticleGen& gen, const CTransform4f& xf);
void particlegen_set_global_scale(CParticleGen& gen, const CVector3f& scale);
void particlegen_set_global_orientation(CParticleGen& gen, const CTransform4f& xf);
void particlegen_set_modulation_color(CParticleGen& gen, const CColor4i& color);
// These do nothing without one.
void particlegen_update(CParticleGen* gen, float dt);
void particlegen_set_global_translation(CParticleGen* gen, const CVector3f& translation);
void particlegen_set_global_orientation(CParticleGen* gen, const CTransform4f& xf);
rstl::optional_object< CAABox > particlegen_get_bounds(CParticleGen& gen);

// What the names stand for is loaded right away, except by the unlocked ones. An unknown name gives an empty one.
TLockedToken< CGenDescription > build_gen_description(const CObjectId& id, const CObjectId& owner);
TToken< CGenDescription > build_unlocked_gen_description(const CObjectId& id,
                                                         const CObjectId& owner);
TLockedToken< CGenDescription > build_gen_description_by_name(const char* name);
TToken< CGenDescription > build_unlocked_gen_description_by_name(const char* name);
TLockedToken< CSwooshDescription > build_swoosh_description(const CObjectId& id,
                                                            const CObjectId& owner);
TLockedToken< CSwooshDescription > build_swoosh_description_by_name(const char* name);
TToken< CWeaponDescription > build_unlocked_weapon_description(const CObjectId& id,
                                                               const CObjectId& owner);
TLockedToken< CWeaponDescription > build_weapon_description(const CObjectId& id,
                                                            const CObjectId& owner);
TLockedToken< CWeaponDescription > build_weapon_description_by_name(const char* name);
TLockedToken< CElectricDescription > electric_build_description(const char* name);
TLockedToken< CElectricDescription > electric_build_description(const CObjectId& id,
                                                                const CObjectId& owner);
TToken< CElectricDescription > electric_build_unlocked_description(const CObjectId& id,
                                                                   const CObjectId& owner);
TLockedToken< CParticleElectric2Description > electric2_build_description(const char* name);
void elementgen_set_global_orientation_and_translation(CElementGen& gen, const CTransform4f& xf);
void add_effect_module_to_renderer(const CStateManagerGameLogicMP1& gameLogic,
                                   CEffectModule& effect);
void render_particle_effect_module(const CStateManager& mgr, CGameRenderCommandState& state, CEffectModule& effect);
} // namespace NParticleUtilsMP1

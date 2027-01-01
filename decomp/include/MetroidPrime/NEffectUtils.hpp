#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Particles/CParticleExternalData.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "MetroidPrime/NRenderGOC.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CActorInfoProxy;
class CGameCamera;
class CElementGen;
class CGameObjectComponent;
class CElementGen;
class CModelLightingData;
class CParticleElectric;
class CParticleGen;
class CParticleSwoosh;
class CObjectId;
class CParticleGen;
class CStateManager;
class CToken;
class CTransform4f;
class CVector3f;

namespace NEffectUtils {

// Gives an object's particles what they ask for: the state manager and the component they are on.
struct SExternalDataHelper {
  SExternalDataHelper();
  SExternalDataHelper(const CStateManager& mgr);
  SExternalDataHelper(const CStateManager& mgr, CGameObjectComponent& owner);

  void SetupProxy(const CStateManager& mgr, CGameObjectComponent& owner);
  void SetupProxyWithoutGOC(const CStateManager& mgr);

  CActorInfoProxy mProxy;
  rstl::intrusive_ptr< CParticleExternalData > mData;
};
CHECK_SIZEOF(SExternalDataHelper, 0x38);

// The names of these two are guesses.
struct SActorInfoProxyTraits {
  inline void delete_ptr(CActorInfoProxy* proxy) const { CMemoryPooled::FreePooled(proxy); }
};
typedef rstl::single_ptr< CActorInfoProxy, SActorInfoProxyTraits > TActorInfoProxyPtr;

void setup_actor_info_proxy(CActorInfoProxy& proxy, const CStateManager& mgr, CGameObjectComponent* component);
TActorInfoProxyPtr build_actor_info_proxy(const CStateManager& mgr, CGameObjectComponent& component);
const CGameCamera* get_current_camera_for_particle_system_evaluators(const CStateManager& mgr);
NParticle::TUpdateFlags get_update_flags(const CStateManager& mgr);
// The result's type is a guess.
CElementGen* construct_effect(const CToken& effect, CStateManager& mgr, const CGameObjectComponent& owner,
                              const rstl::intrusive_ptr< CParticleExternalData >& data,
                              const CModelLightingData* lighting, NRenderGOC::ERenderTargetScene scene);

CParticleGen* construct_effect(const CObjectId& effect, CStateManager& mgr, const CGameObjectComponent& owner,
                               const rstl::intrusive_ptr< CParticleExternalData >& data,
                               const CModelLightingData* lighting, NRenderGOC::ERenderTargetScene scene);
CParticleGen* construct_effect_generic(const CToken& effect, CStateManager& mgr, const CGameObjectComponent& owner,
                                       const rstl::intrusive_ptr< CParticleExternalData >& data,
                                       const CModelLightingData* lighting, NRenderGOC::ERenderTargetScene scene);
CParticleSwoosh* construct_effect_swoosh(const CToken& effect, CStateManager& mgr, const CGameObjectComponent& owner,
                                         const rstl::intrusive_ptr< CParticleExternalData >& data,
                                         const CModelLightingData* lighting, NRenderGOC::ERenderTargetScene scene);
CParticleElectric* construct_effect_electric(const CToken& effect, CStateManager& mgr,
                                             const CGameObjectComponent& owner,
                                             const rstl::intrusive_ptr< CParticleExternalData >& data,
                                             const CModelLightingData* lighting,
                                             NRenderGOC::ERenderTargetScene scene);
void update_effect_transform(CParticleGen& effect, const CTransform4f& xf, const CVector3f& scale);

} // namespace NEffectUtils

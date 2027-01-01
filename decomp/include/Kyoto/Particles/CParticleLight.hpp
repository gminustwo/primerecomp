#pragma once

#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Math/CAABoxOptional.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CElementGen;
class CLightSceneNodeProxy;
class CParticleLightDescription;
class CSceneProxy;
namespace NEvaluator {
class CVarContext;
}

// The light of an effect that is one.
class CParticleLight {
public:
  explicit CParticleLight(const CParticleLightDescription& description);
  ~CParticleLight();

  static rstl::single_ptr< CParticleLight > Create(const NEvaluator::CVarContext& ctx, const CElementGen& system,
                                                   const rstl::ncrc_ptr< CSceneProxy >& scene);

  void Update(NEvaluator::CVarContext& ctx, const CElementGen& system);
  CAABoxOptional GetInfluenceBounds() const;
  void SetActive(bool active);

private:
  const CParticleLightDescription* mDescription; // the names of these two are guesses
  rstl::single_ptr< CLightSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mNode;
};
CHECK_SIZEOF(CParticleLight, 0x10);

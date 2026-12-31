#include "MetroidPrime/CLightHintManager.hpp"

#include "Kyoto/Particles/CParticleGen.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CLightHintGOC.hpp"

CLightHintManager::CLightHintManager() : mOwnerId(kInvalidUniqueId) {}

CLightHintManager::~CLightHintManager() {}

void CLightHintManager::BeforeThink(const CStateManager& mgr) { UpdatePrimaryLightDirection(mgr); }

void CLightHintManager::UpdatePrimaryLightDirection(const CStateManager& mgr) const {
  if (const CLightHintGOC* const owner =
          CLightHintGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mOwnerId))) {
    CParticleGen::SetDominantLightDirectionById(owner->EntityGOC()->Placement().mTransform.GetColumn(2),
                                                mgr.GetType());
  }
}

void CLightHintManager::RegisterExclusivePrimaryLightDirectionOwner(const CStateManager& mgr,
                                                                    const CLightHintGOC& owner) {
  if (mOwnerId != kInvalidUniqueId && mOwnerId != owner.GetUniqueId()) {
    // Two of them at once: only a message was made of it, which the game leaves out.
    CLightHintGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mOwnerId));
  }
  mOwnerId = owner.GetUniqueId();
}

void CLightHintManager::UnregisterExclusivePrimaryLightDirectionOwner(const CLightHintGOC& owner) {
  if (mOwnerId == owner.GetUniqueId()) {
    mOwnerId = kInvalidUniqueId;
  }
}

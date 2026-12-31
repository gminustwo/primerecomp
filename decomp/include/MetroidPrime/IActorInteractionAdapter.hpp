#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CContactResult.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CAABox;
class CColor4f;
class CEntityGOC;
class CStateManager;
class IRulesConditions;

// What an actor does when something touches it, for CActorInteractionGOC.
class IActorInteractionAdapter {
public:
  virtual ~IActorInteractionAdapter() {}
  virtual CContactResult ProcessContact(CStateManager& mgr, const CContactResult& a, const CContactResult& b) = 0;
  virtual void UpdateConditions(const CStateManager& mgr, const CEntityGOC& entity,
                                IRulesConditions& conditions) const = 0;
  virtual rstl::optional_object< CVector3f > GetProjectileVelocityWR(const CStateManager& mgr) const = 0;
  virtual bool IsValidForCompositeBoundsCheck(const CStateManager& mgr, const CAABox& bounds) const = 0;
  virtual void StartColorFlash(CStateManager& mgr, const CColor4f& color) {}
};

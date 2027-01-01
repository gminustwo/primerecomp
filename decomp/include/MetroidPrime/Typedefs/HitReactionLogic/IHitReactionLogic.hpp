#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/NContactUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIHitReactionLogic.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"
#include "rstl/optional_object.hpp"

class CAnimationControllerProxy;
class CCreatureMovementGOC;
class CDamageDescriptor;
class CDamageInfo;
class CStateManager;

// From where something counts as hit, and how far that throws it.
class IHitReactionLogic : public ITypedefInterface {
public:
  IHitReactionLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IHitReactionLogic() override;

  TYPEDEF_INTERFACE(HitReactionLogic);

  virtual bool ShouldSnapBasedOnContactZone(NContactUtils::EContactZone zone) const = 0;
  virtual NContactUtils::EContactZone CalculateContactZone(const CAnimationControllerProxy& proxy,
                                                           const CCreatureMovementGOC& movement,
                                                           const CStateManager& mgr, TUniqueId id,
                                                           NContactUtils::EContactZone zone,
                                                           const CDamageDescriptor& damage) const = 0;
  virtual bool ShouldUseProceduralKnockback() const = 0;
  virtual float ProceduralKnockbackDistance(const rstl::optional_object< CDamageInfo >& info) const = 0;
  virtual float ProceduralKnockbackDuration() const = 0;
};
CHECK_SIZEOF(IHitReactionLogic, 0x18);

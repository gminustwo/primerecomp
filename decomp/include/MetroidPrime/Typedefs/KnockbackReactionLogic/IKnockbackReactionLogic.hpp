#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/NContactUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIKnockbackReactionLogic.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CActorModuleMovement;
class CAnimationControllerProxy;
class CDamageDescriptor;
class CStateManager;

// From where something counts as hit when it is knocked back.
class IKnockbackReactionLogic : public ITypedefInterface {
public:
  IKnockbackReactionLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IKnockbackReactionLogic() override;

  TYPEDEF_INTERFACE(KnockbackReactionLogic);

  virtual NContactUtils::EContactZone CalculateContactZone(const CAnimationControllerProxy& proxy,
                                                           const CActorModuleMovement& movement,
                                                           const CStateManager& mgr, TUniqueId id,
                                                           NContactUtils::EContactZone zone,
                                                           const CDamageDescriptor& damage) const = 0;
};
CHECK_SIZEOF(IKnockbackReactionLogic, 0x18);

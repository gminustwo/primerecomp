#pragma once

#include "MetroidPrime/ScriptLoader/SLdrKnockbackReactionLogic_FrontSnap.hpp"
#include "MetroidPrime/Typedefs/KnockbackReactionLogic/IKnockbackReactionLogic.hpp"

class CKnockbackReactionLogic_FrontSnap : public IKnockbackReactionLogic {
public:
  CKnockbackReactionLogic_FrontSnap(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CKnockbackReactionLogic_FrontSnap() override;

  TYPEDEF_CLASS(KnockbackReactionLogic_FrontSnap);

  NContactUtils::EContactZone CalculateContactZone(const CAnimationControllerProxy& proxy,
                                                   const CActorModuleMovement& movement, const CStateManager& mgr,
                                                   TUniqueId id, NContactUtils::EContactZone zone,
                                                   const CDamageDescriptor& damage) const override;
};
CHECK_SIZEOF(CKnockbackReactionLogic_FrontSnap, 0x18);

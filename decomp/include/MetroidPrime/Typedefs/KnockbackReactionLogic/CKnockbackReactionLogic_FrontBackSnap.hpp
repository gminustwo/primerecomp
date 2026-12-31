#pragma once

#include "MetroidPrime/ScriptLoader/SLdrKnockbackReactionLogic_FrontBackSnap.hpp"
#include "MetroidPrime/Typedefs/KnockbackReactionLogic/IKnockbackReactionLogic.hpp"

class CKnockbackReactionLogic_FrontBackSnap : public IKnockbackReactionLogic {
public:
  CKnockbackReactionLogic_FrontBackSnap(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CKnockbackReactionLogic_FrontBackSnap() override;

  TYPEDEF_CLASS(KnockbackReactionLogic_FrontBackSnap);

  NContactUtils::EContactZone CalculateContactZone(const CAnimationControllerProxy& proxy,
                                                   const CActorModuleMovement& movement, const CStateManager& mgr,
                                                   TUniqueId id, NContactUtils::EContactZone zone,
                                                   const CDamageDescriptor& damage) const override;
};
CHECK_SIZEOF(CKnockbackReactionLogic_FrontBackSnap, 0x18);

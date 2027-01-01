#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IAIPostGOC.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "types.h"

// // A place for a creature to look at or go to.
class CPointOfInterestGOC : public IAIPostGOC {
public:
  COMPONENT_CASTS(CPointOfInterestGOC);

  CPointOfInterestGOC(SGOComponentInfo& info);
  ~CPointOfInterestGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  // It has more virtual functions, not declared yet: IsReservedByE, IsReservedEv, GetOwnerEntityIdEv, TryReserveER, ReleaseE, GetCommonDataEv.

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool IsReservedBy(TUniqueId id) const override;

  bool IsReserved() const override;

  TUniqueId GetOwnerEntityId() const override;

  bool TryReserve(CStateManager& mgr, const CEntityGOC& entity) override;

  void Release(TUniqueId id) override;

  const SLdrAIPostCommonData& GetCommonData() const override;

private:
  TUniqueId mOwnerId; // who has it

public:
  rstl::intrusive_list_hook< CPointOfInterestGOC, 0, true > mLinkPointOfInterest;
};
CHECK_SIZEOF(CPointOfInterestGOC, 0x80);

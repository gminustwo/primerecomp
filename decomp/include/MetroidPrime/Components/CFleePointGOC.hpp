#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IAIPostGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "types.h"

class CFleePointGOC : public IAIPostGOC {
public:
  COMPONENT_CASTS(CFleePointGOC);

  CFleePointGOC(SGOComponentInfo& info);
  ~CFleePointGOC() override;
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
  // The game inlines it; the name is a guess.
  inline bool CanBeReservedBy(const TUniqueId& id) const { return mOwnerId == kInvalidUniqueId || mOwnerId == id; }

private:
  TUniqueId mOwnerId;

public: // the lists of the objects name it
  rstl::intrusive_list_hook< CFleePointGOC, 0, true > mLinkFleePoint;
};
CHECK_SIZEOF(CFleePointGOC, 0x80);

#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGameInstanceState;
class CHealthPhasesGOC;
class CTakeDamageGOC;

class CBossMeterStateGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CBossMeterStateGOC);

  CBossMeterStateGOC(SGOComponentInfo& info);
  ~CBossMeterStateGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool CacheRequiredComponents(); // whether it can take damage
  void UpdateGameInstanceState(CStateManager& mgr, CGameInstanceState& state) const;
  const CTakeDamageGOC* GetTakeDamageGOC(const CStateManager& mgr) const;
  const CHealthPhasesGOC* GetHealthPhasesComponent(const CStateManager& mgr) const;

private:
  rstl::single_ptr< ISlot > mEndFrameSlot;
  TUniqueId mHealthPhasesId;
  TUniqueId mTakeDamageId;
};
CHECK_SIZEOF(CBossMeterStateGOC, 0x80);

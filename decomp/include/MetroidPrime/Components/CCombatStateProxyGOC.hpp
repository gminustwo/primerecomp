#pragma once

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/CombatStateCondition/ICombatStateCondition.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Tells others when a fight begins or ends, and when one of its conditions does.
class CCombatStateProxyGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCombatStateProxyGOC);

  CCombatStateProxyGOC(SGOComponentInfo& info);
  ~CCombatStateProxyGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ForceUpdateCombatState(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetEnteredCombatArea(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetExitedCombatArea(CStateManager& mgr, const CScriptMsg& msg);

private:
  void Think(CStateManager& mgr, float dt);
  void UpdateCombatState(CStateManager& mgr);
  void CheckCombatStateConditions(CStateManager& mgr);

  TFrameSignal::slot mThinkSlot;
  rstl::vector< rstl::auto_ptr< ICombatStateCondition > > mConditions;
  rstl::vector< bool > mConditionStates;
  bool mInCombat;
};
CHECK_SIZEOF(CCombatStateProxyGOC, 0xc0);

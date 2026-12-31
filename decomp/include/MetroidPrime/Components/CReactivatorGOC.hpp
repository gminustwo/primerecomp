#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "types.h"

class CDamageInfo;

// Turns off what it is linked to when that has lost enough health, and on again later. The names of the fields and of
// the enum's values are guesses.
class CReactivatorGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CReactivatorGOC);

  CReactivatorGOC(SGOComponentInfo& info);
  ~CReactivatorGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Deactivate(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RequestDelete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reactivate(CStateManager& mgr, const CScriptMsg& msg);

  void HandleDamaged(CStateManager& mgr, int damage, int health, TUniqueId id, const CDamageInfo& info,
                     TUniqueId source);

  void Deactivate(CStateManager& mgr);

  void SetupFSM(CFiniteStateMachineInstance& machine);

  bool ShouldDeactivate(CStateManager& mgr, const CFSMProperties& properties) const;

  bool ShouldReactivate(CStateManager& mgr, const CFSMProperties& properties) const;

  void ForceDeactivate(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void Reactivate(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void Deactivated(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);

private:
  enum EState { kS_Active, kS_Deactivated, kS_Reactivating };

  TUniqueId mTarget;
  EState mState;
  int mHealthLimit;
};
CHECK_SIZEOF(CReactivatorGOC, 0x80);

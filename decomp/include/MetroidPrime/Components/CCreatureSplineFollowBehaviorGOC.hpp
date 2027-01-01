#pragma once

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/NAnimationController.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "types.h"

class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureSplineFollowBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureSplineFollowBehaviorGOC);

  CCreatureSplineFollowBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureSplineFollowBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void ConnectCreatureFunctors(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  const NAnimationController::EAnimationFacing GetFacingForMirroredAnims(const CStateManager& mgr);
  bool ShouldTurn(CStateManager& mgr, const CFSMProperties& properties) const;
  void UpdatePosition(CStateManager& mgr, const CFSMProperties& properties, float dt);

private:
  TUniqueId mPathId;
};
CHECK_SIZEOF(CCreatureSplineFollowBehaviorGOC, 0x80);

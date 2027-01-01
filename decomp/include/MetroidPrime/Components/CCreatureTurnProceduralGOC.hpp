#pragma once

#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/CSteeringGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NResetObject {
class SResetContext;
}

class CCreatureTargetingGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CSteeringGOC;

class CCreatureTurnProceduralGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureTurnProceduralGOC);

  CCreatureTurnProceduralGOC(SGOComponentInfo& info);
  ~CCreatureTurnProceduralGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_AddTurnSlave(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RemoveTurnSlave(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  bool SetupRequiredComponents(const CStateManager& mgr);
  void ConnectCreatureFunctors(CStateManager& mgr);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool IsEnabled(CStateManager& mgr, const CFSMProperties& properties) const;
  void Enable(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void Enable();
  void Disable(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void Disable(CStateManager& mgr);
  bool ShouldThink() const;
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  bool ShouldEndTurn(const CStateManager& mgr) const;
  bool ShouldTurn(const CStateManager& mgr) const;
  void SetSlaveTurnMode(CStateManager& mgr, CSteeringGOC::EFaceTargetMode mode);
  const CRelAngle GetTurnAngle(const CStateManager& mgr) const;
  const CCreatureTargetingGOC* GetTargetingComponent(const CStateManager& mgr) const;
  const CSteeringGOC* GetSteeringComponent(const CStateManager& mgr) const;

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mSteeringId;
  TUniqueId mTargetingId;
  float mTimeUntilTurn;
  bool mEnabled;
  rstl::vector< TUniqueId > mSlaves;
};
CHECK_SIZEOF(CCreatureTurnProceduralGOC, 0xc0);

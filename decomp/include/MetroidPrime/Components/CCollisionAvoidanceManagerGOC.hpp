#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/PathFinding/NCollisionAvoidance.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CRandom16;

// Collects who stays out of the others' way, and gives each of them what limits its velocity.
class CCollisionAvoidanceManagerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCollisionAvoidanceManagerGOC);

  CCollisionAvoidanceManagerGOC(SGOComponentInfo& info);
  ~CCollisionAvoidanceManagerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void BeforeThink(CStateManager& mgr, float dt);
  typedef rstl::vector< NCollisionAvoidance::SCollisionAvoidanceAgent > TAgents; // the name is a guess

  rstl::single_ptr< ISlot > ConnectGatherCollisionAvoidanceAgents(
      const TFunctorR< void, CStateManager&, TAgents&, const NCollisionAvoidance::EOptimizationVelocityType >&
          callback);

private:
  void UpdateBeforeThinkHandle();
  TAgents GatherCollisionAvoidanceAgents(CStateManager& mgr) const;
  void ApplyConstraintsToAgentsInducedByDynamicObstacles(CStateManager& mgr, TAgents& agents) const;
  void ApplyConstraintsToAgentsInducedByStaticObstacles(CStateManager& mgr, TAgents& agents) const;
  void SortAgentConstraints(TAgents& agents, CRandom16& rand) const;
  void ApplyConstraintsToAgentsInducedByAgents(TAgents& agents) const;
  void ApplyConstraintsToAgentsInducedByEntity(CStateManager& mgr, TAgents& agents, const CEntityGOC& entity) const;

  TFrameSignal::slot mBeforeThinkSlot;
  TSignalR< void, CStateManager&, TAgents&, const NCollisionAvoidance::EOptimizationVelocityType > mGatherAgents;
};
CHECK_SIZEOF(CCollisionAvoidanceManagerGOC, 0xc0);

#include "MetroidPrime/Components/CCollisionAvoidanceManagerGOC.hpp"

#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/PathFinding/CCollisionAvoidance.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionAvoidanceManager.hpp"
#include "MetroidPrime/TGameObjectIterator.hpp"
#include "rstl/optional_object.hpp"

using NCollisionAvoidance::SCollisionAvoidanceAgent;

COMPONENT_CASTS_SOURCE(CCollisionAvoidanceManagerGOC, 0x536567)

COMPONENT_TYPE_SOURCE(CCollisionAvoidanceManagerGOC, 0x536567)

COMPONENT_INTERFACE_SOURCE(CCollisionAvoidanceManagerGOC, 0x536567)

void CCollisionAvoidanceManagerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CCollisionAvoidanceManagerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mBeforeThinkSlot.Disconnect();
  if (mgr.GameData()->CollisionAvoidanceManagerId() == GetUniqueId()) {
    mgr.GameData()->CollisionAvoidanceManagerId() = kInvalidUniqueId;
  }
}

CCollisionAvoidanceManagerGOC::CCollisionAvoidanceManagerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBeforeThinkSlot(*this, &CCollisionAvoidanceManagerGOC::BeforeThink) {}

CCollisionAvoidanceManagerGOC::~CCollisionAvoidanceManagerGOC() {}

void CCollisionAvoidanceManagerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  TUniqueId& id = mgr.GameData()->CollisionAvoidanceManagerId();
  if (id == kInvalidUniqueId) {
    id = GetUniqueId();
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

void CCollisionAvoidanceManagerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
  UpdateBeforeThinkHandle();
}

void CCollisionAvoidanceManagerGOC::UpdateBeforeThinkHandle() {
  mBeforeThinkSlot.SetActive(IsReallyActive() && mGatherAgents.HasCallbacks());
}

void CCollisionAvoidanceManagerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateBeforeThinkHandle();
}

rstl::single_ptr< ISlot > CCollisionAvoidanceManagerGOC::ConnectGatherCollisionAvoidanceAgents(
    const TFunctorR< void, CStateManager&, TAgents&, const NCollisionAvoidance::EOptimizationVelocityType >& callback) {
  rstl::single_ptr< ISlot > slot = mGatherAgents.Connect(callback);
  UpdateBeforeThinkHandle();
  return slot;
}

CCollisionAvoidanceManagerGOC::TAgents
CCollisionAvoidanceManagerGOC::GatherCollisionAvoidanceAgents(CStateManager& mgr) const {
  TAgents agents;
  agents.reserve(mGatherAgents.GetCallbackCount());
  mGatherAgents.Send(mgr, agents,
                     NCollisionAvoidance::EOptimizationVelocityType(
                         int(Properties< SLdrCollisionAvoidanceManager >().mOptimizationVelocityType)));
  return agents;
}

void CCollisionAvoidanceManagerGOC::BeforeThink(CStateManager& mgr, float dt) {
  if (!mGatherAgents.HasCallbacks()) {
    mBeforeThinkSlot.SetActive(false);
    return;
  }
  TAgents agents = GatherCollisionAvoidanceAgents(mgr);
  if (agents.empty()) {
    return;
  }
  for (SCollisionAvoidanceAgent& agent : agents) {
    if (agent.mAvoidance != nullptr) {
      agent.mAvoidance->ClearConstraints();
    }
  }
  ApplyConstraintsToAgentsInducedByDynamicObstacles(mgr, agents);
  ApplyConstraintsToAgentsInducedByStaticObstacles(mgr, agents);
  SortAgentConstraints(agents, EntityGOC()->GetArea()->Random());
}

void CCollisionAvoidanceManagerGOC::SortAgentConstraints(TAgents& agents, CRandom16& rand) const {
  for (SCollisionAvoidanceAgent& agent : agents) {
    if (agent.mAvoidance != nullptr) {
      agent.mAvoidance->SortConstraints(rand);
    }
  }
}

[[gnu::weak]] void
CCollisionAvoidanceManagerGOC::ApplyConstraintsToAgentsInducedByDynamicObstacles(CStateManager& mgr,
                                                                                 TAgents& agents) const {
  ApplyConstraintsToAgentsInducedByAgents(agents);
  if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
    ApplyConstraintsToAgentsInducedByEntity(mgr, agents, *player);
  }
  TGameObjectIterator< TCreatureBaseList > it(
      mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures));
  while (const CCreatureBaseGOC* const creature = it.Next()) {
    const CEntityGOC& entity = *creature->EntityGOC();
    const TUniqueId id =
        entity.GetFirstComponentByComponentType(EGOComponentType(0x444959ad)); // CCreatureCollisionAvoidanceGOC
    if (id != kInvalidUniqueId) {
      const CGameObjectComponent* const avoidance = mgr.ObjectManager().ComponentById(id);
      if (avoidance != nullptr && avoidance->IsReallyActive()) {
        continue;
      }
    }
    ApplyConstraintsToAgentsInducedByEntity(mgr, agents, entity);
  }
}

[[gnu::weak]] void
CCollisionAvoidanceManagerGOC::ApplyConstraintsToAgentsInducedByStaticObstacles(CStateManager& mgr,
                                                                                TAgents& agents) const {
  for (SCollisionAvoidanceAgent& agent : agents) {
    if (agent.mAvoidance == nullptr || agent.mSearch == nullptr || !agent.mAvoids ||
        !agent.mAvoidance->HasConstraints()) {
      continue;
    }
    if (agent.mAvoidance->ShouldUpdateStaticObstacleEdges(agent.mPosition)) {
      const SLdrCollisionAvoidanceManager& properties = Properties< SLdrCollisionAvoidanceManager >();
      agent.mAvoidance->UpdateStaticObstacleEdges(*agent.mSearch, agent.mPosition, properties.x14_, properties.x8_);
    }
    agent.mAvoidance->ApplyConstraintsForStaticObstacles(CVector2f(agent.mPosition.GetX(), agent.mPosition.GetZ()),
                                                         agent.mSearch->GetRadiusToExterior(),
                                                         Properties< SLdrCollisionAvoidanceManager >().x18_);
  }
}

[[gnu::weak]] void CCollisionAvoidanceManagerGOC::ApplyConstraintsToAgentsInducedByAgents(TAgents& agents) const {
  if (agents.size() < 2) {
    return;
  }
  const float distance = Properties< SLdrCollisionAvoidanceManager >().xc_;
  for (TAgents::iterator it = agents.begin(); it != agents.end() - 1; ++it) {
    for (TAgents::iterator other = it + 1; other != agents.end(); ++other) {
      if (!it->mAvoids && !other->mAvoids) {
        continue;
      }
      const SLdrCollisionAvoidanceManager& properties = Properties< SLdrCollisionAvoidanceManager >();
      if (__builtin_fabsf(other->mPosition.GetY() - it->mPosition.GetY()) <= properties.x8_ &&
          (other->mPosition - it->mPosition).MagSquared() <= distance * distance) {
        NCollisionAvoidance::ApplyConstraintForDynamicObstacle(*it, *other, properties.x10_,
                                                               NCollisionAvoidance::kARC_Yes);
      }
    }
  }
}

[[gnu::weak]] void
CCollisionAvoidanceManagerGOC::ApplyConstraintsToAgentsInducedByEntity(CStateManager& mgr, TAgents& agents,
                                                                       const CEntityGOC& entity) const {
  const float distance = Properties< SLdrCollisionAvoidanceManager >().xc_;
  const CVector3f& position = entity.Placement().mTranslation;
  rstl::optional_object< SCollisionAvoidanceAgent > obstacle;
  for (SCollisionAvoidanceAgent& agent : agents) {
    if (agent.mAvoidance == nullptr || !agent.mAvoids) {
      continue;
    }
    if (__builtin_fabsf(position.GetY() - agent.mPosition.GetY()) <=
            Properties< SLdrCollisionAvoidanceManager >().x8_ &&
        (position - agent.mPosition).MagSquared() <= distance * distance) {
      if (!obstacle.valid()) {
        const float radius = NCollisionAvoidance::GetCollisionAvoidanceRadiusForEntity(mgr, entity);
        const CVector3f velocity = NCollisionAvoidance::CalculateOptimizationVelocityForEntity(
            mgr, entity,
            NCollisionAvoidance::EOptimizationVelocityType(
                int(Properties< SLdrCollisionAvoidanceManager >().mOptimizationVelocityType)));
        obstacle = SCollisionAvoidanceAgent(nullptr, nullptr, radius, 0.f, position, velocity, 0.f, false);
      }
      NCollisionAvoidance::ApplyConstraintForDynamicObstacle(
          agent, *obstacle, Properties< SLdrCollisionAvoidanceManager >().x10_, NCollisionAvoidance::kARC_No);
    }
  }
}

COMPONENT_CONSTRUCT(CCollisionAvoidanceManagerGOC)
COMPONENT_SIZE(CCollisionAvoidanceManagerGOC)

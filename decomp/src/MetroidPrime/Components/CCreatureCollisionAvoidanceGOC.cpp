#include "MetroidPrime/Components/CCreatureCollisionAvoidanceGOC.hpp"

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureCollisionAvoidance.hpp"
#include "rstl/reserve_more.hpp"

COMPONENT_CASTS_SOURCE(CCreatureCollisionAvoidanceGOC, 0x444959ad)

COMPONENT_TYPE_SOURCE(CCreatureCollisionAvoidanceGOC, 0x444959ad)

void CCreatureCollisionAvoidanceGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCreatureCollisionAvoidanceGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mGatherSlot.reset();
}

CCreatureCollisionAvoidanceGOC::CCreatureCollisionAvoidanceGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(this, &CCreatureCollisionAvoidanceGOC::Think)
, mCanApply(false)
, mRandomOffsetOutdated(false)
, mAnimationControllerId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId) {}

void CCreatureCollisionAvoidanceGOC::Think(CStateManager& mgr, float dt) {
  if (mRandomOffsetOutdated) {
    UpdateRandomOffset(mgr);
    mRandomOffsetOutdated = false;
    mThinkSlot.SetActive(false);
  }
}

CCreatureCollisionAvoidanceGOC::~CCreatureCollisionAvoidanceGOC() {}

void CCreatureCollisionAvoidanceGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  CacheOptionalComponents();
  ConnectFunctors(mgr);
  UpdateRandomOffset(mgr);
}

void CCreatureCollisionAvoidanceGOC::CacheOptionalComponents() {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mPathFindId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_PathFind));
}

void CCreatureCollisionAvoidanceGOC::ConnectFunctors(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureCollisionAvoidanceGOC::Reset});
  }
}

void CCreatureCollisionAvoidanceGOC::UpdateRandomOffset(CStateManager& mgr) {
  mAvoidance.UpdateRandomOffset(EntityGOC()->GetArea()->Random(),
                                AsReal(Properties< SLdrCreatureCollisionAvoidance >().xc_));
}

void CCreatureCollisionAvoidanceGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkHandle();
  CCollisionAvoidanceManagerGOC* const manager =
      const_cast< CCollisionAvoidanceManagerGOC* >(CCollisionAvoidanceManagerGOC::CastToConstPtr(
          mgr.GetObjectManager().GetComponentById(mgr.GameData()->CollisionAvoidanceManagerId())));
  if (manager != nullptr) {
    mGatherSlot = manager->ConnectGatherCollisionAvoidanceAgents(
        {this, &CCreatureCollisionAvoidanceGOC::OnGatherCollisionAvoidanceAgents});
  }
}

void CCreatureCollisionAvoidanceGOC::UpdateThinkHandle() {
  mThinkSlot.SetActive(IsReallyActive() && mRandomOffsetOutdated);
}

void CCreatureCollisionAvoidanceGOC::OnGatherCollisionAvoidanceAgents(
    CStateManager& mgr, rstl::vector< NCollisionAvoidance::SCollisionAvoidanceAgent >& agents,
    const NCollisionAvoidance::EOptimizationVelocityType type) {
  if (!IsReallyActive()) {
    return;
  }
  const CEntityGOC& entity = *EntityGOC();
  UpdateCanApplyCollisionAvoidance(mgr);
  const CPathFindGOC* const pathFind = GetPathFindGOC(mgr);
  CPathFindSearch* const search = pathFind != nullptr ? pathFind->GetSearch() : nullptr;
  const float radius = NCollisionAvoidance::GetCollisionAvoidanceRadiusForEntity(mgr, entity);
  const CVector3f position = entity.Placement().mTranslation;
  const CVector3f velocity = NCollisionAvoidance::CalculateOptimizationVelocityForEntity(mgr, entity, type);
  const float share = mCanApply ? 0.5f : 0.f;
  rstl::reserve_more(agents, 1);
  agents.push_back(NCollisionAvoidance::SCollisionAvoidanceAgent(&mAvoidance, search, radius,
                                                                 Properties< SLdrCreatureCollisionAvoidance >().x8_,
                                                                 position, velocity, share, mCanApply));
}

void CCreatureCollisionAvoidanceGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateThinkHandle();
}

void CCreatureCollisionAvoidanceGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mAvoidance.Reset();
  mCanApply = false;
}

void CCreatureCollisionAvoidanceGOC::ConnectAllowCollisionAvoidance(const TAllowCollisionAvoidanceCallback& callback) {
  rstl::reserve_more(mAllowCallbacks, 1);
  mAllowCallbacks.push_back(callback);
}

rstl::optional_object< CVector2f >
CCreatureCollisionAvoidanceGOC::CalculateCollisionAvoidanceVelocity(const CStateManager& mgr, const CVector2f& velocity,
                                                                    float maxSpeed) const {
  rstl::optional_object< CVector2f > result =
      mCanApply
          ? mAvoidance.CalculateOptimalVelocity(velocity, maxSpeed, Properties< SLdrCreatureCollisionAvoidance >().x11_)
          : rstl::optional_object< CVector2f >();
  if (!result.valid()) {
    return result;
  }
  if (!Properties< SLdrCreatureCollisionAvoidance >().x10_) {
    if (const CAnimationControllerGOC* const animation = GetAnimationControllerGOC(mgr)) {
      const float minSpeed = animation->GetProxy()->GetController().GetLocomotionState().GetTimeScaledInfo().mMinSpeed;
      const float squared = minSpeed * minSpeed;
      if (!(__builtin_fabsf(minSpeed) < 1e-5f) && velocity.MagSquared() >= squared && result->MagSquared() < squared) {
        const CVector2f& direction = result->IsNormalizable() ? *result : velocity;
        result = direction.AsNormalized() * minSpeed;
      }
    }
  }
  return result;
}

const CAnimationControllerGOC*
CCreatureCollisionAvoidanceGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

void CCreatureCollisionAvoidanceGOC::UpdateCanApplyCollisionAvoidance(const CStateManager& mgr) {
  bool can = true;
  for (const TAllowCollisionAvoidanceCallback& callback : mAllowCallbacks) {
    if (!callback(mgr)) {
      can = false;
      break;
    }
  }
  mCanApply = can;
}

const CPathFindGOC* CCreatureCollisionAvoidanceGOC::GetPathFindGOC(const CStateManager& mgr) const {
  return CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId));
}

COMPONENT_CONSTRUCT(CCreatureCollisionAvoidanceGOC)
COMPONENT_SIZE(CCreatureCollisionAvoidanceGOC)

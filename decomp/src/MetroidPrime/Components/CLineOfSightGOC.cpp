#include "MetroidPrime/Components/CLineOfSightGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NCover.hpp"
#include "MetroidPrime/NCreatureConditionUtils.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLineOfSight.hpp"

static constexpr float skMostAge = 0.3f; // the names are guesses
static const EAITaskType skTaskType = EAITaskType(2);

COMPONENT_CASTS_SOURCE(CLineOfSightGOC, 0xb1a9eced)

COMPONENT_TYPE_SOURCE(CLineOfSightGOC, 0xb1a9eced)

COMPONENT_INTERFACE_SOURCE(CLineOfSightGOC, 0xb1a9eced)

void CLineOfSightGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CLineOfSightGOC::CLineOfSightGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CLineOfSightGOC::Think)
, mCondition(ICreatureCondition::BuildFromScriptData(
      InterfaceOf< SLdrICreatureCondition >(Properties< SLdrLineOfSight >().x8_)))
, mTargets(TTargetAllocator(mTargetMemory))
, mTime(0.f)
, mNodeId(-1) {}

CLineOfSightGOC::~CLineOfSightGOC() {}

void CLineOfSightGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), 0x7db10f4c)) {
    reset->ConnectReset({this, &CLineOfSightGOC::Reset});
  }
  if (!Properties< SLdrLineOfSight >().x18_.empty()) {
    if (const CChar* const character = NEntityUtils::GetCharacterFromEntity(mgr, *EntityGOC())) {
      mNodeId = character->GetNodeId(Properties< SLdrLineOfSight >().x18_, NAnim::EAttrSpace(3));
    }
  }
}

void CLineOfSightGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (mCondition.get() != nullptr) {
    mCondition->Initialize(mgr, *EntityGOC());
  }
}

void CLineOfSightGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mTargets.clear();
  CancelLineOfSightRequest(mgr);
}

NGeneration::EResetResult CLineOfSightGOC::ResetForGeneration(CStateManager& mgr,
                                                              const NGeneration::SGenerateOptions& options) {
  if (mCondition.get() != nullptr) {
    mCondition->Initialize(mgr, *EntityGOC());
  }
  mTargets.clear();
  CancelLineOfSightRequest(mgr);
  return NGeneration::EResetResult(0);
}

bool CLineOfSightGOC::ShouldThink() const {
  return IsReallyActive() && !mGatherFunctors.empty();
}

void CLineOfSightGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(ShouldThink());
}

void CLineOfSightGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(ShouldThink());
  if (!IsReallyActive()) {
    CancelLineOfSightRequest(mgr);
  }
}

void CLineOfSightGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  CancelLineOfSightRequest(mgr);
}

void CLineOfSightGOC::CancelLineOfSightRequest(CStateManager& mgr) {
  if (mRequest.valid()) {
    mgr.GameInstanceState()->AITaskMgr(mgr).CancelRequest(*mRequest);
  }
  mRequest.clear();
}

void CLineOfSightGOC::Think(CStateManager& mgr, float dt) {
  if (mGatherFunctors.empty()) {
    mTargets.clear();
    mThinkSlot.SetActive(ShouldThink());
    return;
  }
  mTime += dt;
  TryUpdateHasLineOfSight(mgr, kAITS_Later);
}

void CLineOfSightGOC::TryUpdateHasLineOfSight(CStateManager& mgr, EAITaskScheduling scheduling) {
  if (!mRequest.valid() || mRequest->IsExpired(mgr)) {
    const float longest = scheduling == kAITS_Later ? 0.2f : 0.1f;
    const float shortest = scheduling == kAITS_Later ? 0.1f : 0.f;
    mRequest = mgr.GameInstanceState()->AITaskMgr(mgr).RequestTimeRange(EntityGOC()->GetUniqueId(), mgr, skTaskType,
                                                                        shortest, longest);
  }
  if (!mRequest.valid() || !mRequest->TryExecute(mgr)) {
    return;
  }
  const float time = scheduling == kAITS_Soon ? CGameArchitectureSupport::GetSimulationTimeStep() : mTime;
  for (TTargets::iterator it = mTargets.begin(); it != mTargets.end();) {
    it->second.mAge += time;
    const bool old = it->second.mAge > skMostAge;
    const TTargets::iterator at = it;
    ++it;
    if (old) {
      mTargets.erase(at);
    }
  }
  if (!mGatherFunctors.empty()) {
    rstl::growable_reserved_vector< TUniqueId, 32 > targets;
    mGatherFunctors.back()(mgr, targets);
    for (rstl::growable_reserved_vector< TUniqueId, 32 >::iterator it = targets.begin(); it != targets.end(); ++it) {
      UpdateLineOfSightForTarget(mgr, *it, time);
    }
  }
  mTime = 0.f;
}

void CLineOfSightGOC::UpdateLineOfSightForTarget(CStateManager& mgr, TUniqueId target, float time) {
  const bool visible = CalculateHasLineOfSightForTarget(mgr, target);
  if (mTargets.size() == kMaxTargets) {
    TTargets::iterator oldest = mTargets.begin();
    for (TTargets::iterator it = mTargets.begin(); it != mTargets.end(); ++it) {
      if (it->second.mAge > oldest->second.mAge) {
        oldest = it;
      }
    }
    mTargets.erase(oldest);
  }
  SLoSTargetInfo& info = mTargets[target];
  if (visible) {
    info.mTimeWith += time;
    info.mTimeWithout = 0.f;
  } else {
    info.mTimeWith = 0.f;
    info.mTimeWithout += time;
  }
  info.mAge = 0.f;
}

bool CLineOfSightGOC::CalculateHasLineOfSightForTarget(CStateManager& mgr, TUniqueId target) const {
  if (!mCalculateFunctors.empty()) {
    return mCalculateFunctors.back()(mgr, target);
  }
  if (mCondition.get() != nullptr) {
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(target);
    if (component != nullptr && component->GetEntityGOC() != nullptr) {
      return CalculateHasLineOfSightForTarget(mgr, *component->GetEntityGOC(), rstl::optional_object< CTransform4f >());
    }
  }
  return true;
}

bool CLineOfSightGOC::CalculateHasLineOfSightForTarget(const CStateManager& mgr, const CEntityGOC& target,
                                                       rstl::optional_object< CTransform4f > from) const {
  if (!from.valid()) {
    if (mNodeId != -1) {
      if (const CChar* const character = NEntityUtils::GetCharacterFromEntity(mgr, *GetEntityGOC())) {
        from = character->GetTransform(mNodeId);
      }
    }
    if (!from.valid()) {
      CTransform4f xf = GetEntityGOC()->Placement().mTransform;
      xf.SetTranslation(GetEntityGOC()->Placement().mTransform * Properties< SLdrLineOfSight >().x30_);
      from = xf;
    }
  }
  if (NCreatureConditionUtils::CheckCreatureCondition(mgr, *mCondition, *GetEntityGOC(), &target, from,
                                                      rstl::optional_object< CTransform4f >())) {
    return true;
  }
  // Behind cover, but it will come out to fire.
  const rstl::optional_object< CTransform4f > firing = NCover::GetFiringFromCoverTransformForEntity(mgr, target);
  if (!firing.valid()) {
    return false;
  }
  CTransform4f xf = target.Placement().mTransform;
  xf.SetTranslation(firing->GetTranslation() + CVector3f(0.f, 0.4f, 0.f));
  return NCreatureConditionUtils::CheckCreatureCondition(mgr, *mCondition, *GetEntityGOC(), &target, from,
                                                         rstl::optional_object< CTransform4f >(xf));
}

CVector3f CLineOfSightGOC::GetLineOfSightOriginLocalOffset(const CStateManager& mgr) const {
  if (mNodeId != -1) {
    if (const CChar* const character = NEntityUtils::GetCharacterFromEntity(mgr, *GetEntityGOC())) {
      const CEntityGOC* const entity = GetEntityGOC();
      const CTransform4f node = character->GetTransform(mNodeId);
      const CTransform4f& xf = entity->Placement().mTransform;
      return xf.TransposeRotate(node.GetTranslation() - xf.GetTranslation());
    }
  }
  return Properties< SLdrLineOfSight >().x30_;
}

float CLineOfSightGOC::GetTimeWithLineOfSight(TUniqueId id) const {
  const TTargets::const_iterator it = mTargets.find(id);
  return it != mTargets.end() ? it->second.mTimeWith : 0.f;
}

float CLineOfSightGOC::GetTimeWithoutLineOfSight(TUniqueId id) const {
  const TTargets::const_iterator it = mTargets.find(id);
  return it != mTargets.end() ? it->second.mTimeWithout : 0.f;
}

void CLineOfSightGOC::PushGatherCheckedTargetsFunctor(
    const TFunctorR< void, const CStateManager&, rstl::growable_reserved_vector< TUniqueId, 32 >& >& functor) {
  mGatherFunctors.reserve_by_double_for_push_back_if_overflowed();
  mGatherFunctors.push_back(functor);
  mTime = 0.f;
  mThinkSlot.SetActive(ShouldThink());
}

void CLineOfSightGOC::PopGatherCheckedTargetsFunctor(
    const TFunctorR< void, const CStateManager&, rstl::growable_reserved_vector< TUniqueId, 32 >& >& functor) {
  mGatherFunctors.pop_back();
}

void CLineOfSightGOC::PushCustomCalculateLineOfSightFunctor(
    const TFunctorR< const bool, const CStateManager&, const TUniqueId >& functor) {
  mCalculateFunctors.reserve_by_double_for_push_back_if_overflowed();
  mCalculateFunctors.push_back(functor);
}

void CLineOfSightGOC::PopCustomCalculateLineOfSightFunctor(
    const TFunctorR< const bool, const CStateManager&, const TUniqueId >& functor) {
  mCalculateFunctors.pop_back();
}

COMPONENT_CONSTRUCT(CLineOfSightGOC)
COMPONENT_SIZE(CLineOfSightGOC)

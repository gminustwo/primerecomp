#include "MetroidPrime/Components/CAIPostOwnerGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/Components/IAIPostGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NGeneration.hpp"

// Null for a component of another kind.
static inline IAIPostGOC* AsAIPost(CGameObjectComponent* component) {
  return component != nullptr && component->GetInterfaceType() == EComponentInterfaceType(0xe5f0b0fd)
             ? static_cast< IAIPostGOC* >(component)
             : nullptr;
}

COMPONENT_CASTS_SOURCE(CAIPostOwnerGOC, 0x71a1c997)

COMPONENT_TYPE_SOURCE(CAIPostOwnerGOC, 0x71a1c997)

COMPONENT_INTERFACE_SOURCE(CAIPostOwnerGOC, 0x71a1c997)

void CAIPostOwnerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CAIPostOwnerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  SetOwnedAIPost(mgr, kInvalidUniqueId, kEPCS_No);
}

CAIPostOwnerGOC::CAIPostOwnerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mOwnedAIPostId(kInvalidUniqueId)
, mPreviousOwnedAIPostId(kInvalidUniqueId) {}

CAIPostOwnerGOC::~CAIPostOwnerGOC() {}

void CAIPostOwnerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  ConnectCreatureFunctors(mgr);
}

void CAIPostOwnerGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CAIPostOwnerGOC::Reset});
  }
}

void CAIPostOwnerGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  SetOwnedAIPost(mgr, kInvalidUniqueId, kEPCS_Yes);
  mPreviousOwnedAIPostId = kInvalidUniqueId;
}

void CAIPostOwnerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    SetOwnedAIPost(mgr, kInvalidUniqueId, kEPCS_Yes);
  }
}

void CAIPostOwnerGOC::ReleasePostInternal(CStateManager& mgr, EEmitPostChangedSignal emit) {
  SetOwnedAIPost(mgr, kInvalidUniqueId, emit);
}

NGeneration::EResetResult CAIPostOwnerGOC::ResetForGeneration(CStateManager& mgr,
                                                              const NGeneration::SGenerateOptions& options) {
  SetOwnedAIPost(mgr, kInvalidUniqueId, kEPCS_Yes);
  mPreviousOwnedAIPostId = kInvalidUniqueId;
  return NGeneration::EResetResult(0);
}

const IAIPostGOC* CAIPostOwnerGOC::GetOwnedAIPost(const CStateManager& mgr) const {
  return AsAIPost(const_cast< CGameObjectComponent* >(mgr.GetObjectManager().GetComponentById(mOwnedAIPostId)));
}

const IAIPostGOC* CAIPostOwnerGOC::GetPreviousOwnedAIPost(const CStateManager& mgr) const {
  return AsAIPost(const_cast< CGameObjectComponent* >(mgr.GetObjectManager().GetComponentById(mPreviousOwnedAIPostId)));
}

bool CAIPostOwnerGOC::TryReservePost(CStateManager& mgr, IAIPostGOC& post) {
  if (post.TryReserve(mgr, *EntityGOC())) {
    SetOwnedAIPost(mgr, post.GetUniqueId(), kEPCS_Yes);
    return true;
  }
  return false;
}

void CAIPostOwnerGOC::SetOwnedAIPost(CStateManager& mgr, const TUniqueId id, EEmitPostChangedSignal emit) {
  if (mOwnedAIPostId == id) {
    return;
  }
  if (IAIPostGOC* const post = const_cast< IAIPostGOC* >(GetOwnedAIPost(mgr))) {
    post->Release(GetEntityUniqueId());
  }
  if (mOwnedAIPostId != kInvalidUniqueId) {
    mPreviousOwnedAIPostId = mOwnedAIPostId;
  }
  mOwnedAIPostId = id;
  if (emit == kEPCS_Yes) {
    mAIPostChanged.Send(mgr, id);
  }
}

void CAIPostOwnerGOC::ReleasePost(CStateManager& mgr) {
  SetOwnedAIPost(mgr, kInvalidUniqueId, kEPCS_Yes);
}

rstl::single_ptr< ISlot >
CAIPostOwnerGOC::ConnectAIPostChanged(const TFunctorR< void, CStateManager&, const TUniqueId >& callback) {
  return mAIPostChanged.Connect(callback);
}

COMPONENT_CONSTRUCT(CAIPostOwnerGOC)
COMPONENT_SIZE(CAIPostOwnerGOC)

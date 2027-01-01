#include "MetroidPrime/Components/CCreatureGrabTargetGOC.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/CStringCRC32.hpp"
#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCharacterPrimitivesGOC.hpp"
#include "MetroidPrime/Components/CObjectFollowGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CTouchSetGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureGrabTarget.hpp"

// The names of these are guesses.
static const NScriptMsg::EScriptEvent skSE_Grabbed = {0x5cdbc6a};
static const NScriptMsg::EScriptEvent skSE_Released = {0x528a4f0a};
static const NScriptMsg::EScriptEvent skSE_GrabbedProjectile = {0x77be55e9};
static const NScriptMsg::EScriptEvent skSE_ReleasedProjectile = {0x194f18e3};
static const NScriptMsg::EScriptLink skObjectFollow = {0x7d89477c};

static const int kUE_ReleaseGrabbedObject = 0x4e39;

COMPONENT_CASTS_SOURCE(CCreatureGrabTargetGOC, 0xf33fd0c8)

CCreatureGrabTargetGOC::CCreatureGrabTargetGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mCharacterPrimitivesId(kInvalidUniqueId)
, mAnimationControllerId(kInvalidUniqueId)
, mGrabbedId(kInvalidUniqueId)
, mObjectFollowId(kInvalidUniqueId)
, mGrabbedProjectile(false) {}

COMPONENT_TYPE_SOURCE(CCreatureGrabTargetGOC, 0xf33fd0c8)

void CCreatureGrabTargetGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x672c77f4:
    OnAction_ReleaseGrabbedObject(mgr, msg);
    break;
  }
}

void CCreatureGrabTargetGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mTouchSlot.reset();
}

void CCreatureGrabTargetGOC::OnAction_ReleaseGrabbedObject(CStateManager& mgr, const CScriptMsg& msg) {
  ReleaseGrabbedObject(mgr);
}

CCreatureGrabTargetGOC::~CCreatureGrabTargetGOC() {}

void CCreatureGrabTargetGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureGrabTargetGOC::Reset});
  }
  AddAnimationUserEventHandlers(mgr);
}

bool CCreatureGrabTargetGOC::CacheRequiredComponents(const CStateManager& mgr) {
  mCharacterPrimitivesId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CharacterPrimitives));
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  return mCharacterPrimitivesId != kInvalidUniqueId && mAnimationControllerId != kInvalidUniqueId;
}

void CCreatureGrabTargetGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  Reset(mgr);
}

void CCreatureGrabTargetGOC::Reset(CStateManager& mgr) {
  ReleaseGrabbedObject(mgr);
  ConnectToTouch(mgr);
  FindLinkedObjectFollow(mgr);
}

void CCreatureGrabTargetGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  const_cast< CAnimationControllerGOC* >(GetAnimationControllerGOC(mgr))
      ->UserEventRouter()
      .AddHandler(kUE_ReleaseGrabbedObject, {this, &CCreatureGrabTargetGOC::ReleaseGrabbedObject});
}

void CCreatureGrabTargetGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  ConnectToTouch(mgr);
}

void CCreatureGrabTargetGOC::ConnectToTouch(CStateManager& mgr) {
  if (mTouchSlot.get() != nullptr) {
    mTouchSlot->Clear();
  }
  CCharacterPrimitivesGOC& primitives = const_cast< CCharacterPrimitivesGOC& >(*GetCharacterPrimitivesGOC(mgr));
  const uchar set = primitives.GetPrimitiveSetIdByName(
      CStringCRC32::CreateFromString(Properties< SLdrCreatureGrabTarget >().x70_.c_str()));
  if (ITouchableGOC* const touch = primitives.PrimitiveSetTouchGOC(set)) {
    mTouchSlot = touch->ConnectTouchCallback({this, &CCreatureGrabTargetGOC::OnTouch});
  }
}

void CCreatureGrabTargetGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  FindLinkedObjectFollow(mgr);
}

void CCreatureGrabTargetGOC::FindLinkedObjectFollow(CStateManager& mgr) {
  const TUniqueId id = FindLinkedObject(mgr.GetObjectManager(), skObjectFollow);
  if (id != kInvalidUniqueId) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
    if (component != nullptr && component->EntityGOC() != nullptr) {
      mObjectFollowId = component->EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_ObjectFollow));
    }
  }
}

void CCreatureGrabTargetGOC::ReleaseGrabbedObject(CStateManager& mgr, const CAnimUserNotify& notify) {
  ReleaseGrabbedObject(mgr);
}

void CCreatureGrabTargetGOC::ReleaseGrabbedObject(CStateManager& mgr) {
  if (mGrabbedId == kInvalidUniqueId) {
    return;
  }
  mGrabbedId = kInvalidUniqueId;
  if (mGrabbedProjectile) {
    if (CObjectFollowGOC* const follow =
            CObjectFollowGOC::CastToPtr(mgr.ObjectManager().ComponentById(mObjectFollowId))) {
      follow->RemoveDynamicFollower(mgr, mGrabbedId); // the invalid id by now, in the game as well
    }
  }
  QueueScriptMsgs(mGrabbedProjectile ? skSE_ReleasedProjectile : skSE_Released, mgr);
  mGrabbedProjectile = false;
}

void CCreatureGrabTargetGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mGrabbedId = kInvalidUniqueId;
  mGrabbedProjectile = false;
}

void CCreatureGrabTargetGOC::GrabObject(CStateManager& mgr, TUniqueId id, EGrabbedProjectile projectile) {
  if (mGrabbedId != kInvalidUniqueId) {
    return;
  }
  mGrabbedId = id;
  mGrabbedProjectile = projectile == kGP_Yes;
  if (mGrabbedProjectile) {
    if (CObjectFollowGOC* const follow =
            CObjectFollowGOC::CastToPtr(mgr.ObjectManager().ComponentById(mObjectFollowId))) {
      follow->AddDynamicFollower(mgr, mGrabbedId);
    }
  }
  QueueScriptMsgs(mGrabbedProjectile ? skSE_GrabbedProjectile : skSE_Grabbed, mgr);
}

void CCreatureGrabTargetGOC::OnTouch(CStateManager& mgr, ITouchableGOC& own, ITouchableGOC& other) {
  if (mGrabbedId != kInvalidUniqueId) {
    return;
  }
  const TUniqueId id = other.GetEntityUniqueId();
  if (NGOCUtils::IsPlayer(id, mgr)) {
    GrabObject(mgr, id, kGP_No);
  } else if (other.HasFilter(Properties< SLdrCreatureGrabTarget >().x8_)) {
    GrabObject(mgr, id, kGP_Yes);
  }
}

const CCharacterPrimitivesGOC* CCreatureGrabTargetGOC::GetCharacterPrimitivesGOC(const CStateManager& mgr) const {
  return CCharacterPrimitivesGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCharacterPrimitivesId));
}

const CAnimationControllerGOC* CCreatureGrabTargetGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

const CObjectFollowGOC* CCreatureGrabTargetGOC::GetLinkedObjectFollowGOC(const CStateManager& mgr) const {
  return CObjectFollowGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mObjectFollowId));
}

COMPONENT_CONSTRUCT(CCreatureGrabTargetGOC)
COMPONENT_SIZE(CCreatureGrabTargetGOC)

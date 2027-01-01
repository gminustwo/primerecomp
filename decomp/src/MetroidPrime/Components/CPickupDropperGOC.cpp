#include "MetroidPrime/Components/CPickupDropperGOC.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CPickupManagerGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPickupDropper.hpp"

enum { kPDE_Dead = 0, kPDE_Dying = 1 }; // the names are guesses

COMPONENT_CASTS_SOURCE(CPickupDropperGOC, 0x720a3ac5)

COMPONENT_TYPE_SOURCE(CPickupDropperGOC, 0x720a3ac5)

COMPONENT_INTERFACE_SOURCE(CPickupDropperGOC, 0x720a3ac5)

void CPickupDropperGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x34f913ae:
    OnAction_ChangeTossState(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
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
  case 0x4e4acb44:
    OnAction_DEPRECATEDRequestPickup(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0x9bf6b141:
    OnAction_RequestPickupWithSelector(mgr, msg);
    break;
  case 0xd759f9a8:
    OnAction_QueuePickup(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  }
}

void CPickupDropperGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CPickupDropperGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CPickupDropperGOC::CPickupDropperGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mQueueFrame(0)
, mTossState(Properties< SLdrPickupDropper >().x28_) {
  rstl::auto_ptr< IPickupSelector > selector = IPickupSelector::BuildFromScriptData(
      InterfaceOf< SLdrIPickupSelector >(Properties< SLdrPickupDropper >().x18_));
  mSelector.reset(selector.owns() ? selector.release() : nullptr);
}

CPickupDropperGOC::~CPickupDropperGOC() {}

void CPickupDropperGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (CCreatureHealthGOC* const health = FindComponent< CCreatureHealthGOC >(mgr, *EntityGOC(), 0x81519976)) {
    switch (int(Properties< SLdrPickupDropper >().mPickupDropEvent)) {
    case kPDE_Dying:
      health->ConnectDying(TFunctorR< void, CStateManager& >(this, &CPickupDropperGOC::HandleOwnerDying));
      break;
    case kPDE_Dead:
      health->ConnectDead(TFunctorR< void, CStateManager& >(this, &CPickupDropperGOC::HandleOwnerDead));
      break;
    }
  }
  if (mSelector.get() != nullptr) {
    mSelector->Initialize(mgr, *EntityGOC());
  }
  AddAnimationUserEventHandlers(mgr);
}

void CPickupDropperGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  if (CAnimationControllerGOC* const controller =
          FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), 0xbca078f7)) {
    controller->UserEventRouter().AddHandler(20086, TFunctorR< void, CStateManager&, const CAnimUserNotify& >(
                                                        this, &CPickupDropperGOC::HandleAcquirePickups));
  }
}

NGeneration::EResetResult CPickupDropperGOC::ResetForGeneration(CStateManager& mgr,
                                                                const NGeneration::SGenerateOptions& options) {
  mQueue.clear();
  mQueueFrame = 0;
  mTossState = Properties< SLdrPickupDropper >().x28_;
  return NGeneration::EResetResult(0);
}

void CPickupDropperGOC::OnAction_DEPRECATEDRequestPickup(CStateManager& mgr, const CScriptMsg& msg,
                                                         const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    CTransform4f xf = EntityGOC()->Placement().mTransform;
    if (Properties< SLdrPickupDropper >().x30_ && msg.GetOriginator().mTransform.valid()) {
      xf = *msg.GetOriginator().mTransform;
    }
    RequestPickup(mgr, xf, payload.mValue);
  }
}

void CPickupDropperGOC::OnAction_RequestPickupWithSelector(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    CTransform4f xf = EntityGOC()->Placement().mTransform;
    if (Properties< SLdrPickupDropper >().x30_ && msg.GetOriginator().mTransform.valid()) {
      xf = *msg.GetOriginator().mTransform;
    }
    RequestPickup(mgr, xf, CDataEnumValue::Invalid());
  }
}

void CPickupDropperGOC::OnAction_ChangeTossState(CStateManager& mgr, const CScriptMsg& msg,
                                                 const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    mTossState = payload.mValue;
  }
}

void CPickupDropperGOC::OnAction_QueuePickup(CStateManager& mgr, const CScriptMsg& msg,
                                             const SLdrDataEnumValueActionPayload& payload) {
  if (!IsReallyActive()) {
    return;
  }
  if (ShouldOverwriteQueue(mgr)) {
    mQueueFrame = mgr.GetFrameCount();
    if (Properties< SLdrPickupDropper >().x31_) {
      DropQueuedPickups(mgr);
    } else {
      mQueue.clear();
    }
  }
  mQueue.push_back(rstl::pair< CDataEnumValue, TUniqueId >(
      payload.mValue, Properties< SLdrPickupDropper >().x30_ ? msg.GetOriginator().mId : kInvalidUniqueId));
}

void CPickupDropperGOC::HandleOwnerDead(CStateManager& mgr) {
  if (Properties< SLdrPickupDropper >().x32_) {
    DropQueuedPickups(mgr);
  } else {
    RequestPickup(mgr, EntityGOC()->Placement().mTransform, CDataEnumValue::Invalid());
  }
}

void CPickupDropperGOC::HandleOwnerDying(CStateManager& mgr) {
  RequestPickup(mgr, EntityGOC()->Placement().mTransform, CDataEnumValue::Invalid());
}

void CPickupDropperGOC::HandleAcquirePickups(CStateManager& mgr, const CAnimUserNotify& notify) {
  DropQueuedPickups(mgr);
}

void CPickupDropperGOC::RequestPickup(CStateManager& mgr, const CTransform4f& xf, const CDataEnumValue& pickup) {
  if (CPickupManagerGOC* const manager = CPickupManagerGOC::spActiveInstance) {
    const SLdrPickupDropper& properties = Properties< SLdrPickupDropper >();
    const CVector3f offset = properties.x33_ ? xf.Rotate(properties.x8_) : properties.x8_;
    CDataEnumValue chosen = pickup;
    if (pickup == CDataEnumValue::Invalid()) {
      chosen = mSelector.get() != nullptr ? mSelector->SelectPickup(mgr, *EntityGOC()) : CDataEnumValue::Invalid();
    }
    manager->DropPickup(mgr, xf.AsTranslated(offset), chosen, mTossState);
  }
}

bool CPickupDropperGOC::ShouldOverwriteQueue(const CStateManager& mgr) {
  return !mQueue.empty() && (mQueue.size() == mQueue.capacity() || uint(mgr.GetFrameCount()) > mQueueFrame + 5);
}

void CPickupDropperGOC::DropQueuedPickups(CStateManager& mgr) {
  if (mQueue.empty()) {
    return;
  }
  if (CPickupManagerGOC* const manager = CPickupManagerGOC::spActiveInstance) {
    for (const rstl::pair< CDataEnumValue, TUniqueId >& queued : mQueue) {
      CTransform4f xf = EntityGOC()->Placement().mTransform;
      const SLdrPickupDropper& properties = Properties< SLdrPickupDropper >();
      if (properties.x30_) {
        if (const CGameObjectComponent* const from = mgr.GetObjectManager().GetComponentById(queued.second)) {
          xf = from->EntityGOC()->Placement().mTransform;
        }
      }
      manager->DropPickup(mgr, xf.AsTranslated(properties.x8_), queued.first, mTossState);
    }
    mQueue.clear();
  }
}

COMPONENT_CONSTRUCT(CPickupDropperGOC)
COMPONENT_SIZE(CPickupDropperGOC)

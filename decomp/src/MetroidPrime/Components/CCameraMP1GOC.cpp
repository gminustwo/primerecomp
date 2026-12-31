#include "MetroidPrime/Components/CCameraMP1GOC.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Components/CSpawnPointMP1GOC.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRoomResourceLinkData.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

static const NScriptMsg::EScriptLink skSafeSpawnLink = {0x4daa1259}; // the name is a guess

COMPONENT_CASTS_SOURCE(CCameraMP1GOC, 0x2eaec98)

CCameraMP1GOC::CCameraMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CCameraMP1GOC::~CCameraMP1GOC() {}

COMPONENT_TYPE_SOURCE(CCameraMP1GOC, 0x2eaec98)

void CCameraMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x6f3719d9:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x806893d5:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xcc954081:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

void CCameraMP1GOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

NScriptMsg::EScriptAction CCameraMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xcc954081};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x806893d5};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x6f3719d9};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CCameraMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x6f3719d9:
    return kSM_ToggleActive;
  case 0x806893d5:
    return kSM_Deactivate;
  case 0xcc954081:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CCameraMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x3e5622};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x25062713};
  case kSS_CameraPath:
    return NScriptMsg::EScriptEvent{0xb7e4f018};
  case kSS_CameraTarget:
    return NScriptMsg::EScriptEvent{0x7b828825};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CCameraMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x3e5622:
    return kSS_Active;
  case 0x25062713:
    return kSS_Inactive;
  case 0x7b828825:
    return kSS_CameraTarget;
  case 0xb7e4f018:
    return kSS_CameraPath;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CCameraMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_CameraPath:
  case kSS_CameraTarget:
    return true;
  default:
    return false;
  }
}

void CCameraMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CCameraMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrCameraMP1& properties = Properties< SLdrCameraMP1 >();
  const uint flags = uint(properties.x18_) | uint(properties.x19_) << 1 | uint(properties.x1a_) << 2 |
                     uint(properties.x1d_) << 3 | uint(properties.x1e_) << 4 | uint(properties.x1c_) << 5 |
                     uint(properties.x1b_) << 6 | uint(properties.x1f_) << 7 | uint(properties.x21_) << 8 |
                     uint(properties.x20_) << 9;
  const float hfov = properties.mFov;
  CCameraManagerMP1* const cameras = GameLogicMP1(mgr).GetCameraManager();
  const float aspect = CCameraManagerMP1::GetDefaultAspectRatio();
  const CEntityInfoMP1 entityInfo(this, kST_Camera);
  const float fov = cameras->ConvertMP1HorizontalFovToRS14VerticalFov(hfov, CCameraManagerMP1::kFT_Default);
  const float nearz = cameras->GetDefaultNearClipDistance();
  const float farz = cameras->GetDefaultFarClipDistance();
  mEntity.emplace(entityInfo, EntityGOC()->Placement().mTransform, properties.mShotDuration, fov, nearz, farz,
                  properties.mNearPlane, properties.mFarPlane, aspect, flags,
                  TFunctorR< void, CStateManager& >(this, &CCameraMP1GOC::TryHandleSafeSpawnForCinematics),
                  properties.x22_);
}

// The player may be in another area when a cutscene ends: they go to a spawn point that belongs to the area they are in.
void CCameraMP1GOC::TryHandleSafeSpawnForCinematics(CStateManager& mgr) {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  if (!HasLinkedObject(objects, skSafeSpawnLink)) {
    return;
  }
  const TAreaId playerArea = GameLogicMP1(mgr).GetPlayer()->GetAreaId();
  if (playerArea == mEntity->GetAreaId()) {
    return;
  }
  const CGameArea* const area = mgr.AreaManager()->GetArea(playerArea).get();
  CScriptSpawnPointMP1* first = nullptr;
  CScriptSpawnPointMP1* found = nullptr;
  {
    NGOCIter::TRangeWrapper< NGOCIter::CLinkedObjectRange > range =
        LinkedObjectRangeWithData(objects, skSafeSpawnLink, nullptr);
    NGOCIter::TRangeWrapper< NGOCIter::CLinkedObjectRange >::const_iterator it = range.begin();
    const NGOCIter::TRangeWrapper< NGOCIter::CLinkedObjectRange >::const_iterator end = range.end();
    for (; it != end; ++it) {
      const CGameObjectComponent* const linked = mgr.ObjectManager().ComponentById(*it->mId);
      if (linked == nullptr || linked->EntityGOC() == nullptr) {
        continue;
      }
      const TUniqueId id = linked->EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0x79f02e11));
      CSpawnPointMP1GOC* const spawn =
          static_cast< CSpawnPointMP1GOC* >(const_cast< CGameObjectComponent* >(objects.GetComponentById(id)));
      if (spawn == nullptr) {
        continue;
      }
      if (first == nullptr) {
        first = spawn->SpawnPointMP1();
      }
      if (area->GetAssetId() == static_cast< const SLdrRoomResourceLinkData& >(*it->mItem->mData).x8_) {
        found = spawn->SpawnPointMP1();
        break;
      }
    }
  }
  if (found != nullptr) {
    found->AcceptScriptMsg(kSM_SetToZero, GetUniqueId(), mgr);
  } else if (first != nullptr) {
    first->AcceptScriptMsg(kSM_SetToZero, GetUniqueId(), mgr);
  }
}

COMPONENT_CONSTRUCT(CCameraMP1GOC)
COMPONENT_SIZE(CCameraMP1GOC)

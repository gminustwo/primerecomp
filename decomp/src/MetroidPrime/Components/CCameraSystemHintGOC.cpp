#include "MetroidPrime/Components/CCameraSystemHintGOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CCameraSystemHintManager.hpp"
#include "MetroidPrime/NGameArea.hpp"

#include "MetroidPrime/InvalidIds.hpp"

COMPONENT_CASTS_SOURCE(CCameraSystemHintGOC, 0x59372fe6)

// Values the game sets at startup. The names are guesses.
static const NScriptMsg::EScriptAction kOnRequest = {0x9eec5d94};
static const NScriptMsg::EScriptAction kOffRequest = {0x8a6e405f};
static const NScriptMsg::EScriptEvent kCurrent = {0xbf1adea5};
static const NScriptMsg::EScriptEvent kNotCurrent = {0x667d7be1};
static const NScriptMsg::EScriptLink kDefaultCamera = {0xd3b6586a};
static const NScriptMsg::EScriptLink kAlternateCamera1 = {0x079ed9e8};
static const NScriptMsg::EScriptLink kAlternateCamera2 = {0x93878ed0};
static const NScriptMsg::EScriptLink kAlternateCamera3 = {0xfbda801c};

CCameraSystemHintGOC::CCameraSystemHintGOC(SGOComponentInfo& info)
: IGameHintGOC(info), mCameraHints(4, kInvalidUniqueId), mCameraSystemId(kInvalidUniqueId) {}

CCameraSystemHintGOC::~CCameraSystemHintGOC() {}


COMPONENT_TYPE_SOURCE(CCameraSystemHintGOC, 0x59372fe6)

void CCameraSystemHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x5db93249:
    OnAction_Remove(mgr, msg);
    break;
  case 0x8a6e405f:
    OnAction_OffRequest(mgr, msg);
    break;
  case 0x9eec5d94:
    OnAction_OnRequest(mgr, msg);
    break;
  case 0xbd2b041b:
    OnAction_QueryCameraSystemState(mgr, msg);
    break;
  }
}

void CCameraSystemHintGOC::OnAction_ResetCamera(CStateManager& mgr, const CScriptMsg& msg) {}

void CCameraSystemHintGOC::OnAction_PlayResetSound(CStateManager& mgr, const CScriptMsg& msg) {}

const SLdrGameHintData& CCameraSystemHintGOC::GetHintData() const { return GetData().mGameHintData; }

NScriptMsg::EScriptAction CCameraSystemHintGOC::GetOnRequestAction() { return kOnRequest; }

NScriptMsg::EScriptAction CCameraSystemHintGOC::GetOffRequestAction() { return kOffRequest; }

void CCameraSystemHintGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  RemoveCameraSystemHint(mgr, msg.GetOriginator().mId);
  DeleteGameCameraSystem(mgr);
}

void CCameraSystemHintGOC::OnAction_OnRequest(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mgr.DisplayManager()->CameraManager()->SystemHintManager().AddScriptHint(GetUniqueId(), msg.GetOriginator().mId,
                                                                             mgr);
  }
}

void CCameraSystemHintGOC::OnAction_OffRequest(CStateManager& mgr, const CScriptMsg& msg) {
  if (!GetData().x1c_ && IsReallyActive()) {
    RemoveCameraSystemHint(mgr, msg.GetOriginator().mId);
  }
}

void CCameraSystemHintGOC::OnAction_Remove(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    RemoveCameraSystemHint(mgr, msg.GetOriginator().mId);
  }
}

void CCameraSystemHintGOC::OnAction_QueryCameraSystemState(CStateManager& mgr, const CScriptMsg&) {
  if (!IsReallyActive()) {
    return;
  }
  if (const IGameHintGOC* const current =
          mgr.DisplayManager()->CameraManager()->SystemHintManager().GetCurrentHint(mgr)) {
    QueueScriptMsgs(current->GetUniqueId() == GetUniqueId() ? kCurrent : kNotCurrent, mgr);
  }
}

void CCameraSystemHintGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  const EComponentInterfaceType type = EComponentInterfaceType(0x79e2181); // IGameHintGOC
  mCameraHints[0] = FindLinkedComponent(mgr.ObjectManager(), kDefaultCamera, type);
  mCameraHints[1] = FindLinkedComponent(mgr.ObjectManager(), kAlternateCamera1, type);
  mCameraHints[2] = FindLinkedComponent(mgr.ObjectManager(), kAlternateCamera2, type);
  mCameraHints[3] = FindLinkedComponent(mgr.ObjectManager(), kAlternateCamera3, type);
  if (GetData().x1c_ && IsReallyActive()) {
    CreateDefaultCameraSystem(mgr);
  }
}

void CCameraSystemHintGOC::CreateDefaultCameraSystem(CStateManager& mgr) {
  const TUniqueId id = CreateCameraSystemFromHint(mgr);
  if (CGameCameraSystem* const system = CGameCameraSystem::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
    mgr.DisplayManager()->CameraManager()->SetDefaultCameraSystem(mgr, system);
    system->Start(mgr);
  } else if (id != kInvalidUniqueId) {
    mgr.ObjectManager().DeleteComponentRequest(id);
  }
}

void CCameraSystemHintGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    RemoveCameraSystemHint(mgr, msg.GetOriginator().mId);
  } else if (GetData().x1c_ && mCameraSystemId == kInvalidUniqueId) {
    CreateDefaultCameraSystem(mgr);
  }
}

void CCameraSystemHintGOC::RemoveCameraSystemHint(CStateManager& mgr, TUniqueId originator) {
  mgr.DisplayManager()->CameraManager()->SystemHintManager().ReallyRemoveScriptHint(GetUniqueId(), mgr, originator);
}

TUniqueId CCameraSystemHintGOC::CreateCameraSystemFromHint(CStateManager& mgr) {
  if (mCameraSystemId != kInvalidUniqueId) {
    return mCameraSystemId;
  }

  CEntityGOC* const entity = EntityGOC();
  const CObjectId assetId =
      GetData().x1c_ ? NGameArea::GetGlobalAreaAssetId(mgr.GetType()) : entity->GetAreaAssetId();
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  rstl::vector< SConnection, SScriptAllocator > connections;
  SScriptLinkList links;
  SGOComponentInfo info(id, kInvalidEditorId, assetId, SGOComponentInfo::kAOC_Yes,
                        static_cast< rstl::vector< SConnection, SScriptAllocator >&& >(connections),
                        static_cast< SScriptLinkList&& >(links), rstl::auto_ptr< const SGOComponentProperties >());
  // The game asks for it and doesn't use it.
  const rstl::ncrc_ptr< const CGameArea > global =
      mgr.AreaManager()->GetLoadedAreaByAssetId(NGameArea::GetGlobalAreaAssetId(mgr.GetType()));
  const NPlayerState::EPlayerIndex player = mgr.DisplayManager()->GetCameraManager()->GetPlayerIndex();
  CGameCameraSystem* const system =
      NEW CGameCameraSystem(info, GetData().xc_, entity->GetArea()->Random(), entity->GetAreaAssetId(), mCameraHints,
                            GetUniqueId(), player, GetData().x1c_);
  mCameraSystemId = id;
  if (GetData().x1c_) {
    mgr.ObjectManager().AddGlobalEntity(mgr, *system);
  } else {
    mgr.ObjectManager().AddAreaEntity(mgr, *entity->GetArea(), *system, kInvalidUniqueId,
                                      CStateManagerObject::kIART_Yes);
  }
  return mCameraSystemId;
}

void CCameraSystemHintGOC::DeleteGameCameraSystem(CStateManager& mgr) {
  if (mCameraSystemId != kInvalidUniqueId && !GetData().x1c_) {
    mgr.ObjectManager().DeleteComponentRequest(mCameraSystemId);
    mCameraSystemId = kInvalidUniqueId;
  }
}

COMPONENT_CONSTRUCT(CCameraSystemHintGOC)
COMPONENT_SIZE(CCameraSystemHintGOC)

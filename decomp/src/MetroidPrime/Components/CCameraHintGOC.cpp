#include "MetroidPrime/Components/CCameraHintGOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CUniverseState.hpp"
#include "MetroidPrime/CUniverseStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraHintManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CCinematicCamera.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraBuilder.hpp"
#include "MetroidPrime/Cameras/NCameraInterpolation.hpp"
#include "MetroidPrime/Cameras/SCameraState.hpp"
#include "MetroidPrime/Components/CGeneratedCameraTargetGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/IGameObjectComponentVisitorNc.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "rstl/new.hpp"

static const NScriptMsg::EScriptAction kOnRequest = {0xa1012b6f};
static const NScriptMsg::EScriptAction kOffRequest = {0x6d49c7d5};
static const NScriptMsg::EScriptAction kResetRequest = {0x9f8b2810};
static const NScriptMsg::EScriptAction kPlayResetSound = {0x4201b89};

// The names of the events and of most links are guesses.
static const NScriptMsg::EScriptEvent kCurrent = {0x928b8704};
static const NScriptMsg::EScriptEvent kNotCurrent = {0x57d94172};
static const NScriptMsg::EScriptEvent kInterpolationFinished = {0x67ae2db7};
static const NScriptMsg::EScriptEvent kInterpolationEnded = {0xf9c8e1d6};
static const NScriptMsg::EScriptEvent kRequested = {0x63fcc3e4};
static const NScriptMsg::EScriptEvent kRemoved = {0xedde967a};

static const NScriptMsg::EScriptLink kCustomInterpolation = {0x13cee47a};
static const NScriptMsg::EScriptLink kPrimaryTarget = {0xb3e4f2f1};
static const NScriptMsg::EScriptLink kOrientationObject = {0x8484a64};
static const NScriptMsg::EScriptLink kPositionObject = {0x92994180};
static const NScriptMsg::EScriptLink kSecondaryTarget = {0x6fc92a10};
static const NScriptMsg::EScriptLink kAudioListener = {0xe71a4a8};
static const NScriptMsg::EScriptLink kPreventTargetTrigger = {0x83781ed4};
static const NScriptMsg::EScriptLink kAdditiveFOV = {0x671359ba};
static const NScriptMsg::EScriptLink kProxy = {0xe8727b13};
static const NScriptMsg::EScriptLink kCameraObjects[] = {{0x39d9ab19}};
static const NScriptMsg::EScriptLink kTargets[] = {kPrimaryTarget, kSecondaryTarget, kOrientationObject,
                                                   kPositionObject};
// One for each path type.
static const NScriptMsg::EScriptLink kCameraPaths[] = {
    {0x5d226d8d}, {0xbfa989d3}, {0xdb0de961}, {0x6dd0336e}, {0x0cae8e0d},
    {0x71dbc537}, {0x5492b147}, {0xef57da40}, {0x24cf5b57}, {0x73027c5d},
};

namespace {
// Finds and holds on to the camera target that hints have made for an object.
class CGeneratedTargetVisitor : public IGameObjectComponentVisitorNc {
public:
  CGeneratedTargetVisitor() : mTargetId(kInvalidUniqueId) {}
  void Visit(CStateManager& mgr, CGameObjectComponent& component) override {
    if (mTargetId == kInvalidUniqueId &&
        component.GetInterfaceType() == EComponentInterfaceType(0x7aa90231)) {
      ICameraTargetGOC& target = static_cast< ICameraTargetGOC& >(component);
      if (target.HasReferences()) {
        target.AddReference();
        mTargetId = target.GetUniqueId();
      }
    }
  }

  TUniqueId mTargetId;
};
} // namespace

// Sees to it that all linked objects have a camera target; the first primary one is the camera's.
static TUniqueId CreateCameraTargets(CStateManager& mgr, const CCameraHintGOC& hint) {
  TUniqueId primary = kInvalidUniqueId;
  for (const NScriptMsg::EScriptLink link : kTargets) {
    rstl::vector< TUniqueId > ids;
    hint.FindLinkedObjects(mgr.ObjectManager(), link, ids);
    for (const TUniqueId id : ids) {
      CEntityGOC* const entity = NGOCUtils::RepresentativeEntity(id, mgr);
      if (entity != nullptr) {
        CGeneratedTargetVisitor visitor;
        entity->VisitComponentsByInterfaceType(mgr, EComponentInterfaceType(0x7aa90231), visitor);
        TUniqueId target = visitor.mTargetId;
        if (target == kInvalidUniqueId) {
          target = CGeneratedCameraTargetGOC::AddToEntity(mgr, *entity);
        }
        if (primary == kInvalidUniqueId && link == kPrimaryTarget) {
          primary = target;
        }
      }
    }
  }
  return primary;
}

COMPONENT_CASTS_SOURCE(CCameraHintGOC, 0x4fe57689)

NScriptMsg::EScriptAction CCameraHintGOC::GetOnRequestAction() { return kOnRequest; }

NScriptMsg::EScriptAction CCameraHintGOC::GetOffRequestAction() { return kOffRequest; }

NScriptMsg::EScriptAction CCameraHintGOC::GetResetRequestAction() { return kResetRequest; }

NScriptMsg::EScriptAction CCameraHintGOC::GetPlayResetSoundAction() { return kPlayResetSound; }

NScriptMsg::EScriptLink CCameraHintGOC::GetPreventTargetTriggerLink() { return kPreventTargetTrigger; }

NScriptMsg::EScriptLink CCameraHintGOC::GetAdditiveFOVLink() { return kAdditiveFOV; }

NScriptMsg::EScriptLink CCameraHintGOC::GetProxyLink() { return kProxy; }

CCameraHintGOC::CCameraHintGOC(SGOComponentInfo& info)
: IGameHintGOC(info)
, mCameraId(kInvalidUniqueId)
, mTargetId(kInvalidUniqueId)
, mTargetsCreated(false)
, mMirroredAnimation(GetData().mCameraFlags.x1_) {}

CCameraHintGOC::~CCameraHintGOC() {}

COMPONENT_TYPE_SOURCE(CCameraHintGOC, 0x4fe57689)

void CCameraHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x4201b89:
    OnAction_PlayResetSound(mgr, msg);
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x6d49c7d5:
    OnAction_OffRequest(mgr, msg);
    break;
  case 0x734d508d:
    OnAction_ToggleMirroredAnimation(mgr, msg);
    break;
  case 0x9f8b2810:
    OnAction_ResetCamera(mgr, msg);
    break;
  case 0xa1012b6f:
    OnAction_OnRequest(mgr, msg);
    break;
  case 0xb58bcc97:
    OnAction_QueryCameraState(mgr, msg);
    break;
  case 0xdc7388b9:
    OnAction_Remove(mgr, msg);
    break;
  }
}

void CCameraHintGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  IGameHintGOC::AreaEntitiesLoaded(mgr);
  VerifyScriptData(mgr);
  if (GetData().x3ff_ && IsReallyActive()) {
    CreateAsDefaultCamera(mgr);
  }
}

// What it did with the object is gone from the released game.
void CCameraHintGOC::VerifyScriptData(const CStateManager& mgr) {
  FindLinkedObject(mgr.GetObjectManager(), kAudioListener);
}

void CCameraHintGOC::CreateAsDefaultCamera(CStateManager& mgr) {
  mTargetId = CreateCameraTargets(mgr, *this);
  const TUniqueId id = CreateCameraFromHint(mgr);
  CGameCamera* const camera = CGameCamera::CastToPtr(mgr.ObjectManager().ComponentById(id));
  if (camera != nullptr) {
    mgr.DisplayManager()->CameraManager()->SetDefaultCamera(mgr, camera);
  } else if (id != kInvalidUniqueId) {
    mgr.ObjectManager().DeleteComponentRequest(id);
  }
}

void CCameraHintGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    RemoveCameraHint(mgr, msg.GetOriginator().mId);
  } else if (GetData().x3ff_ && mCameraId == kInvalidUniqueId) {
    CreateAsDefaultCamera(mgr);
  }
}

void CCameraHintGOC::RemoveCameraHint(CStateManager& mgr, TUniqueId originator) {
  CCameraManager* const manager = mgr.DisplayManager()->CameraManager();
  if (GetData().x3fc_) {
    manager->CancelCinematicCamera(GetUniqueId());
  } else {
    mgr.DisplayManager()->CameraManager()->HintManager().ReallyRemoveScriptHint(GetUniqueId(), mgr, originator);
    QueueScriptMsgs(kRemoved, mgr);
  }
}

TUniqueId CCameraHintGOC::CreateCameraFromHint(CStateManager& mgr) {
  if (mCameraId != kInvalidUniqueId) {
    return mCameraId;
  }
  CEntityGOC* const entity = EntityGOC();
  const CObjectId areaId =
      GetData().x3ff_ ? NGameArea::GetGlobalAreaAssetId(mgr.GetType()) : entity->GetAreaAssetId();
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  rstl::vector< SConnection, SScriptAllocator > connections;
  SScriptLinkList links;
  SGOComponentInfo info(id, kInvalidEditorId, areaId, SGOComponentInfo::kAOC_Yes, rstl::move(connections),
                        rstl::move(links), rstl::auto_ptr< const SGOComponentProperties >());
  SLdrCameraFlags flags = SLdrCameraFlags::MakeCopy(GetData().mCameraFlags);
  flags.x1_ = mMirroredAnimation;
  const SCameraState state(mTargetId, entity->Placement().mTransform, CAbsAngle::FromDegrees(GetData().x3ec_),
                           GetData().x3f0_, GetData().x3f4_);
  NCameraBuilder::TBehaviors behaviors;
  NCameraBuilder::build_camera_behaviors(GetData().x88_, behaviors);
  CGameCamera* camera;
  if (GetData().x3fc_) {
    const CGuid& editorId = GetInstanceData().mEditorId;
    const bool viewed = editorId != kInvalidEditorId &&
                        mgr.GetGameState().GetUniverseState().GetUniverseState().HasViewedCinematic(editorId);
    camera = NEW CCinematicCamera(
        info, state, flags, GetData().mCinematicCameraSettings, GetUniqueId(), behaviors,
        NCameraInterpolation::SInterpolationData::FromScriptData(GetData().xb0_),
        NCameraInterpolation::SInterpolationData::FromScriptData(GetData().x240_),
        viewed ? CCinematicCamera::kPV_Yes : CCinematicCamera::kPV_No);
  } else {
    const CCameraManager* const manager = mgr.DisplayManager()->GetCameraManager();
    const NPlayerState::EPlayerIndex player =
        GetData().x400_ ? NPlayerState::EPlayerIndex(GetData().mPlayerIndex) : manager->GetPlayerIndex();
    camera = NEW CGameCamera(info, state, flags, GetUniqueId(), behaviors,
                             NCameraInterpolation::SInterpolationData::FromScriptData(GetData().xb0_),
                             NCameraInterpolation::SInterpolationData::FromScriptData(GetData().x240_), player);
  }
  camera->SetCameraPaths(NCameraData::get_initialized_camera_paths(mgr, *this, kCameraPaths));
  NCameraData::TLinkedObjects objects;
  NCameraData::get_initialized_linked_objects(mgr, *this, kCameraObjects, objects);
  camera->SetCameraObjectIds(objects);
  if (GetData().mLinkedAudioListenerType != 0) {
    const TUniqueId listener = GetAudioListenerId(mgr);
    if (listener != kInvalidUniqueId) {
      camera->SetAudioListener(listener, CGameCamera::EAudioListenerMode(GetData().mLinkedAudioListenerType));
    }
  }
  mCameraId = id;
  if (GetData().x3ff_) {
    mgr.ObjectManager().AddGlobalEntity(mgr, *camera);
  } else {
    mgr.ObjectManager().AddAreaEntity(mgr, *entity->GetArea(), *camera, kInvalidUniqueId,
                                      CStateManagerObject::kIART_Yes);
  }
  mCameraStateSignal.Send(mgr, NCameraData::kNCS_Created, mCameraId);
  return id;
}

void CCameraHintGOC::DeleteGameCamera(CStateManager& mgr) {
  CCameraManager* const manager = mgr.DisplayManager()->CameraManager();
  if (mCameraId == kInvalidUniqueId) {
    return;
  }
  if (!GetData().x3ff_ &&
      !(manager->IsInCinematicCamera() && manager->GetCinematicCamera()->GetUniqueId() == mCameraId)) {
    mgr.ObjectManager().DeleteComponentRequest(mCameraId);
    mCameraId = kInvalidUniqueId;
  }
  if (mCameraId == kInvalidUniqueId && mTargetsCreated) {
    for (const NScriptMsg::EScriptLink link : kTargets) {
      rstl::vector< TUniqueId > ids;
      FindLinkedObjects(mgr.ObjectManager(), link, ids);
      for (const TUniqueId id : ids) {
        CEntityGOC* const entity = NGOCUtils::RepresentativeEntity(id, mgr);
        if (entity == nullptr) {
          continue;
        }
        const TUniqueId targetId =
            entity->GetFirstComponentByInterfaceType(mgr.ObjectManager(), EComponentInterfaceType(0x7aa90231));
        if (targetId != kInvalidUniqueId) {
          CGameObjectComponent* const target = mgr.ObjectManager().ComponentById(targetId);
          if (target != nullptr) {
            static_cast< ICameraTargetGOC* >(target)->RemoveReference(mgr);
          }
        }
      }
    }
    mTargetsCreated = false;
  }
}

void CCameraHintGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  RemoveCameraHint(mgr, msg.GetOriginator().mId);
  if (mgr.DisplayManager()->CameraManager()->GetGameCameraId() != mCameraId) {
    DeleteGameCamera(mgr);
  }
}

void CCameraHintGOC::OnAction_OnRequest(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  if (!mTargetsCreated) {
    mTargetId = CreateCameraTargets(mgr, *this);
    mTargetsCreated = true;
  }
  CCameraManager* const manager = mgr.DisplayManager()->CameraManager();
  if (GetData().x3fc_) {
    manager->RequestCinematicCamera(mgr, GetUniqueId());
  } else {
    manager->HintManager().AddScriptHint(GetUniqueId(), msg.GetOriginator().mId, mgr);
    QueueScriptMsgs(kRequested, mgr);
  }
}

void CCameraHintGOC::OnAction_OffRequest(CStateManager& mgr, const CScriptMsg& msg) {
  if (GetData().x3ff_ || !IsReallyActive()) {
    return;
  }
  CCameraManager* const manager = mgr.DisplayManager()->CameraManager();
  if (GetData().x3fc_) {
    manager->CancelCinematicCamera(GetUniqueId());
  } else {
    manager->HintManager().DeleteScriptHint(GetUniqueId(), msg.GetOriginator().mId, mgr);
    QueueScriptMsgs(kRemoved, mgr);
  }
}

void CCameraHintGOC::OnAction_Remove(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    RemoveCameraHint(mgr, msg.GetOriginator().mId);
  }
}

void CCameraHintGOC::OnAction_QueryCameraState(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const CCameraHintGOC* const hint =
        mgr.DisplayManager()->CameraManager()->HintManager().GetCurrentCameraHint(mgr);
    QueueScriptMsgs(hint != nullptr && hint->GetUniqueId() == GetUniqueId() ? kCurrent : kNotCurrent, mgr);
  }
}

void CCameraHintGOC::OnAction_ToggleMirroredAnimation(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mMirroredAnimation = !mMirroredAnimation;
  }
}

void CCameraHintGOC::OnAction_ResetCamera(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  CGameCamera* const camera = CGameCamera::CastToPtr(mgr.ObjectManager().ComponentById(mCameraId));
  if (camera != nullptr) {
    const CCameraManager* const manager = mgr.DisplayManager()->GetCameraManager();
    if (manager->GetGameCameraId() == mCameraId || manager->GetCinematicCameraId() == mCameraId) {
      camera->RequestReset();
    }
  }
}

void CCameraHintGOC::OnAction_PlayResetSound(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && GetData().x3d0_ != gkInvalidAssetId) {
    NEntityUtils::PlaySoundByObjectId(*EntityGOC(), GetData().x3d0_, 1.f, 0.f);
  }
}

const SLdrGameHintData& CCameraHintGOC::GetHintData() const { return GetData().mGameHintData; }

TUniqueId CCameraHintGOC::GetAudioListenerId(const CStateManager& mgr) {
  return FindLinkedObject(mgr.GetObjectManager(), kAudioListener);
}

void CCameraHintGOC::NotifyCameraState(CStateManager& mgr, NCameraData::ENotifyCameraState state) {
  mCameraStateSignal.Send(mgr, state, mCameraId);
  switch (state) {
  case NCameraData::kNCS_Inactive:
    QueueScriptMsgs(kNotCurrent, mgr);
    break;
  case NCameraData::kNCS_Active:
    QueueScriptMsgs(kCurrent, mgr);
    break;
  case NCameraData::kNCS_InterpolationFinished:
    QueueScriptMsgs(kInterpolationFinished, mgr);
    break;
  case NCameraData::kNCS_InterpolationEnded:
    QueueScriptMsgs(kInterpolationEnded, mgr);
    break;
  default:
    break;
  }
}

void CCameraHintGOC::GetCustomInterpolations(const CStateManager& mgr, rstl::vector< TUniqueId >& ids) const {
  FindLinkedComponents(mgr.GetObjectManager(), kCustomInterpolation, EComponentInterfaceType(0x1349e5ac), ids);
}

bool CCameraHintGOC::IsLinkedPrimaryTarget(const CStateManager& mgr, TUniqueId id) const {
  return HasLinkedObject_if(mgr.GetObjectManager(), kPrimaryTarget, NGOCUtils::CIsUniqueIdPredicate(id));
}

bool CCameraHintGOC::IsLinkedSecondaryTarget(const CStateManager& mgr, TUniqueId id) const {
  return HasLinkedObject_if(mgr.GetObjectManager(), kSecondaryTarget, NGOCUtils::CIsUniqueIdPredicate(id));
}

// The object's camera target.
TUniqueId CCameraHintGOC::GetComparisonObject(const CStateManager& mgr, EComparisonObject object) const {
  NScriptMsg::EScriptLink link = NScriptMsg::skNoLink;
  switch (object) {
  case kCO_Position:
    link = kPositionObject;
    break;
  case kCO_Orientation:
    link = kOrientationObject;
    break;
  }
  if (link != NScriptMsg::skNoLink) {
    const TUniqueId linkedId = FindLinkedObject(mgr.GetObjectManager(), link);
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(linkedId);
    if (component != nullptr && component->EntityGOC() != nullptr) {
      return component->EntityGOC()->GetFirstComponentByInterfaceType(mgr.GetObjectManager(),
                                                                         EComponentInterfaceType(0x7aa90231));
    }
    return linkedId;
  }
  return kInvalidUniqueId;
}

rstl::single_ptr< ISlot > CCameraHintGOC::ConnectToCameraStateNotifications(
    const TFunctorR< void, CStateManager&, NCameraData::ENotifyCameraState, const TUniqueId >& callback) {
  return mCameraStateSignal.Connect(callback);
}

void CCameraHintGOC::SetPreviouslyViewed(CStateManager& mgr) {
  const SLdrCinematicCameraSettings& settings = GetData().mCinematicCameraSettings;
  if (GetData().x3fc_ && !settings.x6d_ && settings.x6c_ && GetInstanceData().mEditorId != kInvalidEditorId) {
    mgr.GameState().UniverseState().UniverseState().MarkCinematicAsViewed(GetInstanceData().mEditorId);
  }
}

COMPONENT_CONSTRUCT(CCameraHintGOC)
COMPONENT_SIZE(CCameraHintGOC)

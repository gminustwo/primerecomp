#include "MetroidPrime/Cameras/Behaviors/CAnimatedCameraBehavior.hpp"

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CCharConstruct.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCinematicCamera.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NRenderGOC.hpp"

CAnimatedCameraBehavior::CAnimatedCameraBehavior(const SLdrAnimatedCameraBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_Animated)
, mData(data)
, mObjectInfo(NEW NGame::SObjectInfo())
, mOrigin(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f)
, mStarted(true)
, mWorldRootNode(-1)
, mRootNode(-1)
, mFovValue(-1) {}

CAnimatedCameraBehavior::~CAnimatedCameraBehavior() {}

void CAnimatedCameraBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  const CObjectId& character = mData.x8_;
  if (character == CObjectId::Invalid()) {
    return;
  }
  const CGameObjectComponent* const hint = mgr.GetObjectManager().GetComponentById(camera.GetCameraHintId());
  if (hint == nullptr) {
    return;
  }
  const CEntityGOC* const entity = hint->EntityGOC();
  if (entity == nullptr) {
    return;
  }
  const TLockedToken< CCharInfo > info(
      gpResourceStore->GetObj(CObjectTag('CHPR', mData.x8_, entity->GetAreaAssetId(), nullptr)));
  CCharConstruct construct(info, entity->GetUniqueId().GetRaw());
  construct.mSubChar = 0;
  construct.mScene = NGOCUtils::get_render_scene(mgr, camera, NRenderGOC::kRTS_World);
  construct.mStoreId = gpResourceStore->GetStoreId();
  construct.mObjectInfo = mObjectInfo;
  construct.mStateManagerType = mgr.GetType();
  mCharacter = construct.NewRC(rstl::optional_object< CObjectId >());
  mWorldRootNode = mCharacter->GetNodeId(rstl::string_l("world_root"), NAnim::EAttrSpace(3));
  mRootNode = mCharacter->GetNodeId(rstl::string_l("root"), NAnim::EAttrSpace(3));
  mFovValue = mCharacter->GetRealId(rstl::string_l("rsFOV"));
}

void CAnimatedCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) {
  if (!mCharacter) {
    return;
  }
  const rstl::optional_object< int > anim =
      mCharacter->GetInfo()->GetAnimIdByNameHash(CStringHashedCase(mData.x18_).GetHash());
  if (!anim.valid()) {
    return;
  }
  mObjectInfo->mTransform = CTransform4f::skIdentity;
  mObjectInfo->mScale = CVector3f::skOneVector;
  mOrigin = mData.x31_ ? state.mTransform : camera.GetArea()->GetTransform();
  mCharacter->Reset();
  mCharacter->SetActiveAnchor(mWorldRootNode);
  CAnimPlaybackParms parms(uint(*anim), mData.x32_);
  parms.SetSnap(true);
  parms.SetMirrored(camera.GetFlags().x1_);
  mCharacter->PlayAnimation(parms);
  mCharacter->BuildPose();
  mObjectInfo->mTransform = mCharacter->GetTransform(mRootNode);
  mObjectInfo->mTransform.Orthonormalize();
  mCharacter->SetActiveAnchor(mRootNode);
  state.mTransform = mOrigin * mObjectInfo->mTransform;
  float fov = 0.f;
  if (mCharacter->GetReal32Value(mFovValue, fov) && fov > 1.f) {
    state.mVerticalFov = CAbsAngle::FromDegrees(fov);
  }
  mStarted = true;
}

void CAnimatedCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                                        SCameraState& state) {
  Reset(mgr, camera, state);
}

void CAnimatedCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) {
  if (mStarted) {
    SetupCinematicActors(mgr, camera);
    mStarted = false;
  }
  if (!mCharacter || !mCharacter->AdvanceAnim(dt, nullptr)) {
    return;
  }
  if (mData.x31_) {
    if (const CGameObjectComponent* const hint = mgr.GetObjectManager().GetComponentById(camera.GetCameraHintId())) {
      if (const CEntityGOC* const entity = hint->EntityGOC()) {
        mOrigin = entity->GetTransform();
      }
    }
  }
  if (const CCoordsNoScale* const movement = static_cast< const CChar* >(mCharacter.get())->GetAdvanceMovement()) {
    mObjectInfo->mTransform =
        mObjectInfo->mTransform * movement->GetRotation().BuildTransform4f(movement->GetTranslation());
    mObjectInfo->mTransform.Orthonormalize();
    state.mTransform = mOrigin * mObjectInfo->mTransform;
  }
  mCharacter->BuildPose();
  float fov = 0.f;
  if (mCharacter->GetReal32Value(mFovValue, fov) && fov > 1.f) {
    state.mVerticalFov = CAbsAngle::FromDegrees(fov);
  }
  if (mData.x30_ && !mCharacter->IsAnimTimeRemaining(0.f)) {
    state.mFinished = true;
  }
}

void CAnimatedCameraBehavior::SetupCinematicActors(CStateManager& mgr, const CGameCamera& camera) {
  const CCinematicCamera* const cinematic = CCinematicCamera::CastToConstPtr(camera);
  if (cinematic == nullptr || !cinematic->GetShouldSnapCinematicActorPosition()) {
    return;
  }
  for (const TUniqueId& id : cinematic->GetCinematicActorIds()) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
    if (component == nullptr) {
      continue;
    }
    CEntityGOC* const entity = component->EntityGOC();
    if (entity == nullptr) {
      continue;
    }
    if (CChar* const character = NEntityUtils::CharacterFromEntity(mgr, *entity)) {
      const int anchor = character->GetActiveAnchor();
      const int root = character->GetNodeId(rstl::string_l("cinematic_root"), NAnim::EAttrSpace(3));
      if (root != -1) {
        character->BuildPose();
        const CTransform4f anchorTransform = character->GetTransform(anchor);
        const CTransform4f rootTransform = character->GetTransform(root);
        const CTransform4f fromRoot = rootTransform.GetInverse() * anchorTransform;
        entity->SetTransform(mOrigin * fromRoot);
      }
    }
  }
}

void CAnimatedCameraBehavior::AfterUpdate(CStateManager& mgr, float dt, const CGameCamera& camera) {
  if (mCharacter) {
    mCharacter->AdvanceEffects(dt, NEffectUtils::get_update_flags(mgr));
  }
}

void CAnimatedCameraBehavior::Cleanup(CStateManager& mgr, const CGameCamera& camera) {
  if (mCharacter) {
    mCharacter->ClearAllEffects();
  }
}

bool CAnimatedCameraBehavior::TryGetRemainingTime(float& time) const {
  if (mCharacter && mData.x30_) {
    time = *mCharacter->GetAnimTimeRemaining(true);
    return true;
  }
  return false;
}

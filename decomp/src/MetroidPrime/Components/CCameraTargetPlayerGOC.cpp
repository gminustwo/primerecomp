#include "MetroidPrime/Components/CCameraTargetPlayerGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CTerrainAlignmentGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraTargetPlayer.hpp"

COMPONENT_CASTS_SOURCE(CCameraTargetPlayerGOC, 0x78d8893a)

// The object's own component of a type; the game inlines this and the name is a guess.
template < typename T >
static inline const T* FindComponent(const CEntityGOC& entity, const CStateManager& mgr,
                                     EGOComponentType type) {
  const TUniqueId id = entity.GetFirstComponentByComponentType(type);
  if (id == kInvalidUniqueId) {
    return nullptr;
  }
  return static_cast< const T* >(
      const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id));
}

static const EGOComponentType kTerrainAlignmentType = EGOComponentType(0x2d0f036c);
static const EGOComponentType kDynamicActorCollisionType = EGOComponentType(0x21c57d2b);

CCameraTargetPlayerGOC::CCameraTargetPlayerGOC(SGOComponentInfo& info)
: CCameraTargetBaseGOC(info)
, mTransform(CTransform4f::skIdentity)
, mPosition(Properties< SLdrCameraTargetPlayer >().mSigma)
, mGroundHeight(0.f)
, mOnGround(true) {
  SetBoundsPadding(Properties< SLdrCameraTargetPlayer >().mBoundsPadding);
}

CCameraTargetPlayerGOC::~CCameraTargetPlayerGOC() {}

COMPONENT_TYPE_SOURCE(CCameraTargetPlayerGOC, 0x78d8893a)

void CCameraTargetPlayerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x4889d526:
    OnAction_ResetForTeleport(mgr, msg);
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

void CCameraTargetPlayerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CCameraTargetBaseGOC::EntityLoaded(mgr, info);
  const SLdrCameraTargetPlayer& data = Properties< SLdrCameraTargetPlayer >();
  if (data.mUseBoundsShape && data.mBoundsShape.get() != nullptr) {
    const rstl::optional_object< CAABox > bounds = BuildOptionalBounds(*this, *data.mBoundsShape);
    mLocalBounds = bounds;
  }
}

inline void CCameraTargetPlayerGOC::ResetTransform() {
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  mTransform = placement.mTransform;
  mGroundHeight = placement.mTranslation.GetY();
  mPosition.ResetToValue(placement.mTranslation);
  mOnGround = true;
}

void CCameraTargetPlayerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  ResetTransform();
}

void CCameraTargetPlayerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  CCameraTargetBaseGOC::OnActivationStateChange(mgr, msg);
}

void CCameraTargetPlayerGOC::OnAction_ResetForTeleport(CStateManager& mgr, const CScriptMsg& msg) {
  CCameraTargetPlayerGOC::Reset(mgr);
}

void CCameraTargetPlayerGOC::Reset(const CStateManager& mgr) {
  if (IsReallyActive()) {
    ResetTransform();
  }
  CCameraTargetBaseGOC::Reset(mgr);
}

// False in the air: then the ground stays where it was.
bool CCameraTargetPlayerGOC::UpdateGroundState(const CStateManager& mgr, float height) {
  const CDynamicActorCollisionGOC* collision =
      FindComponent< CDynamicActorCollisionGOC >(*EntityGOC(), mgr, kDynamicActorCollisionType);
  if (collision == nullptr || collision->GetFramesInAir() != 0) {
    return false;
  }
  mGroundHeight = height;
  return true;
}

void CCameraTargetPlayerGOC::Update(const CStateManager& mgr, float dt) {
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  const CVector3f position = xf.GetTranslation();
  mOnGround = UpdateGroundState(mgr, position.GetY());
  mPosition.SetTarget(position);
  mPosition.Update();
  if (mOnGround) {
    const CVector3f& smoothed = mPosition.GetValue();
    mPosition.SetValue(CVector3f(smoothed.GetX(), mGroundHeight, smoothed.GetZ()));
  }
  mTransform = xf;
  mTransform.SetTranslation(mPosition.GetValue());
  CCameraTargetBaseGOC::Update(mgr, dt);
}

bool CCameraTargetPlayerGOC::WasMovementInputDriven(const CStateManager& mgr) const {
  return CCameraTargetBaseGOC::WasMovementInputDriven(mgr);
}

CVector3f CCameraTargetPlayerGOC::GetLookAtPosition(const CStateManager& mgr,
                                                    const CGameCamera& camera) const {
  return CCameraTargetPlayerGOC::GetLookAtPositionWithFlags(mgr, TLookAtPositionFlags());
}

CVector3f CCameraTargetPlayerGOC::GetLookAtPositionWithFlags(const CStateManager& mgr,
                                                             TLookAtPositionFlags flags) const {
  const CVector3f origin = CCameraTargetBaseGOC::GetLookAtPositionWithFlags(mgr, flags);
  const float height = flags.Has(kLAPF_OnGround) ? mGroundHeight : origin.GetY();
  const CVector3f direction = mTransform.GetColumn(2);
  CVector3f forward(direction.GetX(), 0.f, direction.GetZ());
  forward.Normalize();
  const CTransform4f xf =
      CTransform4f::FromColumns(-CVector3f::Cross(forward, CVector3f::skUpVector),
                                CVector3f::skUpVector, forward, CVector3f::skZeroVector);
  const CVector3f offset = xf.Rotate(Properties< SLdrCameraTargetPlayer >().mLookAtOffset);
  return CVector3f(origin.GetX(), height, origin.GetZ()) + offset;
}

const CTransform4f& CCameraTargetPlayerGOC::GetTransform(const CStateManager& mgr) const {
  return mTransform;
}

rstl::optional_object< CVector3f >
CCameraTargetPlayerGOC::GetOrbitLookAtPosition(const CStateManager& mgr) const {
  return rstl::optional_object< CVector3f >();
}

ICameraTargetGOC::ETargetPriority
CCameraTargetPlayerGOC::GetTargetPriority(const CStateManager& mgr) const {
  if (NGOCUtils::IsPlayer(GetEntityUniqueId(), mgr)) {
    return GetCameraTargetPriority(mgr, kTP_Player);
  }
  return kTP_Invalid;
}

TUniqueId
CCameraTargetPlayerGOC::GetMasterCameraTargetId_Internal(const CStateManager& mgr) const {
  return CCameraTargetBaseGOC::GetMasterCameraTargetId_Internal(mgr);
}

CVector3f CCameraTargetPlayerGOC::GetSurfaceNormal(const CStateManager& mgr) const {
  if (const ICameraTargetGOC* master = CCameraTargetBaseGOC::GetMasterCameraTargetGOC(mgr)) {
    return master->GetSurfaceNormal(mgr);
  }
  if (const CTerrainAlignmentGOC* terrain =
          FindComponent< CTerrainAlignmentGOC >(*EntityGOC(), mgr, kTerrainAlignmentType)) {
    const CTerrainAlignment* alignment = terrain->GetAlignment();
    if (alignment != nullptr && alignment->GetPlane14().valid()) {
      return alignment->GetPlane14()->GetNormal();
    }
  }
  return mTransform.GetColumn(1);
}

bool CCameraTargetPlayerGOC::IsConsideredOnGround(const CStateManager& mgr, float& height) const {
  if (const ICameraTargetGOC* master = CCameraTargetBaseGOC::GetMasterCameraTargetGOC(mgr)) {
    return master->IsConsideredOnGround(mgr, height);
  }
  height = mGroundHeight;
  return mOnGround;
}

CVector3f CCameraTargetPlayerGOC::GetDesiredCameraHeading(const CStateManager& mgr) const {
  return CCameraTargetBaseGOC::GetDesiredCameraHeading(mgr);
}

rstl::optional_object< CAABox >
CCameraTargetPlayerGOC::GetLocalSpaceBounds_Internal(const CStateManager& mgr) const {
  rstl::optional_object< CAABox > bounds;
  if (mLocalBounds.valid()) {
    bounds = mLocalBounds;
  } else {
    const rstl::optional_object< CAABox > touch =
        CCameraTargetBaseGOC::GetLocalSpaceBounds_Internal(mgr);
    bounds = touch;
  }
  return bounds;
}

void CCameraTargetPlayerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  CCameraTargetBaseGOC::OnAction_Delete(mgr, msg);
}

COMPONENT_CONSTRUCT(CCameraTargetPlayerGOC)
COMPONENT_SIZE(CCameraTargetPlayerGOC)

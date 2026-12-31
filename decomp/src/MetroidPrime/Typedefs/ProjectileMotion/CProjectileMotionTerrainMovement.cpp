#include "MetroidPrime/Typedefs/ProjectileMotion/CProjectileMotionTerrainMovement.hpp"

#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"

static const CCollisionFilterList skIncluded(0xa000);
static const CCollisionFilterList skExcluded(0x5);

CProjectileMotionTerrainMovement::CProjectileMotionTerrainMovement(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IProjectileMotion(properties)
, mFilter(rstl::make_ncrc_ptr< CIncludeExcludeCollisionFilter >(CIncludeCollisionFilter(skIncluded),
                                                                CExcludeCollisionFilter(skExcluded)))
, mVelocity(CVector3f::skZeroVector)
, mTerrain(kInvalidPhysicsObjectId)
, mBottomOffset(0.f)
, mOnGround(true) {}

CProjectileMotionTerrainMovement::~CProjectileMotionTerrainMovement() {}

TYPEDEF_CLASS_SOURCE(ProjectileMotionTerrainMovement, 0x0096a13b)
TYPEDEF_CLASS_BUILDS(ProjectileMotionTerrainMovement, ProjectileMotion)

const SLdrProjectileMotionCommonData& CProjectileMotionTerrainMovement::GetCommonMotionData() const {
  return GetData().mProjectileMotionCommonData;
}

void CProjectileMotionTerrainMovement::Init(IProjectileGOC& projectile, CStateManager& mgr) {
  CDynamicActorCollisionGOC& physics = *projectile.PhysicsGOC();
  const CPhysicsObject* object = physics.GetPhysicsObject(mgr);
  mVelocity = object->GetTransform().GetColumn(2) * GetData().mSpeed;
  const CVector3f bottom = object->GetTransformedCollisionBounds().GetCenterBottom();
  mBottomOffset = bottom.GetY() - object->GetState().GetTranslation().GetY();
  if (!mAlignment.get()) {
    CreateTerrainAlignment();
  }
  if (GetData().mSnapToGround && mAlignment.get()) {
    mAlignment->UpdateWithVelocityPrediction(mgr, physics, object->GetState().GetTranslation(), 0.f,
                                             rstl::optional_object< CVector3f >());
    const rstl::optional_object< CPlane >& plane = mAlignment->GetPlane();
    if (plane.valid()) {
      CTerrainAlignment::SnapActorToPlane(mgr, physics, plane->GetNormal());
    }
  }
}

void CProjectileMotionTerrainMovement::Think(IProjectileGOC& projectile, float dt, CStateManager& mgr) {
  if (mVelocity.GetX() == 0.f && mVelocity.GetY() == 0.f && mVelocity.GetZ() == 0.f) {
    return;
  }
  CDynamicActorCollisionGOC& physics = *projectile.PhysicsGOC();
  CPhysicsObject* object = physics.PhysicsObject(mgr);
  if (GetData().mFollowRotation) {
    mVelocity = object->GetTransform().GetColumn(2) * GetData().mSpeed;
  }
  CVector3f position = object->GetState().GetTranslation() + mVelocity * dt;
  if (mAlignment.get()) {
    CTerrainAlignment& alignment = *mAlignment;
    alignment.UpdateWithVelocityPrediction(mgr, physics, object->GetState().GetTranslation(), dt,
                                           rstl::optional_object< CVector3f >());
    const rstl::optional_object< CPlane >& plane = mAlignment->GetPlane();
    mOnGround = plane.valid();
    if (mOnGround) {
      position = position - plane->GetNormal() *
                                ((mBottomOffset + plane->GetHeight(position)) * GetData().mTerrainAlignmentData.xc_);
      if (mTerrain == kInvalidPhysicsObjectId) {
        const CStateManagerObject& objects = mgr.ObjectManager();
        const CGameObjectComponent* component = objects.GetComponentById(alignment.GetTerrainComponentId());
        if (component && component->EntityGOC()) {
          const EComponentInterfaceType type = EComponentInterfaceType(0xfbbdacd); // IPhysicsGOC
          const CGameObjectComponent* ground =
              objects.GetComponentById(component->EntityGOC()->GetFirstComponentByInterfaceType(objects, type));
          if (ground && ground->GetInterfaceType() == type) {
            if (const CPhysicsObject* under = static_cast< const IPhysicsGOC* >(ground)->GetPhysicsObject(mgr)) {
              mTerrain = under->GetId();
            }
          }
        }
      }
    } else if (GetData().mCrashWithoutGround) {
      projectile.Crash(mgr, kInvalidUniqueId, nullptr, rstl::optional_object< CTransform4f >(),
                       NProjectile::EProjectileCollisionEntityTypeFilter(0), rstl::optional_object< CVector3f >(),
                       rstl::optional_object< CUnitVector3f >());
    }
  }
  object->State().SetRiderController(mTerrain);
  projectile.PhysicsGOC()->MoveInOneFrameWR(mgr, position);
}

void CProjectileMotionTerrainMovement::UpdateEffect(const CStateManager& mgr, IProjectileGOC& projectile, float dt) {}

bool CProjectileMotionTerrainMovement::IsDone(const CStateManager& mgr, const IProjectileGOC& projectile) const {
  return !mOnGround && (GetData().mEndWithoutGround || GetData().mCrashWithoutGround);
}

bool CProjectileMotionTerrainMovement::IsBounceAllowed(const CStateManager& mgr, const IProjectileGOC& projectile,
                                                       CDynamicActorCollisionGOC& collision,
                                                       const CCollisionInfoList& list) const {
  return true;
}

bool CProjectileMotionTerrainMovement::DoBounce(CStateManager& mgr, IProjectileGOC& projectile,
                                                CDynamicActorCollisionGOC& collision, const CCollisionInfoList& list) {
  return false;
}

void CProjectileMotionTerrainMovement::OnBounce(IProjectileGOC& projectile, CStateManager& mgr) {}

bool CProjectileMotionTerrainMovement::IsReflectAllowed() const { return true; }

void CProjectileMotionTerrainMovement::RequestSecondaryMotion() {}

void CProjectileMotionTerrainMovement::CreateTerrainAlignment() {
  mAlignment.reset(NEW CTerrainAlignment(mFilter));
  const SLdrTerrainAlignmentData& data = GetData().mTerrainAlignmentData;
  const float e8 = data.x4_;
  mAlignment->SetAlignmentMode(CTerrainAlignment::kAM_Unknown1);
  mAlignment->SetF4(data.x14_);
  mAlignment->SetE8(e8);
  mAlignment->SetEC(data.x0_ + mBottomOffset);
  mAlignment->SetE4(data.x8_);
  mAlignment->SetF8(data.x10_);
}

#include "MetroidPrime/Typedefs/ProjectileInaccuracy/CProjectileInaccuracyCone.hpp"

#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureProjectileLauncherGOC.hpp"
#include "MetroidPrime/NProjectileInaccuracy.hpp"

CProjectileInaccuracyCone::CProjectileInaccuracyCone(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IProjectileInaccuracy(properties), mLauncherId(kInvalidUniqueId) {}

CProjectileInaccuracyCone::~CProjectileInaccuracyCone() {}

TYPEDEF_CLASS_SOURCE(ProjectileInaccuracyCone, 0x63250de0)
TYPEDEF_CLASS_BUILDS(ProjectileInaccuracyCone, ProjectileInaccuracy)

void CProjectileInaccuracyCone::Initialize(const CStateManager& mgr, TUniqueId launcher) { mLauncherId = launcher; }

bool CProjectileInaccuracyCone::AdjustProjectile(CStateManager& mgr, const CVector3f& up, const CVector3f& origin,
                                                 float gravity, CVector3f& velocity, CVector3f& target) {
  CRandom16& random = GetEntityGOC(mgr)->GetArea()->Random();
  const float error = random.RangeF(0.f, GetData().mMaxError);
  if (__builtin_fabsf(error) < 0.00001f) {
    return false;
  }
  const CVector3f offset = target - origin;
  const CUnitVector3f direction(offset);
  const CVector3f side = CVector3f::Cross(offset, up).AsNormalizedOrZero() * error;
  const CRelAngle angle = CRelAngle::FromRadians(random.RangeF(0.f, 6.2831855f));
  target = target + CTransform4f::RotateAxisAngle(direction, angle) * side;
  NProjectileInaccuracy::update_velocity_from_vector_to_intersect_change(offset, target - origin, gravity, velocity);
  return true;
}

void CProjectileInaccuracyCone::Reset(CStateManager& mgr) {}

void CProjectileInaccuracyCone::ResetAccuracyBoost() {}

void CProjectileInaccuracyCone::SetAimBias(uint bias) {}

const CCreatureProjectileLauncherGOC* CProjectileInaccuracyCone::GetOwnerGOC(const CStateManager& mgr) const {
  return CCreatureProjectileLauncherGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mLauncherId));
}

const CEntityGOC* CProjectileInaccuracyCone::GetEntityGOC(const CStateManager& mgr) const {
  return GetOwnerGOC(mgr)->EntityGOC();
}

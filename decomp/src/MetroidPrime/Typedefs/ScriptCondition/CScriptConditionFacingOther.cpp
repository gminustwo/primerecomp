#include "MetroidPrime/Typedefs/ScriptCondition/CScriptConditionFacingOther.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureAimingGOC.hpp"
#include "MetroidPrime/NProjectile.hpp"
#include "libm.h"

CScriptConditionFacingOther::CScriptConditionFacingOther(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IScriptCondition(properties) {}

CScriptConditionFacingOther::~CScriptConditionFacingOther() {}

TYPEDEF_CLASS_SOURCE(ScriptConditionFacingOther, 0xba3dc77c)
TYPEDEF_CLASS_BUILDS(ScriptConditionFacingOther, ScriptCondition)

void CScriptConditionFacingOther::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CScriptConditionFacingOther::Passes(const CStateManager& mgr, const CEntityGOC& entity,
                                         const CEntityGOC* other) const {
  if (!other) {
    return false;
  }
  CTransform4f from = entity.Placement().mTransform;
  CVector3f target = other->Placement().mTranslation;
  if (GetData().mFacingOtherDirection == 1) { // where it aims, not where it stands
    const TUniqueId id =
        entity.EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0x87cf06df)); // CCreatureAimingGOC
    if (id != kInvalidUniqueId) {
      if (const CGameObjectComponent* component = const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id)) {
        const CCreatureAimingGOC& aiming = static_cast< const CCreatureAimingGOC& >(*component);
        from = aiming.GetCurrentAimTransformWR(mgr);
        target = aiming.GetAimTargetPosition(mgr, *other);
      }
    }
  }
  if (GetData().mPredictPosition) {
    const CVector3f predicted = NProjectile::PredictTargetPosition(mgr, *other, GetData().mPredictionTime);
    target = target + (predicted - other->Placement().mTranslation);
  }
  const CVector3f right(from.Get(0, 0), from.Get(1, 0), from.Get(2, 0));
  const CVector3f up(from.Get(0, 1), from.Get(1, 1), from.Get(2, 1));
  const CVector3f forward(from.Get(0, 2), from.Get(1, 2), from.Get(2, 2));
  const CVector3f offset = target - CVector3f(from.Get(0, 3), from.Get(1, 3), from.Get(2, 3));
  const float height = CVector3f::Dot(up, offset);
  const CVector3f flat = offset - up * height;
  if (GetData().mUseSingleAngle) {
    if (!CVector3f::IsAngleBetweenLessThan(flat, forward, CRelAngle::FromRadians(GetData().mAngle * 0.017453292f))) {
      return false;
    }
  } else {
    const float side = CVector3f::Dot(right, flat);
    const float between = CVector3f::GetAngleDiff(flat, forward);
    const float angle = side >= 0.f ? between : -between; // to the right
    if (angle < GetData().mMinMaxDouble.mMin * 0.017453292f || angle > GetData().mMinMaxDouble.mMax * 0.017453292f) {
      return false;
    }
  }
  if (GetData().mCheckPitch) {
    const float pitch = atan2(height, flat.Magnitude());
    if (GetData().mMinPitch * 0.017453292f > pitch || GetData().mMaxPitch * 0.017453292f < pitch) {
      return false;
    }
  }
  return true;
}

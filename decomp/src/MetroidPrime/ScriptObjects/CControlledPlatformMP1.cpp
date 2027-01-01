#include "MetroidPrime/ScriptObjects/CControlledPlatformMP1.hpp"

#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

void* CControlledPlatformMP1::TypesMatch(int type) const {
  if (type == kTI_CControlledPlatformMP1) {
    return const_cast< CControlledPlatformMP1* >(this);
  }
  return CScriptPlatformMP1::TypesMatch(type);
}

CControlledPlatformMP1::CControlledPlatformMP1(
    const CEntityInfoMP1& info, TUniqueId owner, const CTransform4f& xf, const CAABox& box,
    const rstl::optional_object< TLockedToken< COBBoxCollisionTree > >& collision)
: CScriptPlatformMP1(info, xf, CModelDataMP1(), CActorParametersMP1(), box, 0.f, false,
                     CHealthInfoMP1(3.4028235e+38f, 10.f), CDamageVulnerabilityMP1::sImmuneVulnerability, collision,
                     1.f, NActorMP1::EReceiveDecal(0), false, 1, 1, 1.f, false, false, false, false, false)
, mOwnerId(owner) {}

CQuaternion CControlledPlatformMP1::MovePlatform(float dt, CStateManager& mgr, CVector3f& moved) {
  moved = CVector3f::skZeroVector;
  const CActorMP1* const owner = static_cast< CActorMP1* >(GameLogicMP1(mgr).ObjectById(mOwnerId));
  if (owner == nullptr) {
    return CQuaternion::sNoRotation;
  }
  moved = owner->GetTransform().GetTranslation() - GetTransform().GetTranslation();
  MoveToWR(mgr, moved + GetTransform().GetTranslation(), dt);
  float yaw = CAbsAngle::FromRadians(owner->GetYaw() - GetYaw()).AsRadians();
  if (yaw > 3.1415927f) {
    yaw -= 6.2831855f;
  }
  const CQuaternion rotation = CQuaternion::YawRotation(CRelAngle::FromRadians(yaw));
  RotateToOR(mgr, rotation, dt);
  return rotation;
}

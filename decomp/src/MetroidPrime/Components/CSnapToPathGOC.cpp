#include "MetroidPrime/Components/CSnapToPathGOC.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSnapToPath.hpp"

static const NScriptMsg::EScriptLink skSL_Path = {0x156ca670}; // the name is a guess
static const float skTooShort = 0.00001f;

COMPONENT_CASTS_SOURCE(CSnapToPathGOC, 0x1d4532db)

COMPONENT_TYPE_SOURCE(CSnapToPathGOC, 0x1d4532db)

COMPONENT_INTERFACE_SOURCE(CSnapToPathGOC, 0x1d4532db)

void CSnapToPathGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

CSnapToPathGOC::CSnapToPathGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mPathId(kInvalidUniqueId), mLength(0.f), mTime(0.f) {}

CSnapToPathGOC::~CSnapToPathGOC() {}

void CSnapToPathGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) { UnsnapFromPath(mgr); }

void CSnapToPathGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    SnapToPath(mgr);
  }
}

void CSnapToPathGOC::SnapToPath(CStateManager& mgr) {
  CStateManagerObject& objects = mgr.ObjectManager();
  if (mPathId == kInvalidUniqueId) {
    const TUniqueId id = FindLinkedComponent_if(objects, skSL_Path, EComponentInterfaceType(0xf0240d23), NGOCUtils::CIsActiveGOCPredicate());
    if (CPathControlGOC* const path = static_cast< CPathControlGOC* >(objects.ComponentById(id))) {
      const SLdrSnapToPath& properties = Properties< SLdrSnapToPath >();
      const CMotionSpline& spline = path->GetSpline();
      mPathId = id;
      if (properties.x1f_) {
        mTime = AsReal(properties.x18_);
        mLength = __builtin_fabsf(spline.GetMaxTime()) < skTooShort ? 0.f : spline.GetLength() * mTime / spline.GetMaxTime();
      } else {
        mLength = properties.x1e_ ? AsReal(properties.x14_)
                                  : spline.FindClosestLengthOnSpline(mLength, EntityGOC()->Placement().mTranslation);
        mTime = __builtin_fabsf(spline.GetLength()) < skTooShort ? 0.f : spline.GetMaxTime() * mLength / spline.GetLength();
      }
      mRebuildPathSlot =
          path->ConnectRebuildPathNotification(TFunctorR< void, CStateManager& >(this, &CSnapToPathGOC::SnapToPath));
      mSplineTransformUpdatedSlot = path->ConnectSplineTransformUpdatedNotification(
          TFunctorR< void, CStateManager& >(this, &CSnapToPathGOC::SnapToPath));
    }
  }
  CGameObjectComponent* const object = objects.ComponentById(mPathId);
  if (object == nullptr) {
    return;
  }
  const CMotionSpline& spline = static_cast< CPathControlGOC* >(object)->GetSpline();
  const CVector3f position = Properties< SLdrSnapToPath >().x1d_ ? spline.GetInterpolatedSplinePointByTime(mTime)
                                                                 : spline.GetInterpolatedSplinePointByLength(mLength);
  if (Properties< SLdrSnapToPath >().x1c_) {
    const CVector3f forward = Properties< SLdrSnapToPath >().x1d_ ? spline.GetTangentByTime(mTime)
                                                                  : spline.GetTangentByLength(mLength);
    const CVector3f right = CVector3f::Cross(forward, Properties< SLdrSnapToPath >().x8_);
    const CVector3f up = CVector3f::Cross(right, forward);
    CTransform4f xf = CTransform4f::FromColumns(-right, up, forward, CVector3f::skZeroVector) *
                      CTransform4f::Scale(EntityGOC()->Placement().mScale);
    xf.SetTranslation(position);
    EntityGOC()->SetTransform(xf);
  } else {
    EntityGOC()->SetTranslation(position);
  }
}

void CSnapToPathGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SnapToPath(mgr);
  } else {
    UnsnapFromPath(mgr);
  }
}

void CSnapToPathGOC::UnsnapFromPath(CStateManager& mgr) {
  mPathId = kInvalidUniqueId;
  mRebuildPathSlot.reset();
  mSplineTransformUpdatedSlot.reset();
}

COMPONENT_CONSTRUCT(CSnapToPathGOC)
COMPONENT_SIZE(CSnapToPathGOC)

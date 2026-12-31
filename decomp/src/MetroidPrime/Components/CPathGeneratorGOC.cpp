#include "MetroidPrime/Components/CPathGeneratorGOC.hpp"

#include "Collision/CIncludeCollisionFilter.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathGenerator.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Generate = {0x9d3b6a71};
static const NScriptMsg::EScriptEvent skSE_Regenerate = {0x7b413494};
static const NScriptMsg::EScriptLink skSL_Path = {0xbd5eb6b5};
static const NScriptMsg::EScriptLink skSL_PhaseDriven = {0x9649a240};
static const EComponentInterfaceType skPathControl = EComponentInterfaceType(0xf0240d23);
static constexpr float skTooShort = 1e-5f;

COMPONENT_CASTS_SOURCE(CPathGeneratorGOC, 0xb3b55602)

COMPONENT_TYPE_SOURCE(CPathGeneratorGOC, 0xb3b55602)

COMPONENT_INTERFACE_SOURCE(CPathGeneratorGOC, 0xb3b55602)

void CPathGeneratorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xdcb01b9:
    OnAction_GenerateAlongSpline(mgr, msg);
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
  case 0xd9462243:
    OnAction_Beat(mgr, msg);
    break;
  }
}

void CPathGeneratorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->AfterPhysics().Connect(mAfterPhysicsVariableGenerationSlot);
  mAfterPhysicsVariableGenerationSlot.SetActive(false);
}

CPathGeneratorGOC::CPathGeneratorGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mAfterPhysicsVariableGenerationSlot(*this, &CPathGeneratorGOC::AfterPhysicsVariableGeneration)
, mAmount(0)
, mGenerated(0)
, mPathTime(0.f)
, mTime(0.f)
, mGeneratingByTime(false) {}

CPathGeneratorGOC::~CPathGeneratorGOC() {}

void CPathGeneratorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  const SLdrPathGenerator& properties = Properties< SLdrPathGenerator >();
  const rstl::auto_ptr< ICollisionFilterType > type =
      ICollisionFilterType::BuildFromScriptData(InterfaceOf< SLdrICollisionFilterType >(properties.x8_));
  mFilter = type.get() != nullptr ? type->BuildFilter() : rstl::rc_ptr< ICollisionFilter >();
  if (Properties< SLdrPathGenerator >().x12e_) {
    if (CPathControlGOC* const path = PathControl(mgr)) {
      mRebuildPathSlot = path->ConnectRebuildPathNotification(
          TFunctorR< void, CStateManager& >(this, &CPathGeneratorGOC::RegeneratePath));
      mSplineTransformUpdatedSlot = path->ConnectSplineTransformUpdatedNotification(
          TFunctorR< void, CStateManager& >(this, &CPathGeneratorGOC::RegeneratePath));
    }
  }
  mGenerated = 0;
}

void CPathGeneratorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (Properties< SLdrPathGenerator >().x12f_ && IsReallyActive()) {
    GenerateAlongSpline(mgr);
  }
  CachePhaseDrivenObjects(mgr);
}

void CPathGeneratorGOC::CachePhaseDrivenObjects(CStateManager& mgr) {
  mPhaseUtil.ClearCachedEntries();
  mPhaseUtil.AddCacheEntriesByLink(mgr, *this, skSL_PhaseDriven);
  mPhaseUtil.SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
  mPhaseUtil.ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
}

void CPathGeneratorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  if (Properties< SLdrPathGenerator >().x12f_ && mAmount == 0 && active) {
    GenerateAlongSpline(mgr);
  }
  if (mGeneratingByTime) {
    mPhaseUtil.SetUseExternalTimeOnCachedEntries(mgr, *this, active, -1, CPhaseDriverUtil::TTags());
  }
}

void CPathGeneratorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterPhysicsVariableGenerationSlot.Disconnect();
  mRebuildPathSlot.reset();
  mSplineTransformUpdatedSlot.reset();
  mPhaseUtil.SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  mGeneratingByTime = false;
}

void CPathGeneratorGOC::OnAction_GenerateAlongSpline(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    GenerateAlongSpline(mgr);
  }
}

void CPathGeneratorGOC::OnAction_Beat(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime = 0.f;
  }
}

CPathControlGOC* CPathGeneratorGOC::PathControl(const CStateManager& mgr) const {
  const TUniqueId id =
      FindLinkedComponent_if(mgr.GetObjectManager(), skSL_Path, skPathControl, NGOCUtils::CIsActiveGOCPredicate());
  return id != kInvalidUniqueId ? CPathControlGOC::CastToPtr(mgr.GetObjectManager().GetComponentById(id)) : nullptr;
}

const CPathControlGOC* CPathGeneratorGOC::GetPathControl(const CStateManager& mgr) const {
  const TUniqueId id =
      FindLinkedComponent_if(mgr.GetObjectManager(), skSL_Path, skPathControl, NGOCUtils::CIsActiveGOCPredicate());
  return id != kInvalidUniqueId ? CPathControlGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id))
                                : nullptr;
}

void CPathGeneratorGOC::RegeneratePath(CStateManager& mgr) {
  if (IsReallyActive()) {
    if (mGenerated > 0) {
      QueueScriptMsgs(skSE_Regenerate, mgr);
    }
    GenerateAlongSpline(mgr);
  }
}

inline void CPathGeneratorGOC::StartVariableGeneration(CStateManager& mgr) {
  const CPathControlGOC* const path = GetPathControl(mgr);
  if (path == nullptr || !(path->GetSpline().GetMaxTime() > 0.f)) {
    return;
  }
  mPathTime = 0.f;
  mTime = Properties< SLdrPathGenerator >().x50_.GetDuration() + 1.1920929e-07f;
  mSplineTimeData.reset(NEW CGameSplineTimeData(GetUniqueId()));
  mSplineTimeData->CalculateWaypointData(path->GetWaypointIds(), path->GetSpline(),
                                         Properties< SLdrPathGenerator >().x18_, false, false, mgr);
  mGeneratingByTime = true;
  mAfterPhysicsVariableGenerationSlot.SetMethod(&CPathGeneratorGOC::AfterPhysicsVariableGeneration);
  mAfterPhysicsVariableGenerationSlot.SetActive(true);
  mPhaseUtil.SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
}

void CPathGeneratorGOC::GenerateAlongSpline(CStateManager& mgr) {
  mGenerated = 0;
  CalculateAmountToGenerate(mgr);
  if (Properties< SLdrPathGenerator >().x130_ && uint(Properties< SLdrPathGenerator >().x18_.GetKnotCount()) > 1) {
    StartVariableGeneration(mgr);
  } else if (Properties< SLdrPathGenerator >().x12a_) {
    mAfterPhysicsVariableGenerationSlot.SetMethod(&CPathGeneratorGOC::AfterPhysicsConstantGeneration);
    mAfterPhysicsVariableGenerationSlot.SetActive(true);
  } else {
    for (int i = 0; i < mAmount; ++i) {
      GenerateNext(mgr);
    }
  }
}

void CPathGeneratorGOC::CalculateAmountToGenerate(CStateManager& mgr) {
  if (Properties< SLdrPathGenerator >().x128_) {
    mAmount = Properties< SLdrPathGenerator >().x104_;
    return;
  }
  const CPathControlGOC* const path = GetPathControl(mgr);
  const SLdrPathGenerator& properties = Properties< SLdrPathGenerator >();
  if (path != nullptr && properties.x108_ > 0.f) {
    const float start = path->GetSpline().IsClosed() ? AsReal(properties.x10c_) : 0.f;
    const int amount =
        int((path->GetSpline().GetLength() - start) / properties.x108_ + (properties.x129_ ? 0.5f : 0.01f));
    mAmount = amount > 1 ? amount : 1;
    if (!path->GetSpline().IsClosed()) {
      ++mAmount;
    }
  } else {
    mAmount = 0;
  }
}

void CPathGeneratorGOC::AfterPhysicsConstantGeneration(CStateManager& mgr, float dt) {
  if (IsReallyActive()) {
    GenerateNext(mgr);
    if (mGenerated >= mAmount) {
      mAfterPhysicsVariableGenerationSlot.SetActive(false);
    }
  }
}

void CPathGeneratorGOC::AfterPhysicsVariableGeneration(CStateManager& mgr, float dt) {
  if (!IsReallyActive()) {
    return;
  }
  const SLdrPathGenerator& properties = Properties< SLdrPathGenerator >();
  const float step = (properties.x120_ + properties.x50_.EvaluateAt(mTime, nullptr)) * dt;
  mTime += dt;
  if (!(step > 0.f)) {
    return;
  }
  mPathTime += step;
  const float time = mPathTime;
  const bool finished = time >= Properties< SLdrPathGenerator >().x18_.GetDuration();
  mSplineTimeData->Update(mPathTime, finished, true, Properties< SLdrPathGenerator >().x18_, mgr);
  if (GetPathControl(mgr) != nullptr) {
    const float reached = Properties< SLdrPathGenerator >().x18_.EvaluateAt(mPathTime, nullptr);
    const float part = ReciprocalEstimateF(float(mAmount));
    while (Properties< SLdrPathGenerator >().xc0_.EvaluateAt(float(mGenerated) * part, nullptr) < reached &&
           mGenerated < mAmount) {
      GenerateNext(mgr);
    }
    if (mPhaseUtil.HasCachedEntries()) {
      mPhaseUtil.SetPhaseOnCachedEntries(mgr, *this, reached, OriginatorOf(*this), -1, CPhaseDriverUtil::TTags());
    }
  }
  if (finished) {
    mAfterPhysicsVariableGenerationSlot.SetActive(false);
    mPhaseUtil.SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    mGeneratingByTime = false;
  }
}

void CPathGeneratorGOC::GenerateNext(CStateManager& mgr) {
  const CPathControlGOC* const path = GetPathControl(mgr);
  if (path == nullptr || mGenerated >= mAmount) {
    return;
  }
  const CMotionSpline& spline = path->GetSpline();
  CRandom16& random = EntityGOC()->GetArea()->Random();
  const float length = spline.GetLength();
  float distance;
  if (Properties< SLdrPathGenerator >().x128_ || Properties< SLdrPathGenerator >().x129_) {
    const int gaps = mAmount + (spline.IsClosed() ? 1 : 0) - 1;
    distance = gaps >= 1 ? length / float(gaps) : 0.f;
  } else {
    distance = Properties< SLdrPathGenerator >().x108_;
  }
  const float variation = random.RangeF(-1.f, 1.f);
  const float at = AsReal(Properties< SLdrPathGenerator >().x10c_) + distance * float(mGenerated) +
                   variation * AsReal(Properties< SLdrPathGenerator >().x110_);
  float part = Properties< SLdrPathGenerator >().xc0_.EvaluateAt(
      __builtin_fabsf(length) < skTooShort ? 0.f : at / length, nullptr);
  if (int(Properties< SLdrPathGenerator >().mSplineAdvancementDirection) == 0) {
    part = CMath::FastMin(CMath::FastMax(0.f, 1.f - part), 1.f);
  }
  const CVector3f position = spline.GetInterpolatedSplinePointByLength(length * part);
  const float scale = Properties< SLdrPathGenerator >().x88_.EvaluateAt(part, nullptr);
  CTransform4f xf = CTransform4f::Scale(__builtin_fabsf(scale) < skTooShort ? 0.0001f : scale);
  if (Properties< SLdrPathGenerator >().x12c_) {
    xf = xf * CTransform4f::RotateY(CRelAngle::FromRadians(random.RangeF(0.f, 6.2831855f)));
  } else if (Properties< SLdrPathGenerator >().x12d_) {
    xf = xf *
         CTransform4f::RotateY(CRelAngle::FromRadians(AsReal(Properties< SLdrPathGenerator >().x11c_) * 0.017453292f));
    const CVector3f forward = spline.GetTangentByLength(at);
    if (Properties< SLdrPathGenerator >().x12a_) {
      xf = xf * CTransform4f::MakeRotationsBasedOnDir(CUnitVector3f(CVector3f(forward.GetX(), 0.f, forward.GetZ())));
    } else if (Properties< SLdrPathGenerator >().x131_) {
      const CVector3f right = CVector3f::Cross(forward, Properties< SLdrPathGenerator >().xf8_).AsNormalized();
      const CVector3f up = CVector3f::Cross(right, forward).AsNormalized();
      xf = xf * CTransform4f::FromColumns(-right, up, forward, CVector3f::skZeroVector);
    } else {
      xf = xf * CTransform4f::MakeRotationsBasedOnDir(static_cast< const CUnitVector3f& >(forward));
    }
  }
  if (Properties< SLdrPathGenerator >().x12a_) { // on the ground
    const CFixedLengthRay ray(position + CVector3f::skUpVector * Properties< SLdrPathGenerator >().x114_,
                              static_cast< const CUnitVector3f& >(CVector3f::skDownVector), Properties< SLdrPathGenerator >().x118_);
    NPhysicsCollision::SRayResult result;
    [[clang::no_destroy]] static const CIncludeCollisionFilter skDefaultFilter(CCollisionFilterList(0x8000));
    const ICollisionFilter& filter = mFilter.get() != nullptr ? *mFilter : static_cast< const ICollisionFilter& >(skDefaultFilter);
    if (NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, filter, kInvalidPhysicsObjectId, result) != 0) {
      const CVector3f point = ray.GetStart() + ray.GetDirection() * result.mDistance;
      const CVector3f forward = CVector3f::Cross(result.mNormal, CVector3f::skRightVector);
      const CVector3f right = -CVector3f::Cross(forward, result.mNormal);
      xf = CTransform4f::FromColumns(right, result.mNormal, forward, point).AsOrthonormalized() * xf;
    } else if (Properties< SLdrPathGenerator >().x12b_) {
      ++mGenerated;
      return;
    } else {
      xf.SetTranslation(position);
    }
  } else {
    xf.SetTranslation(position);
  }
  QueueScriptMsgs(skSE_Generate, mgr, NScriptMsg::SOriginator(GetUniqueId(), xf));
  ++mGenerated;
}

COMPONENT_CONSTRUCT(CPathGeneratorGOC)
COMPONENT_SIZE(CPathGeneratorGOC)

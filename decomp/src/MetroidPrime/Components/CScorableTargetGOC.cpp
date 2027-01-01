#include "MetroidPrime/Components/CScorableTargetGOC.hpp"

#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/COrbitTargetGOC.hpp"
#include "MetroidPrime/EScriptLink.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/SGenerateOptions.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScorableTarget.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CSphereShapeData.hpp"
#include "rstl/algorithm.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_ActivateComponent = {'ACMP'};
static const NScriptMsg::EScriptAction skSA_DeactivateComponent = {'ICMP'};
static const NScriptMsg::EScriptLink skOrbitTarget = {0x6abcb0d6};
static const NScriptMsg::EScriptLink skIgnoreForLineOfSight = {0x327a40d4};
static const NScriptMsg::EScriptLink skPhysicsObject = {0x1a0f9392};

COMPONENT_CASTS_SOURCE(CScorableTargetGOC, 0x3254e042)

// It is only active when the level's file says so too.
static inline SGOComponentInfo& LimitActive(SGOComponentInfo& info) {
  info.mActive = info.mActive && static_cast< const SLdrScorableTarget& >(*info.mProperties).mActive;
  return info;
}

CScorableTargetGOC::CScorableTargetGOC(SGOComponentInfo& info)
: CGameObjectComponent(LimitActive(info))
, mThinkSlot(*this, &CScorableTargetGOC::Think)
, mLookupTransform(CTransform4f::skIdentity)
, mScorableTypeOverride(CDataEnumValue::Invalid())
, mGetScorableType()
, mShapesOverridden(false) {}

CScorableTargetGOC::~CScorableTargetGOC() {}

COMPONENT_TYPE_SOURCE(CScorableTargetGOC, 0x3254e042)

COMPONENT_INTERFACE_SOURCE(CScorableTargetGOC, 0x3254e042)

void CScorableTargetGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x20c53524:
    OnAction_OverrideScoreMultiplier(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0x31191e7e:
    OnAction_ClearScoreBonusOverride(mgr, msg);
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
  case 0x9b320bb0:
    OnAction_OverrideScorableType(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xa0f366a1:
    OnAction_OverrideScoreBonus(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xd0a8c6ea:
    OnAction_ClearScoreMultiplierOverride(mgr, msg);
    break;
  }
}

void CScorableTargetGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  if (IsReallyActive()) {
    RemoveFromSpatialLookup();
  }
}

void CScorableTargetGOC::OnAction_OverrideScorableType(
    CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    mScorableTypeOverride = payload.mValue;
  }
}

void CScorableTargetGOC::OnAction_OverrideScoreMultiplier(CStateManager& mgr, const CScriptMsg& msg,
                                                          const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    mScoreMultiplierOverride = payload.mValue;
  }
}

void CScorableTargetGOC::OnAction_ClearScoreMultiplierOverride(CStateManager& mgr,
                                                               const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mScoreMultiplierOverride.clear();
  }
}

void CScorableTargetGOC::OnAction_OverrideScoreBonus(CStateManager& mgr, const CScriptMsg& msg,
                                                     const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    mScoreBonusOverride = payload.mValue;
  }
}

void CScorableTargetGOC::OnAction_ClearScoreBonusOverride(CStateManager& mgr,
                                                          const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mScoreBonusOverride.clear();
  }
}

void CScorableTargetGOC::Think(CStateManager& mgr, float dt) {
  const CTransform4f xf(EntityGOC()->Placement().mTransform.BuildMatrix3f(),
                        GetScorablePositionWithMotionPrediction(mgr, 0.f));
  if (!(xf == mLookupTransform)) {
    mLookupTransform = xf;
    mLookupHandle->UpdateTransform(mLookupTransform, EntityGOC()->Placement().mScale);
  }
}

void CScorableTargetGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
  InitializeShapesList(mgr);
  if (IsReallyActive()) {
    AddToSpatialLookup(mgr);
  }
}

void CScorableTargetGOC::InitializeShapesList(const CStateManager& mgr) {
  if (mShapesOverridden) {
    return;
  }
  mShapes = rstl::make_ncrc_ptr< TPrimitiveShapeList >();
  const CSphere sphere(CVector3f::skZeroVector,
                       Properties< SLdrScorableTarget >().mPhysicalRadius);
  mShapes->clear();
  mShapes->reserve(1);
  mShapes->push_back(rstl::make_ncrc_ptr< CSphereShapeData >(sphere));
}

void CScorableTargetGOC::AddToSpatialLookup(CStateManager& mgr) {
  if (mLookupHandle.valid() || mShapes.get() == nullptr || mShapes->empty()) {
    return;
  }
  mLookupTransform = CTransform4f(EntityGOC()->Placement().mTransform.BuildMatrix3f(),
                                  GetScorablePositionWithMotionPrediction(mgr, 0.f));
  mLookupHandle = mgr.GameData()->GetComponentSpatialLookupManager()->AddComponent(
      skScorableTargetLookup, GetUniqueId(), EntityGOC()->GetAreaId(), mShapes.get(),
      mLookupTransform, EntityGOC()->Placement().mScale);
  mThinkSlot.SetActive(mLookupHandle.valid());
}

void CScorableTargetGOC::RemoveFromSpatialLookup() {
  mLookupHandle.clear();
  mThinkSlot.SetActive(false);
}

float CScorableTargetGOC::GetPhysicalRadius(const CStateManager& mgr) const {
  return Properties< SLdrScorableTarget >().mPhysicalRadius;
}

void CScorableTargetGOC::OverrideShapesList(CStateManager& mgr,
                                            rstl::ncrc_ptr< TPrimitiveShapeList >& shapes) {
  mShapes = shapes;
  mShapesOverridden = true;
  if (IsReallyActive()) {
    RemoveFromSpatialLookup();
    AddToSpatialLookup(mgr);
  }
}

void CScorableTargetGOC::ConnectGetScorableTypeFunctor(
    const TFunctorR< const CDataEnumValue&, const CStateManager& >& functor) {
  mGetScorableType = functor;
}

void CScorableTargetGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    AddToSpatialLookup(mgr);
  } else {
    RemoveFromSpatialLookup();
  }
}

NGeneration::EResetResult
CScorableTargetGOC::ResetForGeneration(CStateManager& mgr,
                                       const NGeneration::SGenerateOptions& options) {
  const CScriptMsg msg = CScriptMsg::Create(
      Properties< SLdrScorableTarget >().mActive ? skSA_ActivateComponent
                                                 : skSA_DeactivateComponent,
      options.mGeneratorId, GetUniqueId(), rstl::rc_ptr< const SLdrActionPayload >(),
      NScriptMsg::skNoEvent);
  CScorableTargetGOC::AcceptScriptMsg(mgr, msg);
  mScorableTypeOverride = CDataEnumValue::Invalid();
  mScoreMultiplierOverride.clear();
  mScoreBonusOverride.clear();
  return NGeneration::kRR_Ready;
}

CVector3f CScorableTargetGOC::GetScorablePosition(const CStateManager& mgr, int index) const {
  return GetScorablePositionWithMotionPrediction(mgr, 0.f, index);
}

const CDataEnumValue& CScorableTargetGOC::GetScorableType(const CStateManager& mgr) const {
  if (mGetScorableType) {
    const CDataEnumValue& type = mGetScorableType(mgr);
    if (type.IsValid()) {
      return type;
    }
  }
  if (mScorableTypeOverride.IsValid()) {
    return mScorableTypeOverride;
  }
  return Properties< SLdrScorableTarget >().mScorableType;
}

float CScorableTargetGOC::GetScoreMultiplier() const {
  return mScoreMultiplierOverride.valid() ? *mScoreMultiplierOverride
                                          : Properties< SLdrScorableTarget >().mScoreMultiplier;
}

float CScorableTargetGOC::GetScoreBonus() const {
  return mScoreBonusOverride.valid() ? *mScoreBonusOverride
                                     : Properties< SLdrScorableTarget >().mScoreBonus;
}

// Another object's position may stand for its own, and an orbit target may move it.
CVector3f CScorableTargetGOC::GetScorablePositionWithMotionPrediction(const CStateManager& mgr,
                                                                      float dt, int index) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  CVector3f position = EntityGOC()->Placement().mTranslation;
  const TUniqueId movingId =
      FindLinkedComponent_if(objects, skPhysicsObject, EComponentInterfaceType(0x749749f1),
                             NGOCUtils::CIsActiveGOCPredicate());
  const CGameObjectComponent* moving = objects.GetComponentById(movingId);
  if (moving != nullptr && moving->EntityGOC() != nullptr) {
    if (const CPhysicsObject* object = NEntityUtils::GetPhysicsObject(mgr, *moving->EntityGOC())) {
      position = dt > 0.f ? object->PredictMotionState(*mgr.PhysicsWorld(), dt).GetTranslation()
                          : object->GetState().GetTranslation();
    }
  }
  const TUniqueId orbitId =
      FindLinkedComponent_if(objects, skOrbitTarget, EComponentInterfaceType(0xceafd99c),
                             NGOCUtils::CIsActiveGOCPredicate());
  const COrbitTargetGOC* orbit =
      static_cast< const COrbitTargetGOC* >(objects.GetComponentById(orbitId));
  if (orbit != nullptr) {
    position =
        position + (orbit->GetOrbitPosition(mgr, index) - EntityGOC()->Placement().mTranslation);
  }
  return position;
}

float CScorableTargetGOC::GetTargetableRadiusMax(const CStateManager& mgr) const {
  return Properties< SLdrScorableTarget >().mTargetableRadiusMax;
}

float CScorableTargetGOC::GetTargetableRadiusMin(const CStateManager& mgr) const {
  return Properties< SLdrScorableTarget >().mTargetableRadiusMin;
}

float CScorableTargetGOC::GetViewerMaxLateralAngle(const CStateManager& mgr) const {
  return Properties< SLdrScorableTarget >().mViewerMaxLateralAngle;
}

float CScorableTargetGOC::GetViewerMaxVerticalAngle(const CStateManager& mgr) const {
  return Properties< SLdrScorableTarget >().mViewerMaxVerticalAngle;
}

float CScorableTargetGOC::GetTargetMaxLateralAngle(const CStateManager& mgr) const {
  return Properties< SLdrScorableTarget >().mTargetMaxLateralAngle;
}

float CScorableTargetGOC::GetTargetMaxVerticalAngle(const CStateManager& mgr) const {
  return Properties< SLdrScorableTarget >().mTargetMaxVerticalAngle;
}

float CScorableTargetGOC::GetMaxAngleToSwitch(const CStateManager& mgr) const {
  return Properties< SLdrScorableTarget >().mMaxAngleToSwitch;
}

bool CScorableTargetGOC::GetCheckLineOfSight(const CStateManager& mgr) const {
  return Properties< SLdrScorableTarget >().mCheckLineOfSight;
}

bool CScorableTargetGOC::GetIgnoringEntityForLineOfSight(const CStateManager& mgr,
                                                         TUniqueId id) const {
  if (GetEntityUniqueId() == id) {
    return true;
  }
  NGOCIter::CLinkedObjectRange ignored =
      LinkedObjectRange(mgr.GetObjectManager(), skIgnoreForLineOfSight, nullptr);
  return rstl::find(ignored.begin(), ignored.end(), id) != ignored.end();
}

COMPONENT_CONSTRUCT(CScorableTargetGOC)
COMPONENT_SIZE(CScorableTargetGOC)

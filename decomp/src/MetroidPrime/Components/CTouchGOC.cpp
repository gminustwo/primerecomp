#include "MetroidPrime/Components/CTouchGOC.hpp"

#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAABoxShapeData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOBBoxShapeData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTouch.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CAABoxShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/COBBoxShapeData.hpp"
#include "rstl/ncrc_ptr.hpp"

// Where the shapes come from, and the events when something acts on it. The names are guesses.
static const ELdrTouchBoundsSource kTBS_Component = ELdrTouchBoundsSource(0);
static const ELdrTouchBoundsSource kTBS_Properties = ELdrTouchBoundsSource(1);
static const ELdrTouchBoundsSource kTBS_Point = ELdrTouchBoundsSource(2);
static const NScriptMsg::EScriptEvent skSE_Entered = {0x6cababb4};
static const NScriptMsg::EScriptEvent skSE_Exited = {0x278be017};

static inline bool IsTooSmall(float scale) { return __builtin_fabsf(scale) < 0.00001f; }

static inline float DivideUnlessTooSmall(float value, float scale) { return IsTooSmall(scale) ? 0.f : value / scale; }

COMPONENT_CASTS_SOURCE(CTouchGOC, 0x1a4117ab)

COMPONENT_TYPE_SOURCE(CTouchGOC, 0x1a4117ab)

void CTouchGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CTouchGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

CTouchGOC::CTouchGOC(SGOComponentInfo& info)
: CTouchableBaseGOC(info, static_cast< const SLdrTouch& >(*info.mProperties).mCommonTouchData)
, mOverrideTouchBounds()
, mGetDamageInfo()
, mTransformChangedSlot(*this, &CTouchGOC::TransformChanged)
, mTransform(CTransform4f::skIdentity)
, mFilter(Properties< SLdrTouch >().xd8_)
, mTouchBounds(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f))
, mTurnsWithEntity(true)
, mTouchBoundsOutdated(true) {}

CTouchGOC::~CTouchGOC() {}

void CTouchGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  CTouchableBaseGOC::OnAction_Delete(mgr, msg);
  mTransformChangedSlot.Disconnect();
}

void CTouchGOC::TransformChanged(const CEntityGOC& entity) {
  mTouchBoundsOutdated = true;
  const CEntityGOC::SPlacement& placement = entity.Placement();
  mTransform = mTurnsWithEntity ? placement.mTransform : CTransform4f::Translate(placement.mTranslation);
}

void CTouchGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CTouchableBaseGOC::EntityLoaded(mgr, info);
  if (mgr.TouchManager() != nullptr) {
    const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
    mTransform = mTurnsWithEntity ? placement.mTransform : CTransform4f::Translate(placement.mTranslation);
    EntityGOC()->TransformSignal().Connect(mTransformChangedSlot);
    mTouchBoundsOutdated = true;
    BuildPrimitiveShapeList();
  } else {
    mgr.ObjectManager().DeleteComponentRequest(GetUniqueId());
  }
}

void CTouchGOC::BuildPrimitiveShapeList() {
  const SLdrTouch& properties = Properties< SLdrTouch >();
  switch (properties.mTouchBoundsSource) {
  case kTBS_Properties:
    NTouchableUtils::BuildPrimitiveShapeList(properties.xe0_, *EntityGOC(), EntityGOC()->Placement().mScale, mShapes);
    break;
  case kTBS_Point:
    mShapes.clear();
    mShapes.reserve(1);
    mShapes.push_back(rstl::make_ncrc_ptr< CAABoxShapeData >(CAABox(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f))));
    break;
  }
  mTouchBoundsOutdated = true;
}

void CTouchGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  CTouchableBaseGOC::OnActivationStateChange(mgr, msg);
  const bool active = IsReallyActive();
  mTransformChangedSlot.SetActive(active);
  if (active) {
    mTouchBoundsOutdated = true;
  }
}

NGeneration::EResetResult CTouchGOC::ResetForGeneration(CStateManager& mgr, const NGeneration::SGenerateOptions& options) {
  mTurnsWithEntity = true;
  mTransform = EntityGOC()->Placement().mTransform;
  mTouchBoundsOutdated = true;
  return NGeneration::EResetResult(0);
}

CAABox CTouchGOC::GetTouchBounds(const CStateManager& mgr) const {
  const rstl::optional_object< CAABox > bounds = GetOverrideTouchBounds(mgr);
  if (bounds.valid()) {
    return *bounds;
  }
  if (mTouchBoundsOutdated) {
    CacheTouchBounds(mgr);
  }
  return mTouchBounds;
}

rstl::optional_object< CAABox > CTouchGOC::GetOverrideTouchBounds(const CStateManager& mgr) const {
  return mOverrideTouchBounds ? mOverrideTouchBounds(mgr) : rstl::optional_object< CAABox >();
}

void CTouchGOC::CacheTouchBounds(const CStateManager& mgr) const {
  switch (Properties< SLdrTouch >().mTouchBoundsSource) {
  case kTBS_Component:
  case kTBS_Properties:
    if (!mShapes.empty()) {
      mTouchBounds = NTouchableUtils::CalculatePrimitiveShapesBoundingBox(
          mShapes,
          NTouchableUtils::SShapeTransformData(mTransform, EntityGOC()->Placement().mScale, CVector3f(0.f, 0.f, 0.f)));
      break;
    }
    mTouchBounds = CAABox(mTransform.GetColumn(3), mTransform.GetColumn(3));
    break;
  case kTBS_Point:
    mTouchBounds = CAABox(mTransform.GetColumn(3), mTransform.GetColumn(3));
    break;
  }
  mTouchBoundsOutdated = false;
}

const TPrimitiveShapeList& CTouchGOC::GetPrimitiveShapeList() const { return mShapes; }

void CTouchGOC::SetBoundingBox(const CAABox& bounds) {
  if (Properties< SLdrTouch >().mTouchBoundsSource != kTBS_Component) {
    return;
  }
  mShapes.clear();
  mShapes.reserve(1);
  const CVector3f& scale = EntityGOC()->Placement().mScale;
  CVector3f center = bounds.GetCenterPoint();
  CVector3f size = bounds.GetMaxPoint() - bounds.GetMinPoint();
  if (IsTooSmall(scale.GetX()) || IsTooSmall(scale.GetY()) || IsTooSmall(scale.GetZ())) {
    center = CVector3f(DivideUnlessTooSmall(center.GetX(), scale.GetX()), DivideUnlessTooSmall(center.GetY(), scale.GetY()),
                       DivideUnlessTooSmall(center.GetZ(), scale.GetZ()));
  } else {
    center = CVector3f(center.GetX() / scale.GetX(), center.GetY() / scale.GetY(), center.GetZ() / scale.GetZ());
    size = CVector3f(size.GetX() / scale.GetX(), size.GetY() / scale.GetY(), size.GetZ() / scale.GetZ());
  }
  if (UsesOrientedBBox()) {
    const rstl::rc_ptr< SLdrOBBoxShapeData > data = rstl::make_ncrc_ptr< SLdrOBBoxShapeData >();
    data->mCenter = center;
    data->mRotation = CVector3f(0.f, 0.f, 0.f);
    data->mSize = size;
    data->mLocalOffset = Properties< SLdrTouch >().x110_;
    const rstl::ncrc_ptr< IPrimitiveShapeData > shape =
        rstl::make_ncrc_ptr< COBBoxShapeData >(rstl::rc_ptr< STypedefInterfaceProperties >(data));
    mShapes.push_back(shape);
  } else {
    const rstl::rc_ptr< SLdrAABoxShapeData > data = rstl::make_ncrc_ptr< SLdrAABoxShapeData >();
    data->mCenter = center;
    data->mSize = size;
    data->mLocalOffset = Properties< SLdrTouch >().x110_;
    const rstl::ncrc_ptr< IPrimitiveShapeData > shape =
        rstl::make_ncrc_ptr< CAABoxShapeData >(rstl::rc_ptr< STypedefInterfaceProperties >(data));
    mShapes.push_back(shape);
  }
  mTouchBoundsOutdated = true;
}

void CTouchGOC::Touch(CStateManager& mgr, ITouchableGOC& other) { mTouched.Send(mgr, *this, other); }

rstl::single_ptr< ISlot > CTouchGOC::ConnectTouchCallback(
    const TFunctorR< void, CStateManager&, ITouchableGOC&, ITouchableGOC& >& callback) {
  return mTouched.Connect(callback);
}

void CTouchGOC::ConnectOverrideTouchBoundsFunctor(
    const TFunctorR< const rstl::optional_object< CAABox >, const CStateManager& >& functor) {
  mOverrideTouchBounds = functor;
}

rstl::single_ptr< ISlot > CTouchGOC::ConnectNotifyActionCallback(
    const TFunctorR< void, CStateManager&, const CGameObjectComponent&, const ITouchableGOC&, const ENotifyAction >& callback) {
  return mNotifiedAction.Connect(callback);
}

void CTouchGOC::ConnectGetDamageInfoFunctor(const TFunctorR< const rstl::optional_object< CDamageInfo > >& functor) {
  mGetDamageInfo = functor;
}

CAABox CTouchGOC::GetLocalBaseTouchBounds() const {
  if (mShapes.empty()) {
    return CAABox(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f));
  }
  return NTouchableUtils::CalculatePrimitiveShapesBoundingBox(mShapes,
                                                              NTouchableUtils::SShapeTransformData(CTransform4f::skIdentity));
}

void CTouchGOC::NotifyAction(CStateManager& mgr, const CGameObjectComponent& component, ENotifyAction action,
                             const CDataEnumValue& filter) {
  mNotifiedAction.Send(mgr, component, *this, action);
  if (IsReallyActive()) {
    if (action == ENotifyAction(0)) {
      QueueScriptMsgs(skSE_Entered, mgr, NScriptMsg::SOriginator(component.GetUniqueId()));
    } else if (action == ENotifyAction(1)) {
      QueueScriptMsgs(skSE_Exited, mgr, NScriptMsg::SOriginator(component.GetUniqueId()));
    }
  }
}

const CTransform4f& CTouchGOC::GetTouchableObjectTransform() const { return mTransform; }

const CVector3f& CTouchGOC::GetTouchableObjectScale() const { return EntityGOC()->Placement().mScale; }

rstl::optional_object< CDamageInfo > CTouchGOC::GetOptionalDamageInfo() const {
  return mGetDamageInfo ? mGetDamageInfo() : rstl::optional_object< CDamageInfo >();
}

float CTouchGOC::GetIgnoreEntityOnContactTime() const { return AsReal(Properties< SLdrTouch >().x108_); }

bool CTouchGOC::UsesOrientedBBox() const { return Properties< SLdrTouch >().x111_; }

void CTouchGOC::SetPrimitiveShapeList(TPrimitiveShapeList&& shapes) {
  if (Properties< SLdrTouch >().mTouchBoundsSource == kTBS_Component) {
    mShapes = rstl::move(shapes);
    mTouchBoundsOutdated = true;
  }
}

bool CTouchGOC::IsAlwaysToucher() const { return mFilter.IsValid(); }

bool CTouchGOC::HasFilter(const CDataEnumBitField& filters) const {
  const CDataEnumValue& filter = Properties< SLdrTouch >().xd8_;
  return filter.IsValid() && filters.IsBitSet(filter);
}

bool CTouchGOC::HasFilter(const CDataEnumValue& filter) const { return filter == mFilter; }

COMPONENT_CONSTRUCT(CTouchGOC)
COMPONENT_SIZE(CTouchGOC)

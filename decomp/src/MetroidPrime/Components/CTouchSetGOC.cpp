#include "MetroidPrime/Components/CTouchSetGOC.hpp"

#include "Kyoto/CGuid.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTouchSet.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CAABoxShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CCappedCylinderShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CCapsuleShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/COBBoxShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CSphereShapeData.hpp"
#include "rstl/new.hpp"
#include "rstl/reserve_more.hpp"

COMPONENT_CASTS_SOURCE(CTouchSetGOC, 0x502506d6)

COMPONENT_TYPE_SOURCE(CTouchSetGOC, 0x502506d6)

void CTouchSetGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CTouchSetGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  CTouchableBaseGOC::OnActivationStateChange(mgr, msg);
}

void CTouchSetGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CTouchSetGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  CTouchableBaseGOC::OnAction_Delete(mgr, msg);
}

CTouchSetGOC::CTouchSetGOC(SGOComponentInfo& info)
: CTouchableBaseGOC(info, static_cast< const SLdrTouchSet& >(*info.mProperties).mCommonTouchData)
, mIsIgnoringEntity()
, mRemoveEntityFromIgnoreList()
, mGetDamageInfo()
, mGetIgnoreOtherEntityTime()
, mTouchBounds(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f)) {}

CTouchSetGOC::~CTouchSetGOC() {}

CTouchSetGOC* CTouchSetGOC::CreateTouchSet(CStateManager& mgr, CEntityGOC& entity, const SLdrTouchSet& properties) {
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  rstl::vector< SConnection, SScriptAllocator > connections;
  SScriptLinkList links;
  SLdrTouchSet* const copy = NEW SLdrTouchSet();
  SLdrCommonTouchData::DeepCopyTo(properties.mCommonTouchData, copy->mCommonTouchData);
  rstl::auto_ptr< const SGOComponentProperties > owned(copy);
  SGOComponentInfo info(id, kInvalidEditorId, entity.GetAreaAssetId(), SGOComponentInfo::kAOC_Yes, rstl::move(connections),
                        rstl::move(links), rstl::move(owned));
  CTouchSetGOC* const added = NEW CTouchSetGOC(info);
  if (added != nullptr) {
    mgr.ObjectManager().RegisterComponent(*added);
    entity.AddComponentRequest(mgr, *added);
  }
  return added;
}

NGeneration::EResetResult CTouchSetGOC::ResetForGeneration(CStateManager& mgr,
                                                           const NGeneration::SGenerateOptions& options) {
  return NGeneration::EResetResult(0);
}

void CTouchSetGOC::MovePrimitiveShape(int index, const CVector3f& center, float scale, const IPrimitiveShape& shape) {
  IPrimitiveShapeData* const data = mShapes[index].get();
  if (data == nullptr) {
    return;
  }
  switch (uint(data->GetTypedefInterfaceType())) {
  case 0x6ede23e6: {
    CSphere& sphere = static_cast< CSphereShapeData* >(data)->Sphere();
    sphere.SetCenter(center);
    if (shape.GetShapeType() == IPrimitiveShape::kST_Sphere) {
      sphere.SetRadius(static_cast< const CSphereShape& >(shape).GetRadius());
    }
    break;
  }
  case 0x80da4f71:
    static_cast< CAABoxShapeData* >(data)->SetCenter(center);
    break;
  case 0xcef3fcf1:
    static_cast< COBBoxShapeData* >(data)->SetOBBox(static_cast< const COBBoxShape& >(shape).GetBox());
    break;
  case 0x06c7e0ae: {
    CCappedCylinderShape& cylinder = static_cast< CCappedCylinderShapeData* >(data)->Shape();
    cylinder.SetTransform(static_cast< const CCappedCylinderShape& >(shape).GetTransform());
    if (shape.GetShapeType() == IPrimitiveShape::kST_CappedCylinder) {
      cylinder.Cylinder().SetRadius(cylinder.GetCylinder().GetRadius() * scale);
    }
    break;
  }
  case 0x32fa4c2d: {
    CCapsuleShape& capsule = static_cast< CCapsuleShapeData* >(data)->Shape();
    const CCapsuleShape& from = static_cast< const CCapsuleShape& >(shape);
    capsule.SetTransform(from.GetTransform());
    if (shape.GetShapeType() == IPrimitiveShape::kST_Capsule) {
      capsule.Capsule() = from.GetCapsule();
      capsule.Capsule().SetRadius(from.GetCapsule().GetRadius() * scale);
    }
    break;
  }
  }
}

void CTouchSetGOC::SetBoundingBox(const CAABox& bounds) {}

CAABox CTouchSetGOC::GetTouchBounds(const CStateManager& mgr) const { return mTouchBounds; }

rstl::optional_object< CAABox > CTouchSetGOC::GetOverrideTouchBounds(const CStateManager& mgr) const {
  return rstl::optional_object< CAABox >();
}

const TPrimitiveShapeList& CTouchSetGOC::GetPrimitiveShapeList() const { return mShapes; }

void CTouchSetGOC::Touch(CStateManager& mgr, ITouchableGOC& other) { mTouched.Send(mgr, *this, other); }

rstl::single_ptr< ISlot > CTouchSetGOC::ConnectTouchCallback(
    const TFunctorR< void, CStateManager&, ITouchableGOC&, ITouchableGOC& >& callback) {
  return mTouched.Connect(callback);
}

void CTouchSetGOC::ConnectOverrideTouchBoundsFunctor(
    const TFunctorR< const rstl::optional_object< CAABox >, const CStateManager& >& functor) {}

void CTouchSetGOC::NotifyAction(CStateManager& mgr, const CGameObjectComponent& component, ENotifyAction action,
                                const CDataEnumValue& filter) {}

bool CTouchSetGOC::IsIgnoringEntity(TUniqueId id) const { return mIsIgnoringEntity ? mIsIgnoringEntity(id) : false; }

void CTouchSetGOC::RemoveFromIgnoreList(TUniqueId id) const {
  if (mRemoveEntityFromIgnoreList) {
    mRemoveEntityFromIgnoreList(id);
  }
}

rstl::optional_object< CDamageInfo > CTouchSetGOC::GetOptionalDamageInfo() const {
  return mGetDamageInfo ? mGetDamageInfo() : rstl::optional_object< CDamageInfo >();
}

float CTouchSetGOC::GetIgnoreEntityOnContactTime() const {
  return mGetIgnoreOtherEntityTime ? mGetIgnoreOtherEntityTime() : 0.f;
}

void CTouchSetGOC::ConnectIsIgnoringEntityFunctor(const TFunctorR< const bool, const TUniqueId >& functor) {
  mIsIgnoringEntity = functor;
}

void CTouchSetGOC::ConnectRemoveEntityFromIgnoreListFunctor(const TFunctorR< void, const TUniqueId >& functor) {
  mRemoveEntityFromIgnoreList = functor;
}

void CTouchSetGOC::ConnectGetDamageInfoFunctor(const TFunctorR< const rstl::optional_object< CDamageInfo > >& functor) {
  mGetDamageInfo = functor;
}

void CTouchSetGOC::ConnectGetIgnoreOtherEntityTimeFunctor(const TFunctorR< const float >& functor) {
  mGetIgnoreOtherEntityTime = functor;
}

int CTouchSetGOC::AddPrimitiveShape(const rstl::ncrc_ptr< IPrimitiveShapeData >& shape) {
  rstl::reserve_more(mShapes, 1);
  mShapes.push_back(shape);
  return mShapes.size() - 1;
}

void CTouchSetGOC::ClearPrimitiveShapes(const CStateManager& mgr) {
  mShapes.clear();
  RecalculatePrimitiveShapeBounds(mgr);
}

void CTouchSetGOC::RecalculatePrimitiveShapeBounds(const CStateManager& mgr) {
  if (mShapes.empty()) {
    const CVector3f& position = EntityGOC()->Placement().mTranslation;
    mTouchBounds = CAABox(position, position);
  } else {
    mTouchBounds = NTouchableUtils::CalculatePrimitiveShapesBoundingBox(
        mShapes, NTouchableUtils::SShapeTransformData(CTransform4f::skIdentity));
  }
}

const CTransform4f& CTouchSetGOC::GetTouchableObjectTransform() const { return CTransform4f::skIdentity; }

const CVector3f& CTouchSetGOC::GetTouchableObjectScale() const { return CVector3f::skOneVector; }

COMPONENT_CONSTRUCT(CTouchSetGOC)
COMPONENT_SIZE(CTouchSetGOC)

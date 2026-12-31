#include "MetroidPrime/Components/CPoiObjectGOC.hpp"

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPoiObject.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CAABoxShapeData.hpp"

static const CVector3f skSize(0.1f, 0.1f, 0.1f);
static const CGuid skPoiObjectLookup(0x424ea566, 0xe6f4, 0x4c65, 0x8e, 0x6b, 0xe6, 0xcd, 0xe8, 0xa1, 0xe7, 0x53);

COMPONENT_CASTS_SOURCE(CPoiObjectGOC, 0xce22001e)

COMPONENT_TYPE_SOURCE(CPoiObjectGOC, 0xce22001e)

COMPONENT_INTERFACE_SOURCE(CPoiObjectGOC, 0xce22001e)

void CPoiObjectGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CPoiObjectGOC::CPoiObjectGOC(SGOComponentInfo& info)
: CGameObjectComponent((info.mActive = static_cast< const SLdrPoiObject& >(*info.mProperties).x80_, info))
, mThinkSlot(*this, &CPoiObjectGOC::Think)
, mVelocity(CVector3f::skZeroVector)
, mLastPosition(CVector3f::skZeroVector) {}

CPoiObjectGOC::~CPoiObjectGOC() {}

void CPoiObjectGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  const CAABox box(skSize * -0.5f, skSize * 0.5f);
  mShapes.clear();
  mShapes.reserve(1);
  mShapes.push_back(rstl::make_ncrc_ptr< CAABoxShapeData >(box));
}

void CPoiObjectGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkState();
  if (IsReallyActive()) {
    AddToSpatialLookup(mgr);
  }
}

void CPoiObjectGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateThinkState();
  if (IsReallyActive()) {
    AddToSpatialLookup(mgr);
  } else {
    RemoveFromSpatialLookup();
  }
}

void CPoiObjectGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  if (IsReallyActive()) {
    RemoveFromSpatialLookup();
  }
}

void CPoiObjectGOC::Think(CStateManager& mgr, float dt) {
  if (dt > 0.f) {
    const CVector3f moved = EntityGOC()->Placement().mTranslation - mLastPosition;
    mVelocity = moved * ReciprocalEstimateF(dt);
    mLastPosition = EntityGOC()->Placement().mTranslation;
  }
}

void CPoiObjectGOC::UpdateThinkState() {
  mThinkSlot.SetActive(IsReallyActive() && Properties< SLdrPoiObject >().x81_);
  mLastPosition = EntityGOC()->Placement().mTranslation;
}

void CPoiObjectGOC::AddToSpatialLookup(CStateManager& mgr) {
  if (mLookupHandle.valid() || mShapes.empty()) {
    return;
  }
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  mLookupHandle = mgr.GameData()->GetComponentSpatialLookupManager()->AddComponent(
      skPoiObjectLookup, GetUniqueId(), EntityGOC()->GetAreaId(), &mShapes, placement.mTransform, placement.mScale);
  mThinkSlot.SetActive(mLookupHandle.valid());
}

void CPoiObjectGOC::RemoveFromSpatialLookup() {
  mLookupHandle.clear();
}

COMPONENT_CONSTRUCT(CPoiObjectGOC)
COMPONENT_SIZE(CPoiObjectGOC)

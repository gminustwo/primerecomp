#include "MetroidPrime/Components/CPOIRoomControllerGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CModConGOC.hpp"
#include "MetroidPrime/Components/CRoomControllerGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPOIRoomController.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/IPrimitiveShapeData.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_ModCon = {0xb659df34};
static const NScriptMsg::EScriptLink skSL_RoomController = {0x18ac3c28};
static const EComponentInterfaceType skModConInterface = EComponentInterfaceType(0x451740eb);
static const EComponentInterfaceType skRoomControllerInterface = EComponentInterfaceType(0x83cc17aa);

COMPONENT_CASTS_SOURCE(CPOIRoomControllerGOC, 0x5b5fb670)

COMPONENT_TYPE_SOURCE(CPOIRoomControllerGOC, 0x5b5fb670)

COMPONENT_INTERFACE_SOURCE(CPOIRoomControllerGOC, 0x5b5fb670)

void CPOIRoomControllerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CPOIRoomControllerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CPOIRoomControllerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CPOIRoomControllerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CPOIRoomControllerGOC::CPOIRoomControllerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CPOIRoomControllerGOC::Think)
, mRoomController(kInvalidUniqueId)
, mModCon(kInvalidUniqueId)
, mIsLoaded(0)
, mIsInside(0)
, mState(kRS_Unloaded)
, mWanted(kRS_Unloaded)
, x98_(CTransform4f::skIdentity)
, mShapeTransform(CTransform4f::skIdentity) {}

CPOIRoomControllerGOC::~CPOIRoomControllerGOC() {}

void CPOIRoomControllerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (const CModConGOC* const modCon = CModConGOC::CastToPtr(mgr.ObjectManager().ComponentById(
          FindLinkedComponent(mgr.GetObjectManager(), skSL_ModCon, skModConInterface)))) {
    mModCon = modCon->GetUniqueId();
  }
  if (const CRoomControllerGOC* const room = CRoomControllerGOC::CastToPtr(mgr.ObjectManager().ComponentById(
          FindLinkedComponent(mgr.GetObjectManager(), skSL_RoomController, skRoomControllerInterface)))) {
    mRoomController = room->GetUniqueId();
  }
  mShapeTransform.mTransform = EntityGOC()->Placement().mTransform;
  mShapeTransform.mScale = EntityGOC()->Placement().mScale;
  BuildPrimitiveShapes();
}

void CPOIRoomControllerGOC::BuildPrimitiveShapes() {
  const SLdrPOIRoomController& properties = Properties< SLdrPOIRoomController >();
  if (properties.x8_.get() != nullptr) {
    const rstl::auto_ptr< IPrimitiveShapeData > shape =
        IPrimitiveShapeData::BuildFromScriptData(InterfaceOf< SLdrIPrimitiveShapeData >(properties.x8_));
    mShape = shape.owns() ? rstl::ncrc_ptr< IPrimitiveShapeData >(shape.release())
                          : rstl::ncrc_ptr< IPrimitiveShapeData >();
  }
}

void CPOIRoomControllerGOC::Think(CStateManager& mgr, float dt) {
  const SLdrPOIRoomController& properties = Properties< SLdrPOIRoomController >();
  float distanceSquared = 0.f;
  if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
    const CVector3f position = player->Placement().mTranslation;
    CVector3f closest = EntityGOC()->Placement().mTranslation;
    if (mShape.get() != nullptr) {
      NTouchableUtils::GetClosestPositionOnShape(*EntityGOC(), *mShape, position, &closest);
    }
    distanceSquared = (position - closest).MagSquared();
  }
  if (distanceSquared <= properties.x18_ * properties.x18_) {
    mIsInside = 1;
    mWanted = kRS_Loaded;
  } else if (distanceSquared >= properties.x1c_ * properties.x1c_) {
    mIsInside = 0;
    mWanted = kRS_Unloaded;
  }
  if (mState != mWanted) {
    if (mWanted == kRS_Loaded && mState == kRS_Unloaded) {
      if (CRoomControllerGOC* const room =
              CRoomControllerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mRoomController))) {
        room->RequestLoadRoom(mgr);
        mState = kRS_Loading;
      }
    }
    if (mWanted == kRS_Loaded && mState == kRS_Loading) {
      if (const CRoomControllerGOC* const room =
              CRoomControllerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mRoomController))) {
        if (room->GetAreaLoaded(mgr)) {
          mState = kRS_Loaded;
        }
      }
    }
    if (mWanted == kRS_Unloaded && mState == kRS_Loaded) {
      if (CRoomControllerGOC* const room =
              CRoomControllerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mRoomController))) {
        room->RequestUnloadRoom(mgr);
        mState = kRS_Unloading;
      }
    }
    if (mWanted == kRS_Unloaded && mState == kRS_Unloading) {
      if (const CRoomControllerGOC* const room =
              CRoomControllerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mRoomController))) {
        if (room->GetAreaUnloaded(mgr)) {
          mState = kRS_Unloaded;
        }
      }
    }
  }
  mIsLoaded = mState == kRS_Loaded;
  if (CModConGOC* const modCon = CModConGOC::CastToPtr(mgr.ObjectManager().ComponentById(mModCon))) {
    modCon->SetShouldRender(mIsLoaded == 0);
  }
}

COMPONENT_CONSTRUCT(CPOIRoomControllerGOC)
COMPONENT_SIZE(CPOIRoomControllerGOC)

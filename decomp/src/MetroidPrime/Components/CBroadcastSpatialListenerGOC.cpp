#include "MetroidPrime/Components/CBroadcastSpatialListenerGOC.hpp"

#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBroadcastSpatialListener.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"

static NScriptMsg::EScriptAction skReceiveBroadcast = {0x5b1df501};
static NScriptMsg::EScriptEvent skReceived = {0xdb7ff571};
static NScriptMsg::EScriptEvent skReceivedTagged = {0x3a8c4ea0};

COMPONENT_CASTS_SOURCE(CBroadcastSpatialListenerGOC, 0xef9abe4)

COMPONENT_TYPE_SOURCE(CBroadcastSpatialListenerGOC, 0xef9abe4)

void CBroadcastSpatialListenerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x5b1df501:
    OnAction_ReceiveBroadcast(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  }
}

CBroadcastSpatialListenerGOC::CBroadcastSpatialListenerGOC(SGOComponentInfo& info)
: IBroadcastListenerGOC(info)
, mTransformChangedCallbackSlot(*this, &CBroadcastSpatialListenerGOC::TransformChangedCallback) {}

CBroadcastSpatialListenerGOC::~CBroadcastSpatialListenerGOC() {}

NScriptMsg::EScriptAction CBroadcastSpatialListenerGOC::GetReceiveBroadcastAction() {
  return skReceiveBroadcast;
}

void CBroadcastSpatialListenerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  RemoveFromSpatialLookup();
  mTransformChangedCallbackSlot.Disconnect();
}

void CBroadcastSpatialListenerGOC::OnAction_ReceiveBroadcast(CStateManager& mgr, const CScriptMsg& msg,
                                                             const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    DoBroadcast(mgr, payload.mValue, msg.GetOriginator());
  }
}

void CBroadcastSpatialListenerGOC::TransformChangedCallback(const CEntityGOC& entity) {
  if (mHandle.valid()) {
    const TPrimitiveShapeList* const shapes = mShapes.empty() ? nullptr : &mShapes;
    mHandle->Update(shapes, entity.Placement().mTransform, entity.Placement().mScale);
  }
}

void CBroadcastSpatialListenerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  RefreshPrimitiveShapeList();
  EntityGOC()->TransformSignal().Connect(mTransformChangedCallbackSlot);
  if (IsReallyActive()) {
    AddToSpatialLookup(mgr);
  }
}

void CBroadcastSpatialListenerGOC::RefreshPrimitiveShapeList() {
  NTouchableUtils::BuildPrimitiveShapeList(Properties< SLdrBroadcastSpatialListener >().x38_, *EntityGOC(),
                                           EntityGOC()->Placement().mScale, mShapes);
}

void CBroadcastSpatialListenerGOC::AddToSpatialLookup(CStateManager& mgr) {
  const CObjectId kind = Properties< SLdrBroadcastSpatialListener >().x8_;
  if (!mHandle.valid()) {
    const CEntityGOC& entity = *EntityGOC();
    if (kind != CObjectId::Invalid()) {
      const TPrimitiveShapeList* const shapes = mShapes.empty() ? nullptr : &mShapes;
      mHandle = mgr.GameData()->GetComponentSpatialLookupManager()->AddComponent(
          kind, GetUniqueId(), entity.GetAreaId(), shapes, entity.Placement().mTransform, entity.Placement().mScale);
    }
  }
  mTransformChangedCallbackSlot.SetActive(true);
}

void CBroadcastSpatialListenerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    AddToSpatialLookup(mgr);
  } else {
    RemoveFromSpatialLookup();
  }
}

void CBroadcastSpatialListenerGOC::RemoveFromSpatialLookup() {
  mHandle.clear();
  mTransformChangedCallbackSlot.SetActive(false);
}

void CBroadcastSpatialListenerGOC::DoBroadcast(CStateManager& mgr, const CDataEnumValue& tag,
                                               const NScriptMsg::SOriginator& originator) {
  const CDataEnumValue& wanted = Properties< SLdrBroadcastSpatialListener >().x30_;
  if (!wanted.IsValid() || wanted == tag) {
    QueueScriptMsgs(skReceived, mgr);
  }
  const SConnectionRange connections = GetConnectionRange(skReceivedTagged, ETypedefInterfaceType(-0x59d5ecc3));
  SConnectionRange::const_iterator connection = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; connection != end; ++connection) {
    const CDataEnumValue& value =
        static_cast< const SLdrDataEnumValueEventCriteria& >(*connection->mCriteria).x8_;
    if (value == tag || !value.IsValid()) {
      QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

COMPONENT_CONSTRUCT(CBroadcastSpatialListenerGOC)
COMPONENT_SIZE(CBroadcastSpatialListenerGOC)

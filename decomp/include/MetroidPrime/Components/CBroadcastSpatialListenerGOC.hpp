#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IBroadcastListenerGOC.hpp"
#include "MetroidPrime/NComponentSpatialLookup.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;

class CBroadcastSpatialListenerGOC : public IBroadcastListenerGOC {
public:
  COMPONENT_CASTS(CBroadcastSpatialListenerGOC);

  CBroadcastSpatialListenerGOC(SGOComponentInfo& info);
  ~CBroadcastSpatialListenerGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ReceiveBroadcast(CStateManager& mgr, const CScriptMsg& msg,
                                 const SLdrDataEnumValueActionPayload& payload);


  static NScriptMsg::EScriptAction GetReceiveBroadcastAction();
  void TransformChangedCallback(const CEntityGOC& entity);

private:
  void RefreshPrimitiveShapeList();
  void AddToSpatialLookup(CStateManager& mgr);
  void RemoveFromSpatialLookup();
  void DoBroadcast(CStateManager& mgr, const CDataEnumValue& tag, const NScriptMsg::SOriginator& originator);

  TPrimitiveShapeList mShapes;
  rstl::optional_object< NComponentSpatialLookup::CComponentHandle > mHandle;
  TTransformSignal::slot mTransformChangedCallbackSlot;
};
CHECK_SIZEOF(CBroadcastSpatialListenerGOC, 0x100);

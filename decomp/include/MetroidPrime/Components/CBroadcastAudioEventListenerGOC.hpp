#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IBroadcastListenerGOC.hpp"
#include "MetroidPrime/NComponentSpatialLookup.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CDataEnumValue;
struct SLdrDataEnumValueActionPayload;

// Hears what a CBroadcastAudioEventGOC tells. The names of the fields are guesses.
class CBroadcastAudioEventListenerGOC : public IBroadcastListenerGOC {
public:
  COMPONENT_CASTS(CBroadcastAudioEventListenerGOC);

  CBroadcastAudioEventListenerGOC(SGOComponentInfo& info);
  ~CBroadcastAudioEventListenerGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ReceiveEventEnded(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_ReceiveEventStarted(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_ReceiveEventTriggered(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);

  void TransformChangedCallback(const CEntityGOC& entity);

  static NScriptMsg::EScriptAction GetReceiveEventStartedAction();
  static NScriptMsg::EScriptAction GetReceiveEventEndedAction();
  static NScriptMsg::EScriptAction GetReceiveEventTriggeredAction();

  void RefreshPrimitiveShapeList();
  void AddToSpatialLookup(CStateManager& mgr);
  void RemoveFromSpatialLookup();
  bool MatchEvent(const CDataEnumValue& event);
  // Everybody linked to the first event, and those linked to the second that want this value.
  void OnBroadcast(CStateManager& mgr, const CDataEnumValue& event, const NScriptMsg::SOriginator& originator,
                   NScriptMsg::EScriptEvent scriptEvent, NScriptMsg::EScriptEvent criteriaEvent);

private:
  TPrimitiveShapeList mShapes;
  rstl::optional_object< NComponentSpatialLookup::CComponentHandle > mHandle;
  TTransformSignal::slot mTransformChangedCallbackSlot;
  int mStartedCount;
};
CHECK_SIZEOF(CBroadcastAudioEventListenerGOC, 0x140);

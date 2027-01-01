#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NComponentSpatialLookup.hpp"
#include "MetroidPrime/NMIDIResponderUtil.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIReceiver.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CMIDIReceiverGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CMIDIReceiverGOC);

  CMIDIReceiverGOC(SGOComponentInfo& info);
  ~CMIDIReceiverGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableReception(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableReception(CStateManager& mgr, const CScriptMsg& msg);

  void TransformChangedCallback(const CEntityGOC& entity);
  void AddToSpatialLookup(CStateManager& mgr);
  void RemoveFromSpatialLookup();
  void Enter(CStateManager& mgr);
  void Leave(CStateManager& mgr);
  void ProcessChannelMessage(CStateManager& mgr, const CMIDIEvent& event);
  void ProcessSystemMessage(CStateManager& mgr, const CMIDIEvent& event);
  void ProcessMetaMessages(CStateManager& mgr, const CAudioMIDI::CMetaMessage& message);
  inline uint GetReceiverId() const { return Properties< SLdrMIDIReceiver >().x8_.GetId(); } // the name is a guess

private:
  void QueueNoteMsgs(CStateManager& mgr, const CMIDIEvent& event, NScriptMsg::EScriptEvent conditional,
                     const rstl::rc_ptr< const SLdrActionPayload >& payload, const NScriptMsg::SOriginator& originator);

  TPrimitiveShapeList mShapes;
  NMIDIResponderUtil::CResponderList mResponders;
  bool mReceiving;
  rstl::optional_object< NComponentSpatialLookup::CComponentHandle > mLookupHandle;
  TTransformSignal::slot mTransformChangedCallbackSlot;
};
CHECK_SIZEOF(CMIDIReceiverGOC, 0x100);

#pragma once

#include "Kyoto/Audio/CAudioManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IBroadcasterGOC.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAudioSoundEffectEvent;
class CDataEnumValue;
struct SLdrDataEnumValueActionPayload;

// Tells the listeners in its shapes when a sound's event starts, ends or happens. The names of the fields are guesses.
class CBroadcastAudioEventGOC : public IBroadcasterGOC {
public:
  COMPONENT_CASTS(CBroadcastAudioEventGOC);

  CBroadcastAudioEventGOC(SGOComponentInfo& info);
  ~CBroadcastAudioEventGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_BroadcastStopEvent(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_BroadcastTriggerEvent(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_StopBroadcasting(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartBroadcasting(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_BroadcastStartEvent(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);

  void RefreshPrimitiveShapeLists();
  void ConnectListenerCallback();
  void DisconnectListenerCallback();
  void DoNotifications(CStateManager& mgr, const NScriptMsg::SOriginator& originator, const CDataEnumValue& event,
                       CAudioManager::ESoundEventEvent what);
  void SoundEffectEventCallback(const CAudioSoundEffectEvent& event, CAudioManager::ESoundEventEvent what);
  void DoBroadcast(CStateManager& mgr, const NScriptMsg::SOriginator& originator, const CDataEnumValue& event,
                   NScriptMsg::EScriptAction action, NScriptMsg::EScriptEvent scriptEvent);
  void DoCriteriaEvents(CStateManager& mgr, const NScriptMsg::SOriginator& originator, const CDataEnumValue& event,
                        NScriptMsg::EScriptEvent scriptEvent);

private:
  NScriptMsg::SOriginator OriginatorFor(const CScriptMsg& msg) const; // always inlined; the name is a guess

  TPrimitiveShapeList mShapes;
  bool mBroadcasting;
  rstl::single_ptr< ISlot > mListener;
  rstl::weak_ptr< CStateManager > mStateManager;
};
CHECK_SIZEOF(CBroadcastAudioEventGOC, 0xc0);

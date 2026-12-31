#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CAudioMIDIStepSequencer.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CMIDISequenceListV2.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NMIDIResponderUtil.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Plays a song of its own, by itself or one step at a time, for the components that listen to it.
class CMIDISequenceGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CMIDISequenceGOC);

  CMIDISequenceGOC(SGOComponentInfo& info);
  ~CMIDISequenceGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Pause(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Step(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  rstl::single_ptr< ISlot > RegisterMIDIChannelCallback(CStateManager& mgr, float offset, uint channel,
                                                        TFunctorR< void, CStateManager&, const CMIDIEvent& > callback);
  rstl::single_ptr< ISlot > RegisterMIDISystemCallback(CStateManager& mgr, float offset, ESequenceRhythm rhythm,
                                                       TFunctorR< void, CStateManager&, const CMIDIEvent& > callback);
  CMIDIEvent GetLastEvent(float offset, uint channel, CMIDIEvent::EType type) const;
  void RegisterCallbacks(CStateManager& mgr);
  void ClearCallbacks();
  void OnMIDIStep(void* context, const CMIDIEvent& event);
  void OnMIDIEvent(CStateManager& mgr, const CMIDIEvent& event);
  void OnNoteOn(CStateManager& mgr, float time, const CAudioMIDI::SNote& note);
  void OnNoteOff(CStateManager& mgr, float time, const CAudioMIDI::SNote& note);
  void OnSystemEvent(CStateManager& mgr, const CMIDIEvent& event);
  void OnRhythmEvent(CStateManager& mgr, const CMIDIEvent& event);
  void QueueCriteriaMsg(CStateManager& mgr, NScriptMsg::EScriptEvent event, const CAudioMIDI::SNote& note);

private:
  inline bool IsPlaying() const { return mSequences.GetState() == CMIDISequenceListV2::kS_Playing; }

  TFrameSignal::slot mThinkSlot;
  NMIDIResponderUtil::CResponderList mResponders;
  CObjectId mMIDI;
  uint mMusicTrack; // whose time it goes by; none is its own
  float mOffset;
  bool mStarted;
  rstl::single_ptr< ISlot > mSystemConnection;
  rstl::single_ptr< ISlot > mChannelConnection;
  CMIDISequenceListV2 mSequences;
  TFunctorR< void, void*, const CMIDIEvent& > mStepCallback;
  CAudioMIDIStepSequencer mStepSequencer;
};
CHECK_SIZEOF(CMIDISequenceGOC, 0x180);

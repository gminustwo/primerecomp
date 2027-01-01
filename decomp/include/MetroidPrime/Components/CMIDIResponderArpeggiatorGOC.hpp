#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/CArpeggiator.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IMIDIResponderGOC.hpp"
#include "MetroidPrime/NMIDIResponderUtil.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrArpeggiatorModeActionPayload;
struct SLdrIntActionPayload;
struct SLdrSequenceRhythmActionPayload;

class CMIDIResponderArpeggiatorGOC : public IMIDIResponderGOC {
public:
  COMPONENT_CASTS(CMIDIResponderArpeggiatorGOC);

  CMIDIResponderArpeggiatorGOC(SGOComponentInfo& info);
  ~CMIDIResponderArpeggiatorGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void Enter(CStateManager& mgr, TUniqueId id) override;
  void Leave(CStateManager& mgr, TUniqueId id) override;
  void ProcessChannelMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) override;
  void ProcessSystemMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) override;
  void ProcessMetaMessages(CStateManager& mgr, TUniqueId id, const CAudioMIDI::CMetaMessage& message) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Enable(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetMode(CStateManager& mgr, const CScriptMsg& msg, const SLdrArpeggiatorModeActionPayload& payload);
  void OnAction_SetRhythm(CStateManager& mgr, const CScriptMsg& msg, const SLdrSequenceRhythmActionPayload& payload);
  void OnAction_Step(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Disable(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetRepeats(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_ReleaseKeys(CStateManager& mgr, const CScriptMsg& msg);

  void StopLastNote(CStateManager& mgr);

  void ResetEverything(CStateManager& mgr);

  void Step(CStateManager& mgr);

  void StartNote(CStateManager& mgr, CAudioMIDI::SNote& note);

private:
  NMIDIResponderUtil::CResponderList mResponders;
  NMIDIResponderUtil::CNoteLatch mLatch;
  ESequenceRhythm mRhythm;
  CRandom16 mRandom;
  bool mEnabled;
  rstl::single_ptr< CArpeggiator > mArpeggiator;
  CAudioMIDI::SNote mLastNote;
};
CHECK_SIZEOF(CMIDIResponderArpeggiatorGOC, 0x180);

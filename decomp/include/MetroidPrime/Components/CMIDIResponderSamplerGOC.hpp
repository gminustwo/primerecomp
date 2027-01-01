#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IMIDIResponderGOC.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrMIDIChannelActionPayload;

// Plays the notes of a song, or of one of its channels, with samplers.
class CMIDIResponderSamplerGOC : public IMIDIResponderGOC {
public:
  COMPONENT_CASTS(CMIDIResponderSamplerGOC);

  CMIDIResponderSamplerGOC(SGOComponentInfo& info);
  ~CMIDIResponderSamplerGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void Enter(CStateManager& mgr, TUniqueId id) override;
  void Leave(CStateManager& mgr, TUniqueId id) override;
  void ProcessChannelMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) override;
  void ProcessSystemMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) override;

  void OnAction_SetChannel(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDIChannelActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SendChannelEventToLinkedGOCs(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) const;
  void SendSystemEventToLinkedGOCs(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) const;

private:
  rstl::vector< TUniqueId > mSamplers;
  uint mChannel; // 0 for all
};
CHECK_SIZEOF(CMIDIResponderSamplerGOC, 0x80);

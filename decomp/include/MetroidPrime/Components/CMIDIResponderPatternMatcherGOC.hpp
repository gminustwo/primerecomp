#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IMIDIResponderGOC.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// // Gives the notes and beats of a song to pattern matchers.
class CMIDIResponderPatternMatcherGOC : public IMIDIResponderGOC {
public:
  COMPONENT_CASTS(CMIDIResponderPatternMatcherGOC);

  CMIDIResponderPatternMatcherGOC(SGOComponentInfo& info);
  ~CMIDIResponderPatternMatcherGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  // It has more virtual functions, not declared yet: EnterER, LeaveER, ProcessChannelMessageER, ProcessSystemMessageER, ProcessMetaMessagesER.

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void ProcessChannelMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) override;

  void ProcessSystemMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) override;

  void SendChannelEventToLinkedGOCs(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) const;

  void SendSystemEventToLinkedGOCs(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) const;

private:
  rstl::vector< TUniqueId > mMatchers;
};
CHECK_SIZEOF(CMIDIResponderPatternMatcherGOC, 0x80);

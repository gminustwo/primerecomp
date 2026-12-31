#include "MetroidPrime/Components/IMIDIResponderGOC.hpp"

COMPONENT_INTERFACE_SOURCE(IMIDIResponderGOC, 0xce6f658)

void IMIDIResponderGOC::Enter(CStateManager& mgr, TUniqueId id) {}

void IMIDIResponderGOC::Leave(CStateManager& mgr, TUniqueId id) {}

void IMIDIResponderGOC::ProcessMetaMessages(CStateManager& mgr, TUniqueId id, const CAudioMIDI::CMetaMessage& message) {
}

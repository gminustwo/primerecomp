#include "MetroidPrime/FSM/CFSMParameterEnum.hpp"

#include "Kyoto/Streams/CInputStream.hpp"

CFSMParameterEnum::CFSMParameterEnum(uint parameter, int value) : mParameter(parameter), mValue(value) {}

CFSMParameterEnum::CFSMParameterEnum(CInputStream& in) : mParameter(in.ReadUint32()), mValue(in.ReadInt32()) {}

// The game has it on its own as well.
__attribute__((used, optnone)) static void MakeDefault() { CFSMParameterEnum(); }

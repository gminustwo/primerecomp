// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRelayConditionalTest.hpp"

SLdrRelayConditionalTest::SLdrRelayConditionalTest()
: mPlayerItem(CDataEnumValue::Invalid())
, mEnvironmentVar1()
, mEnvironmentVar2()
, mRelayConditional_BooleanTest(ELdrRelayConditional_BooleanTest(0))
, mInput1(ELdrRelayConditional_Input(0))
, mRelayConditional_ArithmeticTest(ELdrRelayConditional_ArithmeticTest(0))
, mInput2(ELdrRelayConditional_Input(3))
, mAmount(0)
, mRelayConditional_ProductionFlags(ELdrRelayConditional_ProductionFlags(0)) {}

SLdrRelayConditionalTest::~SLdrRelayConditionalTest() {}

void SLdrRelayConditionalTest::Load(SLdrRelayConditionalTest& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x450ee97e:
      to.mPlayerItem = CDataEnumValue(in);
      break;
    case 0x996cc25b:
      to.mEnvironmentVar1 = CGuid(in);
      break;
    case 0xe1b83550:
      to.mEnvironmentVar2 = CGuid(in);
      break;
    case 0x07dbad20:
      to.mRelayConditional_BooleanTest = LdrToEnum_RelayConditional_BooleanTest(in);
      break;
    case 0xd3802722:
      to.mInput1 = LdrToEnum_RelayConditional_Input(in);
      break;
    case 0x4f8c21de:
      to.mRelayConditional_ArithmeticTest = LdrToEnum_RelayConditional_ArithmeticTest(in);
      break;
    case 0x02c55115:
      to.mInput2 = LdrToEnum_RelayConditional_Input(in);
      break;
    case 0x47c63b1d:
      to.mAmount = in.ReadInt32();
      break;
    case 0x1a97faff:
      to.mRelayConditional_ProductionFlags = LdrToEnum_RelayConditional_ProductionFlags(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRelayConditionalTest::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRelayConditionalTest::DeepCopyTo(const SLdrRelayConditionalTest& from, SLdrRelayConditionalTest& to) {
  to.mPlayerItem = from.mPlayerItem;
  to.mEnvironmentVar1 = from.mEnvironmentVar1;
  to.mEnvironmentVar2 = from.mEnvironmentVar2;
  to.mRelayConditional_BooleanTest = from.mRelayConditional_BooleanTest;
  to.mInput1 = from.mInput1;
  to.mRelayConditional_ArithmeticTest = from.mRelayConditional_ArithmeticTest;
  to.mInput2 = from.mInput2;
  to.mAmount = from.mAmount;
  to.mRelayConditional_ProductionFlags = from.mRelayConditional_ProductionFlags;
}

SLdrRelayConditionalTest SLdrRelayConditionalTest::MakeCopy(const SLdrRelayConditionalTest& from) {
  SLdrRelayConditionalTest copy;
  DeepCopyTo(from, copy);
  return copy;
}

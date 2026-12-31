// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAttackManagerTest.hpp"

SLdrAttackManagerTest::SLdrAttackManagerTest()
: x8_(CDataEnumValue::Invalid()) {}

SLdrAttackManagerTest::~SLdrAttackManagerTest() {}

void SLdrAttackManagerTest::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAttackManagerTest::Load(SLdrAttackManagerTest& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7ff687b3:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAttackManagerTest::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAttackManagerTest::DeepCopyTo(const SLdrAttackManagerTest& from, SLdrAttackManagerTest& to) {
  to.x8_ = from.x8_;
}

SLdrAttackManagerTest SLdrAttackManagerTest::MakeCopy(const SLdrAttackManagerTest& from) {
  SLdrAttackManagerTest copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAttackManagerTest);

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGeneratorMP1.hpp"

SLdrGeneratorMP1::SLdrGeneratorMP1()
: mSpawnCount(1)
, mMinScale(1.0f)
, mMaxScale(1.0f)
, mNoReuseFollowers(false)
, mNoInheritXf(false) {}

SLdrGeneratorMP1::~SLdrGeneratorMP1() {}

void SLdrGeneratorMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGeneratorMP1::Load(SLdrGeneratorMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x93a36614:
      SLdrVector_MP1Typedef::Load(to.mOffset, in, context);
      break;
    case 0x47119176:
      to.mSpawnCount = in.ReadInt32();
      break;
    case 0x24cf853a:
      to.mMinScale = in.ReadReal32();
      break;
    case 0x6db2c134:
      to.mMaxScale = in.ReadReal32();
      break;
    case 0x9e93f417:
      to.mNoReuseFollowers = in.ReadBool();
      break;
    case 0xf142120d:
      to.mNoInheritXf = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGeneratorMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x93a36614:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrGeneratorMP1::DeepCopyTo(const SLdrGeneratorMP1& from, SLdrGeneratorMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mOffset, to.mOffset);
  to.mSpawnCount = from.mSpawnCount;
  to.mMinScale = from.mMinScale;
  to.mMaxScale = from.mMaxScale;
  to.mNoReuseFollowers = from.mNoReuseFollowers;
  to.mNoInheritXf = from.mNoInheritXf;
}

SLdrGeneratorMP1 SLdrGeneratorMP1::MakeCopy(const SLdrGeneratorMP1& from) {
  SLdrGeneratorMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGeneratorMP1);

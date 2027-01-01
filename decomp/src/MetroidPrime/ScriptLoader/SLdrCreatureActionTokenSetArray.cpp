// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionTokenSetArray.hpp"

SLdrCreatureActionTokenSetArray::SLdrCreatureActionTokenSetArray()
: x0_(CDataEnumValue::Invalid()) {}

SLdrCreatureActionTokenSetArray::~SLdrCreatureActionTokenSetArray() {}

void SLdrCreatureActionTokenSetArray::Load(SLdrCreatureActionTokenSetArray& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x272225cf:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0xe497311e:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionTokenSetArray::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe497311e:
      NScriptLoader::AddListSize< SLdrCreatureActionTokenSet >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureActionTokenSetArray::DeepCopyTo(const SLdrCreatureActionTokenSetArray& from, SLdrCreatureActionTokenSetArray& to) {
  to.x0_ = from.x0_;
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrCreatureActionTokenSetArray SLdrCreatureActionTokenSetArray::MakeCopy(const SLdrCreatureActionTokenSetArray& from) {
  SLdrCreatureActionTokenSetArray copy;
  DeepCopyTo(from, copy);
  return copy;
}

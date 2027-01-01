// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlSplineMappings.hpp"

SLdrControlSplineMappings::SLdrControlSplineMappings()
: x0_(CStringCRC32(0xffffffff, "")) {}

SLdrControlSplineMappings::~SLdrControlSplineMappings() {}

void SLdrControlSplineMappings::Load(SLdrControlSplineMappings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x15c468c8:
      to.x0_.FromStream(in);
      break;
    case 0x9a7b18f2:
      NScriptLoader::LoadValues(to.x8_, in, context);
      break;
    case 0xd7d555b0:
      NScriptLoader::LoadStructures(to.x30_, in, context);
      break;
    case 0x8fb5a6fb:
      NScriptLoader::LoadValues(to.x58_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlSplineMappings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9a7b18f2:
      NScriptLoader::AddValuesSize< CStringCRC32 >(size, in);
      in.SkipAhead(bytes);
      break;
    case 0xd7d555b0:
      NScriptLoader::AddListSize< SLdrControlSplineMapping >(size, in);
      break;
    case 0x8fb5a6fb:
      NScriptLoader::AddValuesSize< CDataEnumValue >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrControlSplineMappings::DeepCopyTo(const SLdrControlSplineMappings& from, SLdrControlSplineMappings& to) {
  to.x0_ = from.x0_;
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  to.x58_ = from.x58_;
}

SLdrControlSplineMappings SLdrControlSplineMappings::MakeCopy(const SLdrControlSplineMappings& from) {
  SLdrControlSplineMappings copy;
  DeepCopyTo(from, copy);
  return copy;
}

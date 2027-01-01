// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMapping.hpp"

SLdrControlCommandMapping::SLdrControlCommandMapping()
: x0_(CDataEnumValue::Invalid()) {}

SLdrControlCommandMapping::~SLdrControlCommandMapping() {}

void SLdrControlCommandMapping::Load(SLdrControlCommandMapping& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9ff99062:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0xb1040803:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlCommandMapping::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb1040803:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrControlCommandMapping::DeepCopyTo(const SLdrControlCommandMapping& from, SLdrControlCommandMapping& to) {
  to.x0_ = from.x0_;
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrControlCommandMapping SLdrControlCommandMapping::MakeCopy(const SLdrControlCommandMapping& from) {
  SLdrControlCommandMapping copy;
  DeepCopyTo(from, copy);
  return copy;
}

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMasterLayer_MP1Typedef.hpp"

SLdrMasterLayer_MP1Typedef::SLdrMasterLayer_MP1Typedef()
: x0_(CObjectId::Invalid())
, x10_(rstl::string_l("")) {}

SLdrMasterLayer_MP1Typedef::~SLdrMasterLayer_MP1Typedef() {}

void SLdrMasterLayer_MP1Typedef::Load(SLdrMasterLayer_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0d77e617:
      to.x0_ = CObjectId(in);
      break;
    case 0x35164123:
      to.x10_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMasterLayer_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMasterLayer_MP1Typedef::DeepCopyTo(const SLdrMasterLayer_MP1Typedef& from, SLdrMasterLayer_MP1Typedef& to) {
  to.x0_ = from.x0_;
  NScriptLoader::DeepCopy(from.x10_, to.x10_);
}

SLdrMasterLayer_MP1Typedef SLdrMasterLayer_MP1Typedef::MakeCopy(const SLdrMasterLayer_MP1Typedef& from) {
  SLdrMasterLayer_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}

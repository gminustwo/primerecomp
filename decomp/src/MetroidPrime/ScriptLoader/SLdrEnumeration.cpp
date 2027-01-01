// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEnumeration.hpp"

SLdrEnumeration::SLdrEnumeration()
: x8_(CDataEnumValue::Invalid())
, xc_(false)
, xd_(false) {}

SLdrEnumeration::~SLdrEnumeration() {}

void SLdrEnumeration::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrEnumeration::Load(SLdrEnumeration& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8debc3d9:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x89cdd680:
      to.xc_ = in.ReadBool();
      break;
    case 0xbb07f134:
      to.xd_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEnumeration::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrEnumeration::DeepCopyTo(const SLdrEnumeration& from, SLdrEnumeration& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.xd_ = from.xd_;
}

SLdrEnumeration SLdrEnumeration::MakeCopy(const SLdrEnumeration& from) {
  SLdrEnumeration copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrEnumeration);

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBoolean.hpp"

SLdrBoolean::SLdrBoolean()
: x8_(false)
, x9_(false)
, xa_(false)
, xb_(false)
, xc_(false) {}

SLdrBoolean::~SLdrBoolean() {}

void SLdrBoolean::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBoolean::Load(SLdrBoolean& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfeb45495:
      to.x8_ = in.ReadBool();
      break;
    case 0x2e1dc6d4:
      to.x9_ = in.ReadBool();
      break;
    case 0xac3280d4:
      to.xa_ = in.ReadBool();
      break;
    case 0x7e217c6f:
      to.xb_ = in.ReadBool();
      break;
    case 0xda611814:
      to.xc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBoolean::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBoolean::DeepCopyTo(const SLdrBoolean& from, SLdrBoolean& to) {
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
  to.xa_ = from.xa_;
  to.xb_ = from.xb_;
  to.xc_ = from.xc_;
}

SLdrBoolean SLdrBoolean::MakeCopy(const SLdrBoolean& from) {
  SLdrBoolean copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBoolean);

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrReflectionProbe.hpp"

SLdrReflectionProbe::SLdrReflectionProbe()
: x8_(CObjectId::Invalid())
, x40_(1.0f)
, x44_(0)
, x48_(0.0f)
, x4c_(1.0f) {}

SLdrReflectionProbe::~SLdrReflectionProbe() {}

void SLdrReflectionProbe::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrReflectionProbe::Load(SLdrReflectionProbe& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x020e5559:
      to.x8_ = CObjectId(in);
      break;
    case 0x993fa1e1:
      NScriptLoader::LoadTypedefs(to.x18_, in, context);
      break;
    case 0x422b37b8:
      to.x40_ = in.ReadReal32();
      break;
    case 0x0e68307f:
      to.x44_ = in.ReadInt32();
      break;
    case 0x362216cf:
      to.x48_ = in.ReadReal32();
      break;
    case 0xcd8ea2be:
      to.x4c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrReflectionProbe::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x993fa1e1:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrReflectionProbe::DeepCopyTo(const SLdrReflectionProbe& from, SLdrReflectionProbe& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
}

SLdrReflectionProbe SLdrReflectionProbe::MakeCopy(const SLdrReflectionProbe& from) {
  SLdrReflectionProbe copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrReflectionProbe);

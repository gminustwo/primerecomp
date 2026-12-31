// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBeam.hpp"

SLdrBeam::SLdrBeam()
: xc0_(CObjectId::Invalid())
, xd0_(4.0f)
, xd4_(true)
, xd5_(false) {}

SLdrBeam::~SLdrBeam() {}

void SLdrBeam::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBeam::Load(SLdrBeam& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x313ed6e0:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x92539f8f:
      to.x40_.AssignFromStream(in, context.GetArena());
      break;
    case 0x366fbd5e:
      to.x78_.AssignFromStream(in, context.GetArena());
      break;
    case 0x9c257e88:
      to.xb0_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x18e82957:
      to.xc0_ = CObjectId(in);
      break;
    case 0x3ac6d1c6:
      to.xd0_ = in.ReadReal32();
      break;
    case 0xceb003f2:
      to.xd4_ = in.ReadBool();
      break;
    case 0x10ebd86a:
      to.xd5_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBeam::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x313ed6e0:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x92539f8f:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x366fbd5e:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x9c257e88:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrBeam::DeepCopyTo(const SLdrBeam& from, SLdrBeam& to) {
  to.x8_ = from.x8_;
  to.x40_ = from.x40_;
  to.x78_ = from.x78_;
  NScriptLoader::DeepCopy(from.xb0_, to.xb0_);
  to.xc0_ = from.xc0_;
  to.xd0_ = from.xd0_;
  to.xd4_ = from.xd4_;
  to.xd5_ = from.xd5_;
}

SLdrBeam SLdrBeam::MakeCopy(const SLdrBeam& from) {
  SLdrBeam copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBeam);

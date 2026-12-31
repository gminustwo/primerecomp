// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTunableSoundData.hpp"

SLdrTunableSoundData::SLdrTunableSoundData()
: x0_(CObjectId::Invalid())
, xb8_(false) {}

SLdrTunableSoundData::~SLdrTunableSoundData() {}

void SLdrTunableSoundData::Load(SLdrTunableSoundData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x91b94311:
      to.x0_ = CObjectId(in);
      break;
    case 0x13d57890:
      to.x10_.AssignFromStream(in, context.GetArena());
      break;
    case 0x0d28ac5d:
      to.x48_.AssignFromStream(in, context.GetArena());
      break;
    case 0x0b06d9d8:
      to.x80_.AssignFromStream(in, context.GetArena());
      break;
    case 0xfe051b38:
      to.xb8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTunableSoundData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x13d57890:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x0d28ac5d:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x0b06d9d8:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTunableSoundData::DeepCopyTo(const SLdrTunableSoundData& from, SLdrTunableSoundData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x48_ = from.x48_;
  to.x80_ = from.x80_;
  to.xb8_ = from.xb8_;
}

SLdrTunableSoundData SLdrTunableSoundData::MakeCopy(const SLdrTunableSoundData& from) {
  SLdrTunableSoundData copy;
  DeepCopyTo(from, copy);
  return copy;
}

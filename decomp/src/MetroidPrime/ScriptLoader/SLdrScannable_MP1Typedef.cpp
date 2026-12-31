// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScannable_MP1Typedef.hpp"

SLdrScannable_MP1Typedef::SLdrScannable_MP1Typedef()
: mScanId(CObjectId::Invalid())
, x10_(true) {}

SLdrScannable_MP1Typedef::~SLdrScannable_MP1Typedef() {}

void SLdrScannable_MP1Typedef::Load(SLdrScannable_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1a73e2b4:
      to.mScanId = CObjectId(in);
      break;
    case 0x05264039:
      to.x10_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScannable_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScannable_MP1Typedef::DeepCopyTo(const SLdrScannable_MP1Typedef& from, SLdrScannable_MP1Typedef& to) {
  to.mScanId = from.mScanId;
  to.x10_ = from.x10_;
}

SLdrScannable_MP1Typedef SLdrScannable_MP1Typedef::MakeCopy(const SLdrScannable_MP1Typedef& from) {
  SLdrScannable_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}

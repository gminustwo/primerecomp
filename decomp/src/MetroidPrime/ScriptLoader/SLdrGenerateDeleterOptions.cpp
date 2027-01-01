// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGenerateDeleterOptions.hpp"

SLdrGenerateDeleterOptions::SLdrGenerateDeleterOptions()
: x0_(0)
, x4_(true)
, x5_(true)
, x6_(false)
, x7_(false) {}

SLdrGenerateDeleterOptions::~SLdrGenerateDeleterOptions() {}

void SLdrGenerateDeleterOptions::Load(SLdrGenerateDeleterOptions& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xef00552f:
      to.x0_ = in.ReadUint32();
      break;
    case 0xac3723c4:
      to.x4_ = in.ReadBool();
      break;
    case 0x98f58ac8:
      to.x5_ = in.ReadBool();
      break;
    case 0x23983f16:
      to.x6_ = in.ReadBool();
      break;
    case 0x52ace1f2:
      to.x7_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGenerateDeleterOptions::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGenerateDeleterOptions::DeepCopyTo(const SLdrGenerateDeleterOptions& from, SLdrGenerateDeleterOptions& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
  to.x6_ = from.x6_;
  to.x7_ = from.x7_;
}

SLdrGenerateDeleterOptions SLdrGenerateDeleterOptions::MakeCopy(const SLdrGenerateDeleterOptions& from) {
  SLdrGenerateDeleterOptions copy;
  DeepCopyTo(from, copy);
  return copy;
}

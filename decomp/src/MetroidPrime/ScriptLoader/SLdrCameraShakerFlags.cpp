// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraShakerFlags.hpp"

SLdrCameraShakerFlags::SLdrCameraShakerFlags()
: x0_(false)
, x1_(false)
, x2_(false)
, x3_(false)
, x4_(true)
, x5_(false)
, x6_(false)
, x7_(true)
, x8_(false)
, x9_(true)
, xa_(false)
, xb_(false)
, xc_(false) {}

SLdrCameraShakerFlags::~SLdrCameraShakerFlags() {}

void SLdrCameraShakerFlags::Load(SLdrCameraShakerFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x74a1ae35:
      to.x0_ = in.ReadBool();
      break;
    case 0xbd128e24:
      to.x1_ = in.ReadBool();
      break;
    case 0x9db281eb:
      to.x2_ = in.ReadBool();
      break;
    case 0x36b83d6d:
      to.x3_ = in.ReadBool();
      break;
    case 0x15aa25ac:
      to.x4_ = in.ReadBool();
      break;
    case 0xce7dab72:
      to.x5_ = in.ReadBool();
      break;
    case 0x2b1eb2d7:
      to.x6_ = in.ReadBool();
      break;
    case 0x74ae6f3c:
      to.x7_ = in.ReadBool();
      break;
    case 0x671e4b73:
      to.x8_ = in.ReadBool();
      break;
    case 0x2b5e2c73:
      to.x9_ = in.ReadBool();
      break;
    case 0x5dd338fb:
      to.xa_ = in.ReadBool();
      break;
    case 0x47be9f7a:
      to.xb_ = in.ReadBool();
      break;
    case 0x8d117e8f:
      to.xc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraShakerFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraShakerFlags::DeepCopyTo(const SLdrCameraShakerFlags& from, SLdrCameraShakerFlags& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
  to.x6_ = from.x6_;
  to.x7_ = from.x7_;
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
  to.xa_ = from.xa_;
  to.xb_ = from.xb_;
  to.xc_ = from.xc_;
}

SLdrCameraShakerFlags SLdrCameraShakerFlags::MakeCopy(const SLdrCameraShakerFlags& from) {
  SLdrCameraShakerFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}

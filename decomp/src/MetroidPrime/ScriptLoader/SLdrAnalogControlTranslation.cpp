// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnalogControlTranslation.hpp"

SLdrAnalogControlTranslation::SLdrAnalogControlTranslation()
: x0_(CVector3f(0.0f, 1.0f, 0.0f))
, mAnalogControlType(ELdrAnalogControlType(0))
, xbc_(1e+06f)
, xc0_(1e+06f)
, xc4_(1e+06f)
, xc8_(false)
, xc9_(false)
, xca_(false)
, xcb_(false)
, xcc_(false) {}

SLdrAnalogControlTranslation::~SLdrAnalogControlTranslation() {}

void SLdrAnalogControlTranslation::Load(SLdrAnalogControlTranslation& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x401d5cc2:
      to.x0_ = CVector3f(in);
      break;
    case 0x21fdf2c6:
      to.x10_.AssignFromStream(in, context.GetArena());
      break;
    case 0x93dd4e77:
      to.x48_.AssignFromStream(in, context.GetArena());
      break;
    case 0x2974721b:
      to.x80_.AssignFromStream(in, context.GetArena());
      break;
    case 0xb0254949:
      to.mAnalogControlType = LdrToEnum_AnalogControlType(in);
      break;
    case 0x7de2a707:
      to.xbc_ = in.ReadReal32();
      break;
    case 0x8ffe2deb:
      to.xc0_ = in.ReadReal32();
      break;
    case 0x5847dfa4:
      to.xc4_ = in.ReadReal32();
      break;
    case 0x84021a27:
      to.xc8_ = in.ReadBool();
      break;
    case 0xfc2206ac:
      to.xc9_ = in.ReadBool();
      break;
    case 0x40d0bfb9:
      to.xca_ = in.ReadBool();
      break;
    case 0xba25c4a9:
      to.xcb_ = in.ReadBool();
      break;
    case 0xc9869e67:
      to.xcc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnalogControlTranslation::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x21fdf2c6:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x93dd4e77:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x2974721b:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAnalogControlTranslation::DeepCopyTo(const SLdrAnalogControlTranslation& from, SLdrAnalogControlTranslation& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x48_ = from.x48_;
  to.x80_ = from.x80_;
  to.mAnalogControlType = from.mAnalogControlType;
  to.xbc_ = from.xbc_;
  to.xc0_ = from.xc0_;
  to.xc4_ = from.xc4_;
  to.xc8_ = from.xc8_;
  to.xc9_ = from.xc9_;
  to.xca_ = from.xca_;
  to.xcb_ = from.xcb_;
  to.xcc_ = from.xcc_;
}

SLdrAnalogControlTranslation SLdrAnalogControlTranslation::MakeCopy(const SLdrAnalogControlTranslation& from) {
  SLdrAnalogControlTranslation copy;
  DeepCopyTo(from, copy);
  return copy;
}

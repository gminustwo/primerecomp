// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGenericSplineControl.hpp"

SLdrGenericSplineControl::SLdrGenericSplineControl()
: xa0_(0)
, xa4_(1.0f)
, xa8_(false)
, xa9_(false)
, xaa_(false) {}

SLdrGenericSplineControl::~SLdrGenericSplineControl() {}

void SLdrGenericSplineControl::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGenericSplineControl::Load(SLdrGenericSplineControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcbac71e6:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x95fe7ac5:
      SLdrConvergence::Load(to.x40_, in, context);
      break;
    case 0x9c0b64a8:
      SLdrConvergence::Load(to.x70_, in, context);
      break;
    case 0x48e4e16a:
      to.xa0_ = in.ReadUint32();
      break;
    case 0xe5f0e40d:
      to.xa4_ = in.ReadReal32();
      break;
    case 0xe4e8d319:
      to.xa8_ = in.ReadBool();
      break;
    case 0x029777ce:
      to.xa9_ = in.ReadBool();
      break;
    case 0xbf561326:
      to.xaa_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGenericSplineControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcbac71e6:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x95fe7ac5:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0x9c0b64a8:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrGenericSplineControl::DeepCopyTo(const SLdrGenericSplineControl& from, SLdrGenericSplineControl& to) {
  to.mSpline = from.mSpline;
  SLdrConvergence::DeepCopyTo(from.x40_, to.x40_);
  SLdrConvergence::DeepCopyTo(from.x70_, to.x70_);
  to.xa0_ = from.xa0_;
  to.xa4_ = from.xa4_;
  to.xa8_ = from.xa8_;
  to.xa9_ = from.xa9_;
  to.xaa_ = from.xaa_;
}

SLdrGenericSplineControl SLdrGenericSplineControl::MakeCopy(const SLdrGenericSplineControl& from) {
  SLdrGenericSplineControl copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGenericSplineControl);

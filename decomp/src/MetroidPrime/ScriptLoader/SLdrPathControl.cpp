// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPathControl.hpp"

SLdrPathControl::SLdrPathControl()
: x8_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x28_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, mSplineType(ELdrSplineType(0))
, x3c_(0.5f)
, x40_(false)
, x41_(false)
, x42_(false)
, x43_(false)
, x44_(true) {}

SLdrPathControl::~SLdrPathControl() {}

void SLdrPathControl::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPathControl::Load(SLdrPathControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5144c7e5:
      to.x8_ = CColor4f(in);
      break;
    case 0x48678b34:
      to.x18_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x5755ef04:
      to.x28_ = CColor4f(in);
      break;
    case 0xbd7546eb:
      to.mSplineType = LdrToEnum_SplineType(in);
      break;
    case 0xea67cc99:
      to.x3c_ = in.ReadReal32();
      break;
    case 0x147f7523:
      to.x40_ = in.ReadBool();
      break;
    case 0x0c893504:
      to.x41_ = in.ReadBool();
      break;
    case 0xd0086dcc:
      to.x42_ = in.ReadBool();
      break;
    case 0xaa17e505:
      to.x43_ = in.ReadBool();
      break;
    case 0x89bbcbf7:
      to.x44_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPathControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x48678b34:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPathControl::DeepCopyTo(const SLdrPathControl& from, SLdrPathControl& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x28_ = from.x28_;
  to.mSplineType = from.mSplineType;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x41_ = from.x41_;
  to.x42_ = from.x42_;
  to.x43_ = from.x43_;
  to.x44_ = from.x44_;
}

SLdrPathControl SLdrPathControl::MakeCopy(const SLdrPathControl& from) {
  SLdrPathControl copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPathControl);

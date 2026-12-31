// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrUnifiedScaleSplineControl.hpp"

SLdrUnifiedScaleSplineControl::SLdrUnifiedScaleSplineControl() {}

SLdrUnifiedScaleSplineControl::~SLdrUnifiedScaleSplineControl() {}

ETypedefInterfaceType SLdrUnifiedScaleSplineControl::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xef25d664); }

void SLdrUnifiedScaleSplineControl::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrUnifiedScaleSplineControl::Clone() const {
  rstl::ncrc_ptr< SLdrUnifiedScaleSplineControl > copy = rstl::make_ncrc_ptr< SLdrUnifiedScaleSplineControl >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrUnifiedScaleSplineControl::Load(SLdrUnifiedScaleSplineControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdb965223:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrUnifiedScaleSplineControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdb965223:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrUnifiedScaleSplineControl::DeepCopyTo(const SLdrUnifiedScaleSplineControl& from, SLdrUnifiedScaleSplineControl& to) {
  to.mSpline = from.mSpline;
}

SLdrUnifiedScaleSplineControl SLdrUnifiedScaleSplineControl::MakeCopy(const SLdrUnifiedScaleSplineControl& from) {
  SLdrUnifiedScaleSplineControl copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrUnifiedScaleSplineControl);

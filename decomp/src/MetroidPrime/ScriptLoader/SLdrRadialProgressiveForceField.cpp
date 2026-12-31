// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRadialProgressiveForceField.hpp"

SLdrRadialProgressiveForceField::SLdrRadialProgressiveForceField()
: mCenterOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mRadialForceConstraintPlane(ELdrRadialForceConstraintPlane(1)) {}

SLdrRadialProgressiveForceField::~SLdrRadialProgressiveForceField() {}

ETypedefInterfaceType SLdrRadialProgressiveForceField::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x69c85ede); }

void SLdrRadialProgressiveForceField::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRadialProgressiveForceField::Clone() const {
  rstl::ncrc_ptr< SLdrRadialProgressiveForceField > copy = rstl::make_ncrc_ptr< SLdrRadialProgressiveForceField >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRadialProgressiveForceField::Load(SLdrRadialProgressiveForceField& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3d72ddc8:
      to.mCenterOffset = CVector3f(in);
      break;
    case 0x3ff11500:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xfbc980c8:
      to.mRadialForceConstraintPlane = LdrToEnum_RadialForceConstraintPlane(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRadialProgressiveForceField::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3ff11500:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRadialProgressiveForceField::DeepCopyTo(const SLdrRadialProgressiveForceField& from, SLdrRadialProgressiveForceField& to) {
  to.mCenterOffset = from.mCenterOffset;
  to.mSpline = from.mSpline;
  to.mRadialForceConstraintPlane = from.mRadialForceConstraintPlane;
}

SLdrRadialProgressiveForceField SLdrRadialProgressiveForceField::MakeCopy(const SLdrRadialProgressiveForceField& from) {
  SLdrRadialProgressiveForceField copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRadialProgressiveForceField);

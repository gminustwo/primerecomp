// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRadialForceField.hpp"

SLdrRadialForceField::SLdrRadialForceField()
: mCenterOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mRadialForceConstraintPlane(ELdrRadialForceConstraintPlane(1))
, mPushOutward(true) {}

SLdrRadialForceField::~SLdrRadialForceField() {}

ETypedefInterfaceType SLdrRadialForceField::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xd7951700); }

void SLdrRadialForceField::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRadialForceField::Clone() const {
  rstl::ncrc_ptr< SLdrRadialForceField > copy = rstl::make_ncrc_ptr< SLdrRadialForceField >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRadialForceField::Load(SLdrRadialForceField& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbdb3085d:
      to.mCenterOffset = CVector3f(in);
      break;
    case 0x27dd99dc:
      to.mRadialForceConstraintPlane = LdrToEnum_RadialForceConstraintPlane(in);
      break;
    case 0x704b3668:
      to.mPushOutward = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRadialForceField::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRadialForceField::DeepCopyTo(const SLdrRadialForceField& from, SLdrRadialForceField& to) {
  to.mCenterOffset = from.mCenterOffset;
  to.mRadialForceConstraintPlane = from.mRadialForceConstraintPlane;
  to.mPushOutward = from.mPushOutward;
}

SLdrRadialForceField SLdrRadialForceField::MakeCopy(const SLdrRadialForceField& from) {
  SLdrRadialForceField copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRadialForceField);

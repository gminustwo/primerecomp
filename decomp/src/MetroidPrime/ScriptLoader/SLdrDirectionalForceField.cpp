// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDirectionalForceField.hpp"

SLdrDirectionalForceField::SLdrDirectionalForceField()
: mDirection(CVector3f(0.0f, 1.0f, 0.0f))
, mLocalSpace(false) {}

SLdrDirectionalForceField::~SLdrDirectionalForceField() {}

ETypedefInterfaceType SLdrDirectionalForceField::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb04dbf28); }

void SLdrDirectionalForceField::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDirectionalForceField::Clone() const {
  rstl::ncrc_ptr< SLdrDirectionalForceField > copy = rstl::make_ncrc_ptr< SLdrDirectionalForceField >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDirectionalForceField::Load(SLdrDirectionalForceField& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa999806e:
      to.mDirection = CVector3f(in);
      break;
    case 0xdac18e54:
      to.mLocalSpace = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDirectionalForceField::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDirectionalForceField::DeepCopyTo(const SLdrDirectionalForceField& from, SLdrDirectionalForceField& to) {
  to.mDirection = from.mDirection;
  to.mLocalSpace = from.mLocalSpace;
}

SLdrDirectionalForceField SLdrDirectionalForceField::MakeCopy(const SLdrDirectionalForceField& from) {
  SLdrDirectionalForceField copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDirectionalForceField);

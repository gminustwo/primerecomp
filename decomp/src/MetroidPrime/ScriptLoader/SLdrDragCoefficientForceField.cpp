// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDragCoefficientForceField.hpp"

SLdrDragCoefficientForceField::SLdrDragCoefficientForceField()
: mDragCoefficient(0.0f) {}

SLdrDragCoefficientForceField::~SLdrDragCoefficientForceField() {}

ETypedefInterfaceType SLdrDragCoefficientForceField::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xbe2bde23); }

void SLdrDragCoefficientForceField::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDragCoefficientForceField::Clone() const {
  rstl::ncrc_ptr< SLdrDragCoefficientForceField > copy = rstl::make_ncrc_ptr< SLdrDragCoefficientForceField >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDragCoefficientForceField::Load(SLdrDragCoefficientForceField& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa0e09f35:
      to.mDragCoefficient = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDragCoefficientForceField::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDragCoefficientForceField::DeepCopyTo(const SLdrDragCoefficientForceField& from, SLdrDragCoefficientForceField& to) {
  to.mDragCoefficient = from.mDragCoefficient;
}

SLdrDragCoefficientForceField SLdrDragCoefficientForceField::MakeCopy(const SLdrDragCoefficientForceField& from) {
  SLdrDragCoefficientForceField copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDragCoefficientForceField);

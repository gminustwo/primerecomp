// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProgressiveForceField.hpp"

SLdrProgressiveForceField::SLdrProgressiveForceField()
: mDirection(CVector3f(0.0f, 1.0f, 0.0f))
, mLocalSpace(false) {}

SLdrProgressiveForceField::~SLdrProgressiveForceField() {}

ETypedefInterfaceType SLdrProgressiveForceField::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x6ad00a54); }

void SLdrProgressiveForceField::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrProgressiveForceField::Clone() const {
  rstl::ncrc_ptr< SLdrProgressiveForceField > copy = rstl::make_ncrc_ptr< SLdrProgressiveForceField >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrProgressiveForceField::Load(SLdrProgressiveForceField& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3b0ff045:
      to.mDirection = CVector3f(in);
      break;
    case 0x291fb57e:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xce51a513:
      to.mLocalSpace = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProgressiveForceField::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x291fb57e:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProgressiveForceField::DeepCopyTo(const SLdrProgressiveForceField& from, SLdrProgressiveForceField& to) {
  to.mDirection = from.mDirection;
  to.mSpline = from.mSpline;
  to.mLocalSpace = from.mLocalSpace;
}

SLdrProgressiveForceField SLdrProgressiveForceField::MakeCopy(const SLdrProgressiveForceField& from) {
  SLdrProgressiveForceField copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrProgressiveForceField);

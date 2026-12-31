// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrXYZPositionSplineControl.hpp"

SLdrXYZPositionSplineControl::SLdrXYZPositionSplineControl()
: mLocalSpace(false)
, mSplinesAreVelocity(false) {}

SLdrXYZPositionSplineControl::~SLdrXYZPositionSplineControl() {}

ETypedefInterfaceType SLdrXYZPositionSplineControl::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x99350c3b); }

void SLdrXYZPositionSplineControl::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrXYZPositionSplineControl::Clone() const {
  rstl::ncrc_ptr< SLdrXYZPositionSplineControl > copy = rstl::make_ncrc_ptr< SLdrXYZPositionSplineControl >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrXYZPositionSplineControl::Load(SLdrXYZPositionSplineControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1677468f:
      to.mX.AssignFromStream(in, context.GetArena());
      break;
    case 0xc85850cb:
      to.mY.AssignFromStream(in, context.GetArena());
      break;
    case 0x75a2b772:
      to.mZ.AssignFromStream(in, context.GetArena());
      break;
    case 0xd8171987:
      to.mLocalSpace = in.ReadBool();
      break;
    case 0x763cecb2:
      to.mSplinesAreVelocity = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrXYZPositionSplineControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1677468f:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xc85850cb:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x75a2b772:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrXYZPositionSplineControl::DeepCopyTo(const SLdrXYZPositionSplineControl& from, SLdrXYZPositionSplineControl& to) {
  to.mX = from.mX;
  to.mY = from.mY;
  to.mZ = from.mZ;
  to.mLocalSpace = from.mLocalSpace;
  to.mSplinesAreVelocity = from.mSplinesAreVelocity;
}

SLdrXYZPositionSplineControl SLdrXYZPositionSplineControl::MakeCopy(const SLdrXYZPositionSplineControl& from) {
  SLdrXYZPositionSplineControl copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrXYZPositionSplineControl);

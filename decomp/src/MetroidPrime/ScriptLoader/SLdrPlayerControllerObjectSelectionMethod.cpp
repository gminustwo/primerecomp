// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerControllerObjectSelectionMethod.hpp"

SLdrPlayerControllerObjectSelectionMethod::SLdrPlayerControllerObjectSelectionMethod()
: xc_(CDataEnumValue::Invalid())
, x10_(CDataEnumValue::Invalid())
, mDefaultYaw(9e+01f)
, mMinAngleCosine(0.0f)
, mMaxDistanceSquared(0.0f)
, mDefaultDistance(5.0f)
, mAngleWeight(3.5e+03f)
, mDistanceWeight(1.0f)
, x2c_(false) {}

SLdrPlayerControllerObjectSelectionMethod::~SLdrPlayerControllerObjectSelectionMethod() {}

ETypedefInterfaceType SLdrPlayerControllerObjectSelectionMethod::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x0ad276e7); }

void SLdrPlayerControllerObjectSelectionMethod::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPlayerControllerObjectSelectionMethod::Clone() const {
  rstl::ncrc_ptr< SLdrPlayerControllerObjectSelectionMethod > copy = rstl::make_ncrc_ptr< SLdrPlayerControllerObjectSelectionMethod >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPlayerControllerObjectSelectionMethod::Load(SLdrPlayerControllerObjectSelectionMethod& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x257868a2:
      SLdrObjectSelectionMethodFlags::Load(to.mObjectSelectionMethodFlags, in, context);
      break;
    case 0x2761103d:
      to.xc_ = CDataEnumValue(in);
      break;
    case 0x7be6370c:
      to.x10_ = CDataEnumValue(in);
      break;
    case 0x20d23068:
      to.mDefaultYaw = in.ReadReal32();
      break;
    case 0x1036606c:
      to.mMinAngleCosine = in.ReadReal32();
      break;
    case 0xbbf6a685:
      to.mMaxDistanceSquared = in.ReadReal32();
      break;
    case 0x363089d2:
      to.mDefaultDistance = in.ReadReal32();
      break;
    case 0x49607572:
      to.mAngleWeight = in.ReadReal32();
      break;
    case 0x435e059b:
      to.mDistanceWeight = in.ReadReal32();
      break;
    case 0xb0ca480f:
      to.x2c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerControllerObjectSelectionMethod::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x257868a2:
      size += SLdrObjectSelectionMethodFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPlayerControllerObjectSelectionMethod::DeepCopyTo(const SLdrPlayerControllerObjectSelectionMethod& from, SLdrPlayerControllerObjectSelectionMethod& to) {
  SLdrObjectSelectionMethodFlags::DeepCopyTo(from.mObjectSelectionMethodFlags, to.mObjectSelectionMethodFlags);
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.mDefaultYaw = from.mDefaultYaw;
  to.mMinAngleCosine = from.mMinAngleCosine;
  to.mMaxDistanceSquared = from.mMaxDistanceSquared;
  to.mDefaultDistance = from.mDefaultDistance;
  to.mAngleWeight = from.mAngleWeight;
  to.mDistanceWeight = from.mDistanceWeight;
  to.x2c_ = from.x2c_;
}

SLdrPlayerControllerObjectSelectionMethod SLdrPlayerControllerObjectSelectionMethod::MakeCopy(const SLdrPlayerControllerObjectSelectionMethod& from) {
  SLdrPlayerControllerObjectSelectionMethod copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPlayerControllerObjectSelectionMethod);

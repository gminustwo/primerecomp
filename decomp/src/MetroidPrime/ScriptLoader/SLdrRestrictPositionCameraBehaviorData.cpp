// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRestrictPositionCameraBehaviorData.hpp"

SLdrRestrictPositionCameraBehaviorData::SLdrRestrictPositionCameraBehaviorData()
: mRestrictSide(false)
, mRestrictForward(false)
, mRestrictUp(false)
, mUseCameraSpace(true) {}

SLdrRestrictPositionCameraBehaviorData::~SLdrRestrictPositionCameraBehaviorData() {}

ETypedefInterfaceType SLdrRestrictPositionCameraBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x244c1936); }

void SLdrRestrictPositionCameraBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRestrictPositionCameraBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrRestrictPositionCameraBehaviorData > copy = rstl::make_ncrc_ptr< SLdrRestrictPositionCameraBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRestrictPositionCameraBehaviorData::Load(SLdrRestrictPositionCameraBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7075de92:
      to.mBehavior = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x6b492af0:
      to.mRestrictSide = in.ReadBool();
      break;
    case 0x34e3d2f8:
      to.mRestrictForward = in.ReadBool();
      break;
    case 0xe228ee5f:
      to.mRestrictUp = in.ReadBool();
      break;
    case 0xac27fdb8:
      to.mUseCameraSpace = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRestrictPositionCameraBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7075de92:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRestrictPositionCameraBehaviorData::DeepCopyTo(const SLdrRestrictPositionCameraBehaviorData& from, SLdrRestrictPositionCameraBehaviorData& to) {
  NScriptLoader::DeepCopy(from.mBehavior, to.mBehavior);
  to.mRestrictSide = from.mRestrictSide;
  to.mRestrictForward = from.mRestrictForward;
  to.mRestrictUp = from.mRestrictUp;
  to.mUseCameraSpace = from.mUseCameraSpace;
}

SLdrRestrictPositionCameraBehaviorData SLdrRestrictPositionCameraBehaviorData::MakeCopy(const SLdrRestrictPositionCameraBehaviorData& from) {
  SLdrRestrictPositionCameraBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRestrictPositionCameraBehaviorData);

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFollowLocatorCameraBehaviorData.hpp"

SLdrFollowLocatorCameraBehaviorData::SLdrFollowLocatorCameraBehaviorData()
: mLocatorName(rstl::string_l("camera_attach_jnt")) {}

SLdrFollowLocatorCameraBehaviorData::~SLdrFollowLocatorCameraBehaviorData() {}

ETypedefInterfaceType SLdrFollowLocatorCameraBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x156c1c64); }

void SLdrFollowLocatorCameraBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrFollowLocatorCameraBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrFollowLocatorCameraBehaviorData > copy = rstl::make_ncrc_ptr< SLdrFollowLocatorCameraBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrFollowLocatorCameraBehaviorData::Load(SLdrFollowLocatorCameraBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7d831685:
      to.mLocatorName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFollowLocatorCameraBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFollowLocatorCameraBehaviorData::DeepCopyTo(const SLdrFollowLocatorCameraBehaviorData& from, SLdrFollowLocatorCameraBehaviorData& to) {
  NScriptLoader::DeepCopy(from.mLocatorName, to.mLocatorName);
}

SLdrFollowLocatorCameraBehaviorData SLdrFollowLocatorCameraBehaviorData::MakeCopy(const SLdrFollowLocatorCameraBehaviorData& from) {
  SLdrFollowLocatorCameraBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrFollowLocatorCameraBehaviorData);

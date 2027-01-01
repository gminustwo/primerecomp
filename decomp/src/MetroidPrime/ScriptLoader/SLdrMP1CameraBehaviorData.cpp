// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMP1CameraBehaviorData.hpp"

SLdrMP1CameraBehaviorData::SLdrMP1CameraBehaviorData() {}

SLdrMP1CameraBehaviorData::~SLdrMP1CameraBehaviorData() {}

ETypedefInterfaceType SLdrMP1CameraBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xcceddd28); }

void SLdrMP1CameraBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMP1CameraBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrMP1CameraBehaviorData > copy = rstl::make_ncrc_ptr< SLdrMP1CameraBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMP1CameraBehaviorData::Load(SLdrMP1CameraBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrMP1CameraBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMP1CameraBehaviorData::DeepCopyTo(const SLdrMP1CameraBehaviorData& from, SLdrMP1CameraBehaviorData& to) {
}

SLdrMP1CameraBehaviorData SLdrMP1CameraBehaviorData::MakeCopy(const SLdrMP1CameraBehaviorData& from) {
  SLdrMP1CameraBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMP1CameraBehaviorData);

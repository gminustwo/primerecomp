// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFOVInputBehaviorData.hpp"

SLdrFOVInputBehaviorData::SLdrFOVInputBehaviorData() {}

SLdrFOVInputBehaviorData::~SLdrFOVInputBehaviorData() {}

ETypedefInterfaceType SLdrFOVInputBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x332eaf7b); }

void SLdrFOVInputBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrFOVInputBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrFOVInputBehaviorData > copy = rstl::make_ncrc_ptr< SLdrFOVInputBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrFOVInputBehaviorData::Load(SLdrFOVInputBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbc29d2f3:
      to.mInput = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xdb4dac25:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFOVInputBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbc29d2f3:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xdb4dac25:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFOVInputBehaviorData::DeepCopyTo(const SLdrFOVInputBehaviorData& from, SLdrFOVInputBehaviorData& to) {
  NScriptLoader::DeepCopy(from.mInput, to.mInput);
  to.mSpline = from.mSpline;
}

SLdrFOVInputBehaviorData SLdrFOVInputBehaviorData::MakeCopy(const SLdrFOVInputBehaviorData& from) {
  SLdrFOVInputBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrFOVInputBehaviorData);

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPerformanceTestPathCameraMP1BehaviorData.hpp"

SLdrPerformanceTestPathCameraMP1BehaviorData::SLdrPerformanceTestPathCameraMP1BehaviorData() {}

SLdrPerformanceTestPathCameraMP1BehaviorData::~SLdrPerformanceTestPathCameraMP1BehaviorData() {}

ETypedefInterfaceType SLdrPerformanceTestPathCameraMP1BehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x8ebcff02); }

void SLdrPerformanceTestPathCameraMP1BehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPerformanceTestPathCameraMP1BehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrPerformanceTestPathCameraMP1BehaviorData > copy = rstl::make_ncrc_ptr< SLdrPerformanceTestPathCameraMP1BehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPerformanceTestPathCameraMP1BehaviorData::Load(SLdrPerformanceTestPathCameraMP1BehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrPerformanceTestPathCameraMP1BehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPerformanceTestPathCameraMP1BehaviorData::DeepCopyTo(const SLdrPerformanceTestPathCameraMP1BehaviorData& from, SLdrPerformanceTestPathCameraMP1BehaviorData& to) {
}

SLdrPerformanceTestPathCameraMP1BehaviorData SLdrPerformanceTestPathCameraMP1BehaviorData::MakeCopy(const SLdrPerformanceTestPathCameraMP1BehaviorData& from) {
  SLdrPerformanceTestPathCameraMP1BehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPerformanceTestPathCameraMP1BehaviorData);

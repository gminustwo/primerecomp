// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPerformanceGroupController.hpp"

SLdrPerformanceGroupController::SLdrPerformanceGroupController() {}

SLdrPerformanceGroupController::~SLdrPerformanceGroupController() {}

void SLdrPerformanceGroupController::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPerformanceGroupController::Load(SLdrPerformanceGroupController& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0987a376:
      NScriptLoader::LoadValues(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPerformanceGroupController::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0987a376:
      NScriptLoader::AddValuesSize< CGuid >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPerformanceGroupController::DeepCopyTo(const SLdrPerformanceGroupController& from, SLdrPerformanceGroupController& to) {
  to.x8_ = from.x8_;
}

SLdrPerformanceGroupController SLdrPerformanceGroupController::MakeCopy(const SLdrPerformanceGroupController& from) {
  SLdrPerformanceGroupController copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPerformanceGroupController);

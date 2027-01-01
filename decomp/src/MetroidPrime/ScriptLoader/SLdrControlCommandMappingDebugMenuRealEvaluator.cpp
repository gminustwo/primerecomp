// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingDebugMenuRealEvaluator.hpp"

SLdrControlCommandMappingDebugMenuRealEvaluator::SLdrControlCommandMappingDebugMenuRealEvaluator()
: x8_(rstl::string_l("Controller/Control Scheme/Example/Entry")) {}

SLdrControlCommandMappingDebugMenuRealEvaluator::~SLdrControlCommandMappingDebugMenuRealEvaluator() {}

void SLdrControlCommandMappingDebugMenuRealEvaluator::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandMappingDebugMenuRealEvaluator::Load(SLdrControlCommandMappingDebugMenuRealEvaluator& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc9a1fd73:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlCommandMappingDebugMenuRealEvaluator::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlCommandMappingDebugMenuRealEvaluator::DeepCopyTo(const SLdrControlCommandMappingDebugMenuRealEvaluator& from, SLdrControlCommandMappingDebugMenuRealEvaluator& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrControlCommandMappingDebugMenuRealEvaluator SLdrControlCommandMappingDebugMenuRealEvaluator::MakeCopy(const SLdrControlCommandMappingDebugMenuRealEvaluator& from) {
  SLdrControlCommandMappingDebugMenuRealEvaluator copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandMappingDebugMenuRealEvaluator);

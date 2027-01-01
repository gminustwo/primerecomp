// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMaterialVariableInfoMP1.hpp"

SLdrMaterialVariableInfoMP1::SLdrMaterialVariableInfoMP1()
: x0_(rstl::string_l(""))
, x18_(rstl::string_l("")) {}

SLdrMaterialVariableInfoMP1::~SLdrMaterialVariableInfoMP1() {}

void SLdrMaterialVariableInfoMP1::Load(SLdrMaterialVariableInfoMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7501b39e:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x4c107e13:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMaterialVariableInfoMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMaterialVariableInfoMP1::DeepCopyTo(const SLdrMaterialVariableInfoMP1& from, SLdrMaterialVariableInfoMP1& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
}

SLdrMaterialVariableInfoMP1 SLdrMaterialVariableInfoMP1::MakeCopy(const SLdrMaterialVariableInfoMP1& from) {
  SLdrMaterialVariableInfoMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

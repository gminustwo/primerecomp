// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLineOfSight.hpp"

SLdrLineOfSight::SLdrLineOfSight()
: x18_(rstl::string_l(""))
, x30_(CVector3f(0.0f, 2.0f, 0.0f))
, x3c_(6e+01f) {}

SLdrLineOfSight::~SLdrLineOfSight() {}

void SLdrLineOfSight::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrLineOfSight::Load(SLdrLineOfSight& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x09d7e709:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xe7818970:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xf519752b:
      to.x30_ = CVector3f(in);
      break;
    case 0x8e4b144e:
      to.x3c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLineOfSight::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x09d7e709:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLineOfSight::DeepCopyTo(const SLdrLineOfSight& from, SLdrLineOfSight& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x30_ = from.x30_;
  to.x3c_ = from.x3c_;
}

SLdrLineOfSight SLdrLineOfSight::MakeCopy(const SLdrLineOfSight& from) {
  SLdrLineOfSight copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrLineOfSight);

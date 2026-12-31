// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhaseCombinator.hpp"

SLdrPhaseCombinator::SLdrPhaseCombinator()
: x40_(-1)
, x44_(false) {}

SLdrPhaseCombinator::~SLdrPhaseCombinator() {}

void SLdrPhaseCombinator::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPhaseCombinator::Load(SLdrPhaseCombinator& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xecf1fc45:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x54caab7c:
      NScriptLoader::LoadValues(to.x18_, in, context);
      break;
    case 0xb9230ae8:
      to.x40_ = in.ReadInt32();
      break;
    case 0x8c6a532a:
      to.x44_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPhaseCombinator::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xecf1fc45:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x54caab7c:
      NScriptLoader::AddValuesSize< CDataEnumValue >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPhaseCombinator::DeepCopyTo(const SLdrPhaseCombinator& from, SLdrPhaseCombinator& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x18_ = from.x18_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
}

SLdrPhaseCombinator SLdrPhaseCombinator::MakeCopy(const SLdrPhaseCombinator& from) {
  SLdrPhaseCombinator copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPhaseCombinator);

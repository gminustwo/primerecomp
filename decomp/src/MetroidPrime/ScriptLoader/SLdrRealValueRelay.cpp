// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRealValueRelay.hpp"

SLdrRealValueRelay::SLdrRealValueRelay()
: x40_(-1)
, x44_(false) {}

SLdrRealValueRelay::~SLdrRealValueRelay() {}

void SLdrRealValueRelay::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRealValueRelay::Load(SLdrRealValueRelay& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x848fe72b:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xd0eb4562:
      NScriptLoader::LoadValues(to.x18_, in, context);
      break;
    case 0x0ce8a923:
      to.x40_ = in.ReadInt32();
      break;
    case 0x52a486d9:
      to.x44_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRealValueRelay::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x848fe72b:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xd0eb4562:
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

void SLdrRealValueRelay::DeepCopyTo(const SLdrRealValueRelay& from, SLdrRealValueRelay& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x18_ = from.x18_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
}

SLdrRealValueRelay SLdrRealValueRelay::MakeCopy(const SLdrRealValueRelay& from) {
  SLdrRealValueRelay copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRealValueRelay);

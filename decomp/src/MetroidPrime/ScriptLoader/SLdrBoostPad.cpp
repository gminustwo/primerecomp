// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBoostPad.hpp"

SLdrBoostPad::SLdrBoostPad()
: x18_(2.0f)
, x1c_(-1.0f)
, x20_(false)
, x21_(false) {}

SLdrBoostPad::~SLdrBoostPad() {}

void SLdrBoostPad::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBoostPad::Load(SLdrBoostPad& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7f9c78b0:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x569b16b2:
      to.x18_ = in.ReadReal32();
      break;
    case 0x55f519cd:
      to.x1c_ = in.ReadReal32();
      break;
    case 0x52f0997b:
      to.x20_ = in.ReadBool();
      break;
    case 0x955739e4:
      to.x21_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBoostPad::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7f9c78b0:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrBoostPad::DeepCopyTo(const SLdrBoostPad& from, SLdrBoostPad& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x21_ = from.x21_;
}

SLdrBoostPad SLdrBoostPad::MakeCopy(const SLdrBoostPad& from) {
  SLdrBoostPad copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBoostPad);

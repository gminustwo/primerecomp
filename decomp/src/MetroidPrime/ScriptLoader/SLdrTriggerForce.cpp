// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTriggerForce.hpp"

SLdrTriggerForce::SLdrTriggerForce()
: x18_(0)
, x1c_(0)
, x20_(0)
, x24_(0.125f)
, x28_(false) {}

SLdrTriggerForce::~SLdrTriggerForce() {}

void SLdrTriggerForce::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTriggerForce::Load(SLdrTriggerForce& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x628170e3:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xa689634e:
      to.x18_ = in.ReadUint32();
      break;
    case 0xaf3b732d:
      to.x1c_ = in.ReadUint32();
      break;
    case 0x1e3dedb3:
      to.x20_ = in.ReadUint32();
      break;
    case 0x6ebff5db:
      to.x24_ = in.ReadReal32();
      break;
    case 0x295f593d:
      to.x28_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTriggerForce::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x628170e3:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTriggerForce::DeepCopyTo(const SLdrTriggerForce& from, SLdrTriggerForce& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
}

SLdrTriggerForce SLdrTriggerForce::MakeCopy(const SLdrTriggerForce& from) {
  SLdrTriggerForce copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTriggerForce);

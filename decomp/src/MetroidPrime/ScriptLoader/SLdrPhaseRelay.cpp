// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhaseRelay.hpp"

SLdrPhaseRelay::SLdrPhaseRelay()
: x78_(-1)
, x7c_(false)
, x7d_(false) {}

SLdrPhaseRelay::~SLdrPhaseRelay() {}

void SLdrPhaseRelay::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPhaseRelay::Load(SLdrPhaseRelay& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2f95282e:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x5e84938f:
      NScriptLoader::LoadValues(to.x18_, in, context);
      break;
    case 0xbfa76afc:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x777be7c0:
      to.x78_ = in.ReadInt32();
      break;
    case 0x8c6c6b4d:
      to.x7c_ = in.ReadBool();
      break;
    case 0xbdc01262:
      to.x7d_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPhaseRelay::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2f95282e:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x5e84938f:
      NScriptLoader::AddValuesSize< CDataEnumValue >(size, in);
      in.SkipAhead(bytes);
      break;
    case 0xbfa76afc:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPhaseRelay::DeepCopyTo(const SLdrPhaseRelay& from, SLdrPhaseRelay& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x18_ = from.x18_;
  to.mSpline = from.mSpline;
  to.x78_ = from.x78_;
  to.x7c_ = from.x7c_;
  to.x7d_ = from.x7d_;
}

SLdrPhaseRelay SLdrPhaseRelay::MakeCopy(const SLdrPhaseRelay& from) {
  SLdrPhaseRelay copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPhaseRelay);

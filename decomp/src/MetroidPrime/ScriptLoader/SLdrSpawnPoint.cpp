// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSpawnPoint.hpp"

SLdrSpawnPoint::SLdrSpawnPoint()
: x18_(true)
, x19_(false)
, x1a_(false)
, x1b_(true)
, x1c_(true)
, x1d_(true) {}

SLdrSpawnPoint::~SLdrSpawnPoint() {}

void SLdrSpawnPoint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSpawnPoint::Load(SLdrSpawnPoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe0e79f86:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x003f3aa5:
      to.x18_ = in.ReadBool();
      break;
    case 0xc108a141:
      to.x19_ = in.ReadBool();
      break;
    case 0x0a298655:
      to.x1a_ = in.ReadBool();
      break;
    case 0xc06a994d:
      to.x1b_ = in.ReadBool();
      break;
    case 0x946f02bf:
      to.x1c_ = in.ReadBool();
      break;
    case 0xddf03d8c:
      to.x1d_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSpawnPoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe0e79f86:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSpawnPoint::DeepCopyTo(const SLdrSpawnPoint& from, SLdrSpawnPoint& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x18_ = from.x18_;
  to.x19_ = from.x19_;
  to.x1a_ = from.x1a_;
  to.x1b_ = from.x1b_;
  to.x1c_ = from.x1c_;
  to.x1d_ = from.x1d_;
}

SLdrSpawnPoint SLdrSpawnPoint::MakeCopy(const SLdrSpawnPoint& from) {
  SLdrSpawnPoint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSpawnPoint);

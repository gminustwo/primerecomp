// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSurfaceGenerator.hpp"

SLdrSurfaceGenerator::SLdrSurfaceGenerator()
: x28_(1)
, x2c_(1)
, x30_(0)
, x34_(0)
, x38_(0)
, x3c_(0)
, x40_(0)
, x44_(0)
, x48_(0)
, x4c_(false)
, x4d_(false)
, x4e_(false)
, x4f_(false)
, x50_(false) {}

SLdrSurfaceGenerator::~SLdrSurfaceGenerator() {}

void SLdrSurfaceGenerator::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSurfaceGenerator::Load(SLdrSurfaceGenerator& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6741fecb:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x1e19e10c:
      to.x18_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x07743c37:
      to.x28_ = in.ReadInt32();
      break;
    case 0xf213dca1:
      to.x2c_ = in.ReadInt32();
      break;
    case 0x45d32a8b:
      to.x30_ = in.ReadUint32();
      break;
    case 0x805ff65f:
      to.x34_ = in.ReadUint32();
      break;
    case 0x9210838b:
      to.x38_ = in.ReadUint32();
      break;
    case 0xd43375c4:
      to.x3c_ = in.ReadUint32();
      break;
    case 0x59bf65f1:
      to.x40_ = in.ReadUint32();
      break;
    case 0x949841b2:
      to.x44_ = in.ReadUint32();
      break;
    case 0xbd591000:
      to.x48_ = in.ReadUint32();
      break;
    case 0x13a3ba9c:
      to.x4c_ = in.ReadBool();
      break;
    case 0x48cfa6e2:
      to.x4d_ = in.ReadBool();
      break;
    case 0x19e969a5:
      to.x4e_ = in.ReadBool();
      break;
    case 0x18246c92:
      to.x4f_ = in.ReadBool();
      break;
    case 0xe4a3bfdb:
      to.x50_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSurfaceGenerator::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6741fecb:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x1e19e10c:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSurfaceGenerator::DeepCopyTo(const SLdrSurfaceGenerator& from, SLdrSurfaceGenerator& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x4d_ = from.x4d_;
  to.x4e_ = from.x4e_;
  to.x4f_ = from.x4f_;
  to.x50_ = from.x50_;
}

SLdrSurfaceGenerator SLdrSurfaceGenerator::MakeCopy(const SLdrSurfaceGenerator& from) {
  SLdrSurfaceGenerator copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSurfaceGenerator);

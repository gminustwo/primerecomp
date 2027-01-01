// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRespawn.hpp"

SLdrRespawn::SLdrRespawn()
: x18_(25.0f)
, x1c_(1e+02f)
, x20_(5.0f)
, x24_(15.0f)
, x28_(2e+02f)
, x2c_(5.0f)
, x30_(1.0f)
, x34_(1.0f)
, x38_(1e+02f)
, x3c_(1.5e+02f)
, x40_(3e+01f)
, x44_(3e+01f)
, x48_(false)
, x49_(true)
, x4a_(true)
, x4b_(false)
, x4c_(true)
, x4d_(false)
, x4e_(true)
, x4f_(true)
, x50_(true)
, x51_(true)
, x52_(false)
, x53_(false)
, x54_(false)
, x55_(true)
, x56_(true)
, x57_(false)
, x58_(true)
, x59_(true) {}

SLdrRespawn::~SLdrRespawn() {}

void SLdrRespawn::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRespawn::Load(SLdrRespawn& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x207fa632:
      to.x8_ = NScriptLoader::LoadTypedef< SLdrFSMData >(in, context);
      break;
    case 0xee2f13bd:
      to.x18_ = in.ReadReal32();
      break;
    case 0xef02f369:
      to.x1c_ = in.ReadReal32();
      break;
    case 0xcfa2bf79:
      to.x20_ = in.ReadReal32();
      break;
    case 0xa4312c51:
      to.x24_ = in.ReadReal32();
      break;
    case 0x3f867032:
      to.x28_ = in.ReadReal32();
      break;
    case 0x832e3481:
      to.x2c_ = in.ReadReal32();
      break;
    case 0x53b35e6c:
      to.x30_ = in.ReadReal32();
      break;
    case 0xc80bbeec:
      to.x34_ = in.ReadReal32();
      break;
    case 0x64b957b4:
      to.x38_ = in.ReadReal32();
      break;
    case 0xe7b777f2:
      to.x3c_ = in.ReadReal32();
      break;
    case 0xb1d42c26:
      to.x40_ = in.ReadReal32();
      break;
    case 0x88bd660f:
      to.x44_ = in.ReadReal32();
      break;
    case 0xb99a9fa4:
      to.x48_ = in.ReadBool();
      break;
    case 0xc3d1bd45:
      to.x49_ = in.ReadBool();
      break;
    case 0x2b213d1a:
      to.x4a_ = in.ReadBool();
      break;
    case 0xd4b2a1be:
      to.x4b_ = in.ReadBool();
      break;
    case 0xd06121af:
      to.x4c_ = in.ReadBool();
      break;
    case 0x5392e41b:
      to.x4d_ = in.ReadBool();
      break;
    case 0x4224cbe6:
      to.x4e_ = in.ReadBool();
      break;
    case 0x68e4f635:
      to.x4f_ = in.ReadBool();
      break;
    case 0x63da8221:
      to.x50_ = in.ReadBool();
      break;
    case 0xb2c7c9df:
      to.x51_ = in.ReadBool();
      break;
    case 0x037c2133:
      to.x52_ = in.ReadBool();
      break;
    case 0x9563630b:
      to.x53_ = in.ReadBool();
      break;
    case 0x8faba88f:
      to.x54_ = in.ReadBool();
      break;
    case 0xa8209738:
      to.x55_ = in.ReadBool();
      break;
    case 0xb2bd0e78:
      to.x56_ = in.ReadBool();
      break;
    case 0x46e5a833:
      to.x57_ = in.ReadBool();
      break;
    case 0xf0a6e042:
      to.x58_ = in.ReadBool();
      break;
    case 0xb377e8b7:
      to.x59_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRespawn::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x207fa632:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRespawn::DeepCopyTo(const SLdrRespawn& from, SLdrRespawn& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x49_ = from.x49_;
  to.x4a_ = from.x4a_;
  to.x4b_ = from.x4b_;
  to.x4c_ = from.x4c_;
  to.x4d_ = from.x4d_;
  to.x4e_ = from.x4e_;
  to.x4f_ = from.x4f_;
  to.x50_ = from.x50_;
  to.x51_ = from.x51_;
  to.x52_ = from.x52_;
  to.x53_ = from.x53_;
  to.x54_ = from.x54_;
  to.x55_ = from.x55_;
  to.x56_ = from.x56_;
  to.x57_ = from.x57_;
  to.x58_ = from.x58_;
  to.x59_ = from.x59_;
}

SLdrRespawn SLdrRespawn::MakeCopy(const SLdrRespawn& from) {
  SLdrRespawn copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRespawn);

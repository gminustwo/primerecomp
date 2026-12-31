// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGenerator.hpp"

SLdrGenerator::SLdrGenerator()
: x8_(CVector3f(0.0f, 0.0f, 0.0f))
, x14_(CVector3f(0.0f, 0.0f, 0.0f))
, x28_(1)
, x2c_(1)
, x30_(1)
, mGeneratorLocations(ELdrGeneratorLocations(0))
, mGeneratorRotationOverride(ELdrGeneratorRotationOverride(0))
, x3c_(1.0f)
, x40_(1.0f)
, x44_(true)
, x45_(false)
, x46_(false)
, x47_(false)
, x48_(false)
, x49_(false)
, x4a_(false)
, x4b_(false)
, x4c_(false)
, x4d_(false)
, x4e_(false)
, x4f_(false)
, x50_(true) {}

SLdrGenerator::~SLdrGenerator() {}

void SLdrGenerator::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGenerator::Load(SLdrGenerator& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x514a953a:
      to.x8_ = CVector3f(in);
      break;
    case 0x067afa0c:
      to.x14_ = CVector3f(in);
      break;
    case 0x83692111:
      SLdrGenerateDeleterOptions::Load(to.mGenerateDeleterOptions, in, context);
      break;
    case 0xefad2e19:
      to.x28_ = in.ReadInt32();
      break;
    case 0x4e4aad5f:
      to.x2c_ = in.ReadInt32();
      break;
    case 0x1556eda2:
      to.x30_ = in.ReadInt32();
      break;
    case 0xc6efb40c:
      to.mGeneratorLocations = LdrToEnum_GeneratorLocations(in);
      break;
    case 0x2dab9d9f:
      to.mGeneratorRotationOverride = LdrToEnum_GeneratorRotationOverride(in);
      break;
    case 0xcf334eba:
      to.x3c_ = in.ReadReal32();
      break;
    case 0x5595d03a:
      to.x40_ = in.ReadReal32();
      break;
    case 0x30662030:
      to.x44_ = in.ReadBool();
      break;
    case 0x56df3551:
      to.x45_ = in.ReadBool();
      break;
    case 0x71ad7014:
      to.x46_ = in.ReadBool();
      break;
    case 0xc06e95cf:
      to.x47_ = in.ReadBool();
      break;
    case 0xbfee69c1:
      to.x48_ = in.ReadBool();
      break;
    case 0x9b3a0746:
      to.x49_ = in.ReadBool();
      break;
    case 0x5fe10c26:
      to.x4a_ = in.ReadBool();
      break;
    case 0x7bac0909:
      to.x4b_ = in.ReadBool();
      break;
    case 0x6916a22e:
      to.x4c_ = in.ReadBool();
      break;
    case 0x815433c9:
      to.x4d_ = in.ReadBool();
      break;
    case 0x5df30358:
      to.x4e_ = in.ReadBool();
      break;
    case 0xc1b93338:
      to.x4f_ = in.ReadBool();
      break;
    case 0xc2ed71dc:
      to.x50_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGenerator::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x83692111:
      size += SLdrGenerateDeleterOptions::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrGenerator::DeepCopyTo(const SLdrGenerator& from, SLdrGenerator& to) {
  to.x8_ = from.x8_;
  to.x14_ = from.x14_;
  SLdrGenerateDeleterOptions::DeepCopyTo(from.mGenerateDeleterOptions, to.mGenerateDeleterOptions);
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
  to.mGeneratorLocations = from.mGeneratorLocations;
  to.mGeneratorRotationOverride = from.mGeneratorRotationOverride;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x45_ = from.x45_;
  to.x46_ = from.x46_;
  to.x47_ = from.x47_;
  to.x48_ = from.x48_;
  to.x49_ = from.x49_;
  to.x4a_ = from.x4a_;
  to.x4b_ = from.x4b_;
  to.x4c_ = from.x4c_;
  to.x4d_ = from.x4d_;
  to.x4e_ = from.x4e_;
  to.x4f_ = from.x4f_;
  to.x50_ = from.x50_;
}

SLdrGenerator SLdrGenerator::MakeCopy(const SLdrGenerator& from) {
  SLdrGenerator copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGenerator);

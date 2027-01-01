// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrImpulseDriver.hpp"

SLdrImpulseDriver::SLdrImpulseDriver()
: x78_(0.0f)
, x7c_(1.0f)
, x80_(2.0f)
, x84_(0.0f)
, x88_(1.0f)
, x8c_(9e+01f)
, x90_(1e+01f)
, x94_(false)
, x95_(false)
, x96_(false)
, x97_(false) {}

SLdrImpulseDriver::~SLdrImpulseDriver() {}

void SLdrImpulseDriver::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrImpulseDriver::Load(SLdrImpulseDriver& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x408486fc:
      SLdrImpulseDriverImpulseData::Load(to.x8_, in, context);
      break;
    case 0xa854119e:
      SLdrImpulseDriverImpulseData::Load(to.x20_, in, context);
      break;
    case 0x6d2ee98b:
      SLdrImpulseDriverSoundData::Load(to.x38_, in, context);
      break;
    case 0x4775e0d3:
      SLdrImpulseDriverSoundData::Load(to.x40_, in, context);
      break;
    case 0xb45958f0:
      SLdrImpulseDriverSoundData::Load(to.x48_, in, context);
      break;
    case 0xc8ee6a16:
      NScriptLoader::LoadStructures(to.x50_, in, context);
      break;
    case 0xaa0c6073:
      to.x78_ = in.ReadReal32();
      break;
    case 0x1f97edbd:
      to.x7c_ = in.ReadReal32();
      break;
    case 0x058e430e:
      to.x80_ = in.ReadReal32();
      break;
    case 0x2f50eee0:
      to.x84_ = in.ReadReal32();
      break;
    case 0x62c95cd1:
      to.x88_ = in.ReadReal32();
      break;
    case 0xdf5a1627:
      to.x8c_ = in.ReadReal32();
      break;
    case 0x6e977b11:
      to.x90_ = in.ReadReal32();
      break;
    case 0x068eb0b2:
      to.x94_ = in.ReadBool();
      break;
    case 0xee5cb877:
      to.x95_ = in.ReadBool();
      break;
    case 0x78393680:
      to.x96_ = in.ReadBool();
      break;
    case 0x9954ec72:
      to.x97_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrImpulseDriver::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x408486fc:
      size += SLdrImpulseDriverImpulseData::CalculateAllocatedMemorySize(in);
      break;
    case 0xa854119e:
      size += SLdrImpulseDriverImpulseData::CalculateAllocatedMemorySize(in);
      break;
    case 0x6d2ee98b:
      size += SLdrImpulseDriverSoundData::CalculateAllocatedMemorySize(in);
      break;
    case 0x4775e0d3:
      size += SLdrImpulseDriverSoundData::CalculateAllocatedMemorySize(in);
      break;
    case 0xb45958f0:
      size += SLdrImpulseDriverSoundData::CalculateAllocatedMemorySize(in);
      break;
    case 0xc8ee6a16:
      NScriptLoader::AddListSize< SLdrImpulseDriverCondition >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrImpulseDriver::DeepCopyTo(const SLdrImpulseDriver& from, SLdrImpulseDriver& to) {
  SLdrImpulseDriverImpulseData::DeepCopyTo(from.x8_, to.x8_);
  SLdrImpulseDriverImpulseData::DeepCopyTo(from.x20_, to.x20_);
  SLdrImpulseDriverSoundData::DeepCopyTo(from.x38_, to.x38_);
  SLdrImpulseDriverSoundData::DeepCopyTo(from.x40_, to.x40_);
  SLdrImpulseDriverSoundData::DeepCopyTo(from.x48_, to.x48_);
  NScriptLoader::DeepCopy(from.x50_, to.x50_);
  to.x78_ = from.x78_;
  to.x7c_ = from.x7c_;
  to.x80_ = from.x80_;
  to.x84_ = from.x84_;
  to.x88_ = from.x88_;
  to.x8c_ = from.x8c_;
  to.x90_ = from.x90_;
  to.x94_ = from.x94_;
  to.x95_ = from.x95_;
  to.x96_ = from.x96_;
  to.x97_ = from.x97_;
}

SLdrImpulseDriver SLdrImpulseDriver::MakeCopy(const SLdrImpulseDriver& from) {
  SLdrImpulseDriver copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrImpulseDriver);

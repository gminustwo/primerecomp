// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimGridDriverTrackObject.hpp"

SLdrAnimGridDriverTrackObject::SLdrAnimGridDriverTrackObject()
: x30_(rstl::string_l(""))
, x48_(0)
, x4c_(0.0f)
, x50_(0.0f)
, x54_(1)
, x58_(1)
, x5c_(2)
, x60_(false)
, x61_(false)
, x62_(false) {}

SLdrAnimGridDriverTrackObject::~SLdrAnimGridDriverTrackObject() {}

ETypedefInterfaceType SLdrAnimGridDriverTrackObject::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xfe714ac1); }

void SLdrAnimGridDriverTrackObject::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAnimGridDriverTrackObject::Clone() const {
  rstl::ncrc_ptr< SLdrAnimGridDriverTrackObject > copy = rstl::make_ncrc_ptr< SLdrAnimGridDriverTrackObject >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAnimGridDriverTrackObject::Load(SLdrAnimGridDriverTrackObject& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x62743b96:
      SLdrAnimGridAxisTrackingData::Load(to.x8_, in, context);
      break;
    case 0x6e3c4cd9:
      SLdrAnimGridAxisTrackingData::Load(to.x1c_, in, context);
      break;
    case 0xd9c80f4c:
      to.x30_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x31cefe78:
      to.x48_ = in.ReadUint32();
      break;
    case 0xc210de18:
      to.x4c_ = in.ReadReal32();
      break;
    case 0xffcdaaaa:
      to.x50_ = in.ReadReal32();
      break;
    case 0x9a6f0399:
      to.x54_ = in.ReadInt32();
      break;
    case 0x2c733283:
      to.x58_ = in.ReadInt32();
      break;
    case 0xd25d62a5:
      to.x5c_ = in.ReadInt32();
      break;
    case 0x278c9867:
      to.x60_ = in.ReadBool();
      break;
    case 0xbb8789e6:
      to.x61_ = in.ReadBool();
      break;
    case 0xdf369d65:
      to.x62_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimGridDriverTrackObject::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x62743b96:
      size += SLdrAnimGridAxisTrackingData::CalculateAllocatedMemorySize(in);
      break;
    case 0x6e3c4cd9:
      size += SLdrAnimGridAxisTrackingData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAnimGridDriverTrackObject::DeepCopyTo(const SLdrAnimGridDriverTrackObject& from, SLdrAnimGridDriverTrackObject& to) {
  SLdrAnimGridAxisTrackingData::DeepCopyTo(from.x8_, to.x8_);
  SLdrAnimGridAxisTrackingData::DeepCopyTo(from.x1c_, to.x1c_);
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.x58_ = from.x58_;
  to.x5c_ = from.x5c_;
  to.x60_ = from.x60_;
  to.x61_ = from.x61_;
  to.x62_ = from.x62_;
}

SLdrAnimGridDriverTrackObject SLdrAnimGridDriverTrackObject::MakeCopy(const SLdrAnimGridDriverTrackObject& from) {
  SLdrAnimGridDriverTrackObject copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAnimGridDriverTrackObject);

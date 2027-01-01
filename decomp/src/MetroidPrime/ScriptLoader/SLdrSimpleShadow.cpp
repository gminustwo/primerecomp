// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSimpleShadow.hpp"

SLdrSimpleShadow::SLdrSimpleShadow()
: x8_(CObjectId::Invalid())
, x18_(rstl::string_l(""))
, x48_(0.5f)
, x4c_(0.5f)
, x50_(0.75f)
, x54_(0.75f)
, x58_(1.25f)
, x5c_(1.25f)
, x60_(0.2f)
, x64_(0.5f)
, x68_(0)
, x6c_(1)
, x70_(0.01f)
, x74_(false) {}

SLdrSimpleShadow::~SLdrSimpleShadow() {}

void SLdrSimpleShadow::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSimpleShadow::Load(SLdrSimpleShadow& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x67dff0b3:
      to.x8_ = CObjectId(in);
      break;
    case 0xe1811b8e:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xc673b016:
      SLdrLightDistanceAttenuation::Load(to.x30_, in, context);
      break;
    case 0xbb4200a9:
      SLdrLightDistanceAttenuation::Load(to.x3c_, in, context);
      break;
    case 0x58892b35:
      to.x48_ = in.ReadReal32();
      break;
    case 0x017940e8:
      to.x4c_ = in.ReadReal32();
      break;
    case 0xc02c6c18:
      to.x50_ = in.ReadReal32();
      break;
    case 0xeebb5e9b:
      to.x54_ = in.ReadReal32();
      break;
    case 0xda756041:
      to.x58_ = in.ReadReal32();
      break;
    case 0xc9444a0f:
      to.x5c_ = in.ReadReal32();
      break;
    case 0xa97d28ea:
      to.x60_ = in.ReadReal32();
      break;
    case 0xaa1fbaae:
      to.x64_ = in.ReadReal32();
      break;
    case 0x4a31b0d9:
      to.x68_ = in.ReadUint32();
      break;
    case 0xe2d25248:
      to.x6c_ = in.ReadInt32();
      break;
    case 0xe950006d:
      to.x70_ = in.ReadReal32();
      break;
    case 0x8b95978e:
      to.x74_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSimpleShadow::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc673b016:
      size += SLdrLightDistanceAttenuation::CalculateAllocatedMemorySize(in);
      break;
    case 0xbb4200a9:
      size += SLdrLightDistanceAttenuation::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSimpleShadow::DeepCopyTo(const SLdrSimpleShadow& from, SLdrSimpleShadow& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  SLdrLightDistanceAttenuation::DeepCopyTo(from.x30_, to.x30_);
  SLdrLightDistanceAttenuation::DeepCopyTo(from.x3c_, to.x3c_);
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.x58_ = from.x58_;
  to.x5c_ = from.x5c_;
  to.x60_ = from.x60_;
  to.x64_ = from.x64_;
  to.x68_ = from.x68_;
  to.x6c_ = from.x6c_;
  to.x70_ = from.x70_;
  to.x74_ = from.x74_;
}

SLdrSimpleShadow SLdrSimpleShadow::MakeCopy(const SLdrSimpleShadow& from) {
  SLdrSimpleShadow copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSimpleShadow);

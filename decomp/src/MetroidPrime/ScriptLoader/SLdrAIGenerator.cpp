// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAIGenerator.hpp"

SLdrAIGenerator::SLdrAIGenerator()
: x38_(rstl::string_l("_attach"))
, x50_(rstl::string_l(""))
, x98_(CDataEnumValue::Invalid())
, x9c_(3)
, xa0_(1)
, xa4_(0)
, xa8_(5.0f)
, xac_(1e+01f)
, xb0_(5.0f)
, xb4_(3.0f)
, xb8_(45.0f)
, mAIGeneratorSelectionMethod(ELdrAIGeneratorSelectionMethod(2))
, xc0_(3e+01f)
, xc4_(3e+01f)
, xc8_(8.0f)
, xcc_(false)
, xcd_(true)
, xce_(false)
, xcf_(false)
, xd0_(true)
, xd1_(false)
, xd2_(false)
, xd3_(false)
, xd4_(false)
, xd5_(false) {}

SLdrAIGenerator::~SLdrAIGenerator() {}

void SLdrAIGenerator::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAIGenerator::Load(SLdrAIGenerator& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8188a880:
      SLdrMinMaxDouble::Load(to.mMinMaxDouble, in, context);
      break;
    case 0xeea33a0b:
      NScriptLoader::LoadTexts(to.x10_, in, context);
      break;
    case 0x0e2b391c:
      to.x38_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xa0b4c4a5:
      to.x50_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xe41b1616:
      NScriptLoader::LoadTexts(to.x68_, in, context);
      break;
    case 0x7e6277be:
      SLdrGenerateDeleterOptions::Load(to.mGenerateDeleterOptions, in, context);
      break;
    case 0x6515ae39:
      to.x98_ = CDataEnumValue(in);
      break;
    case 0x71223f83:
      to.x9c_ = in.ReadInt32();
      break;
    case 0xf160fd0a:
      to.xa0_ = in.ReadInt32();
      break;
    case 0xb2bc8a42:
      to.xa4_ = in.ReadUint32();
      break;
    case 0x463a26d3:
      to.xa8_ = in.ReadReal32();
      break;
    case 0xd659d8d6:
      to.xac_ = in.ReadReal32();
      break;
    case 0xc6c5e4c4:
      to.xb0_ = in.ReadReal32();
      break;
    case 0x44ea3022:
      to.xb4_ = in.ReadReal32();
      break;
    case 0xecbd4ab5:
      to.xb8_ = in.ReadReal32();
      break;
    case 0xa401eef3:
      to.mAIGeneratorSelectionMethod = LdrToEnum_AIGeneratorSelectionMethod(in);
      break;
    case 0x760b48f4:
      to.xc0_ = in.ReadReal32();
      break;
    case 0x6e62a30e:
      to.xc4_ = in.ReadReal32();
      break;
    case 0x97728fc3:
      to.xc8_ = in.ReadReal32();
      break;
    case 0x7099c7be:
      to.xcc_ = in.ReadBool();
      break;
    case 0x98b00d92:
      to.xcd_ = in.ReadBool();
      break;
    case 0x491214f7:
      to.xce_ = in.ReadBool();
      break;
    case 0x8270bc79:
      to.xcf_ = in.ReadBool();
      break;
    case 0x6be9d148:
      to.xd0_ = in.ReadBool();
      break;
    case 0x831844e2:
      to.xd1_ = in.ReadBool();
      break;
    case 0x5d110dc5:
      to.xd2_ = in.ReadBool();
      break;
    case 0x6d9ac985:
      to.xd3_ = in.ReadBool();
      break;
    case 0x902c72cc:
      to.xd4_ = in.ReadBool();
      break;
    case 0xb7928e33:
      to.xd5_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAIGenerator::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8188a880:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    case 0xeea33a0b:
      NScriptLoader::AddListSize< rstl::string >(size, in);
      break;
    case 0xe41b1616:
      NScriptLoader::AddListSize< rstl::string >(size, in);
      break;
    case 0x7e6277be:
      size += SLdrGenerateDeleterOptions::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAIGenerator::DeepCopyTo(const SLdrAIGenerator& from, SLdrAIGenerator& to) {
  SLdrMinMaxDouble::DeepCopyTo(from.mMinMaxDouble, to.mMinMaxDouble);
  NScriptLoader::DeepCopy(from.x10_, to.x10_);
  NScriptLoader::DeepCopy(from.x38_, to.x38_);
  NScriptLoader::DeepCopy(from.x50_, to.x50_);
  NScriptLoader::DeepCopy(from.x68_, to.x68_);
  SLdrGenerateDeleterOptions::DeepCopyTo(from.mGenerateDeleterOptions, to.mGenerateDeleterOptions);
  to.x98_ = from.x98_;
  to.x9c_ = from.x9c_;
  to.xa0_ = from.xa0_;
  to.xa4_ = from.xa4_;
  to.xa8_ = from.xa8_;
  to.xac_ = from.xac_;
  to.xb0_ = from.xb0_;
  to.xb4_ = from.xb4_;
  to.xb8_ = from.xb8_;
  to.mAIGeneratorSelectionMethod = from.mAIGeneratorSelectionMethod;
  to.xc0_ = from.xc0_;
  to.xc4_ = from.xc4_;
  to.xc8_ = from.xc8_;
  to.xcc_ = from.xcc_;
  to.xcd_ = from.xcd_;
  to.xce_ = from.xce_;
  to.xcf_ = from.xcf_;
  to.xd0_ = from.xd0_;
  to.xd1_ = from.xd1_;
  to.xd2_ = from.xd2_;
  to.xd3_ = from.xd3_;
  to.xd4_ = from.xd4_;
  to.xd5_ = from.xd5_;
}

SLdrAIGenerator SLdrAIGenerator::MakeCopy(const SLdrAIGenerator& from) {
  SLdrAIGenerator copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAIGenerator);

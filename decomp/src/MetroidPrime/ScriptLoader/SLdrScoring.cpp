// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScoring.hpp"

SLdrScoring::SLdrScoring()
: x30_(rstl::string_l(""))
, x9c_(CObjectId::Invalid())
, xac_(1.0f)
, xb0_(1e+01f)
, xb4_(8.0f)
, xb8_(1e+02f)
, xbc_(3e+02f)
, xc0_(2.4e+02f)
, xc4_(1.0f)
, xc8_(1.0f)
, xcc_(0)
, xd0_(false) {}

SLdrScoring::~SLdrScoring() {}

void SLdrScoring::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrScoring::Load(SLdrScoring& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x60e079ae:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    case 0x3c6b87f6:
      to.x30_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xd78e9ac8:
      NScriptLoader::LoadStructures(to.x48_, in, context);
      break;
    case 0x1375ed9f:
      SLdrCollisionFilters::Load(to.x70_, in, context);
      break;
    case 0x348df807:
      SLdrCollisionFilters::Load(to.x86_, in, context);
      break;
    case 0xa3678ce8:
      to.x9c_ = CObjectId(in);
      break;
    case 0x3cd73365:
      to.xac_ = in.ReadReal32();
      break;
    case 0x0eae52fa:
      to.xb0_ = in.ReadReal32();
      break;
    case 0xc5d57224:
      to.xb4_ = in.ReadReal32();
      break;
    case 0xf9dcf593:
      to.xb8_ = in.ReadReal32();
      break;
    case 0xeee71054:
      to.xbc_ = in.ReadReal32();
      break;
    case 0xab98efa9:
      to.xc0_ = in.ReadReal32();
      break;
    case 0xb09d313d:
      to.xc4_ = in.ReadReal32();
      break;
    case 0xb409d703:
      to.xc8_ = in.ReadReal32();
      break;
    case 0x80504078:
      to.xcc_ = in.ReadUint32();
      break;
    case 0xee9ccfbc:
      to.xd0_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScoring::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x60e079ae:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    case 0xd78e9ac8:
      NScriptLoader::AddListSize< SLdrScorableTypeScoreBonus >(size, in);
      break;
    case 0x1375ed9f:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    case 0x348df807:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScoring::DeepCopyTo(const SLdrScoring& from, SLdrScoring& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  NScriptLoader::DeepCopy(from.x48_, to.x48_);
  SLdrCollisionFilters::DeepCopyTo(from.x70_, to.x70_);
  SLdrCollisionFilters::DeepCopyTo(from.x86_, to.x86_);
  to.x9c_ = from.x9c_;
  to.xac_ = from.xac_;
  to.xb0_ = from.xb0_;
  to.xb4_ = from.xb4_;
  to.xb8_ = from.xb8_;
  to.xbc_ = from.xbc_;
  to.xc0_ = from.xc0_;
  to.xc4_ = from.xc4_;
  to.xc8_ = from.xc8_;
  to.xcc_ = from.xcc_;
  to.xd0_ = from.xd0_;
}

SLdrScoring SLdrScoring::MakeCopy(const SLdrScoring& from) {
  SLdrScoring copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrScoring);

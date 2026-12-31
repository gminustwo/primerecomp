// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureAiming.hpp"

SLdrCreatureAiming::SLdrCreatureAiming()
: x8_(rstl::string_l(""))
, x20_(CVector3f(0.0f, 0.0f, 0.0f))
, x30_(rstl::string_l(""))
, x48_(rstl::string_l(""))
, x60_(rstl::string_l(""))
, x78_(rstl::string_l(""))
, xb8_(3.6e+02f)
, xbc_(1.8e+02f)
, xc0_(1.8e+02f)
, mAimLeadTime(0.0f) {}

SLdrCreatureAiming::~SLdrCreatureAiming() {}

void SLdrCreatureAiming::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureAiming::Load(SLdrCreatureAiming& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x229f6ea4:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xd76f431e:
      to.x20_ = CVector3f(in);
      break;
    case 0x7f374aeb:
      to.x30_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x81e4ee49:
      to.x48_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xf9e3a383:
      to.x60_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x8659feca:
      to.x78_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x774153fe:
      NScriptLoader::LoadTypedefs(to.x90_, in, context);
      break;
    case 0xee4750ae:
      to.xb8_ = in.ReadReal32();
      break;
    case 0xdc38a2e2:
      to.xbc_ = in.ReadReal32();
      break;
    case 0xaac5f6e9:
      to.xc0_ = in.ReadReal32();
      break;
    case 0x2aca6b6e:
      to.mAimLeadTime = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureAiming::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x774153fe:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIAimTargeting > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureAiming::DeepCopyTo(const SLdrCreatureAiming& from, SLdrCreatureAiming& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x20_ = from.x20_;
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  NScriptLoader::DeepCopy(from.x48_, to.x48_);
  NScriptLoader::DeepCopy(from.x60_, to.x60_);
  NScriptLoader::DeepCopy(from.x78_, to.x78_);
  NScriptLoader::DeepCopy(from.x90_, to.x90_);
  to.xb8_ = from.xb8_;
  to.xbc_ = from.xbc_;
  to.xc0_ = from.xc0_;
  to.mAimLeadTime = from.mAimLeadTime;
}

SLdrCreatureAiming SLdrCreatureAiming::MakeCopy(const SLdrCreatureAiming& from) {
  SLdrCreatureAiming copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureAiming);

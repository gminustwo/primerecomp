// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureHealth.hpp"

SLdrCreatureHealth::SLdrCreatureHealth()
: xa8_(CColor4f(1.0f, 0.0f, 0.0f, 1.0f))
, xb8_(CColor4f(1.0f, 1.0f, 0.0f, 1.0f))
, xc8_(rstl::string_l(""))
, xe0_(rstl::string_l(""))
, xf8_(100)
, xfc_(1.0f)
, mActionOnDeath(ELdrActionOnDeath(1))
, x104_(1e+02f)
, x108_(0.33f)
, x10c_(0.33f)
, x110_(false)
, x111_(false)
, x112_(true)
, x113_(false)
, x114_(false) {}

SLdrCreatureHealth::~SLdrCreatureHealth() {}

void SLdrCreatureHealth::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureHealth::Load(SLdrCreatureHealth& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x934d541f:
      SLdrDamageVulnerability::Load(to.mDamageVulnerability, in, context);
      break;
    case 0x1c59f0c1:
      NScriptLoader::LoadStructures(to.x80_, in, context);
      break;
    case 0x8cfe9650:
      to.xa8_ = CColor4f(in);
      break;
    case 0x6ab6cbe4:
      to.xb8_ = CColor4f(in);
      break;
    case 0x186ecd8a:
      to.xc8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xc79a502e:
      to.xe0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x54059e3f:
      to.xf8_ = in.ReadInt32();
      break;
    case 0xf4673a30:
      to.xfc_ = in.ReadReal32();
      break;
    case 0xd342cc1a:
      to.mActionOnDeath = LdrToEnum_ActionOnDeath(in);
      break;
    case 0x78c4fa12:
      to.x104_ = in.ReadReal32();
      break;
    case 0xdf87059f:
      to.x108_ = in.ReadReal32();
      break;
    case 0x316250f6:
      to.x10c_ = in.ReadReal32();
      break;
    case 0x8cae5761:
      to.x110_ = in.ReadBool();
      break;
    case 0x34c1fe16:
      to.x111_ = in.ReadBool();
      break;
    case 0xc93896bf:
      to.x112_ = in.ReadBool();
      break;
    case 0xabeaf3ea:
      to.x113_ = in.ReadBool();
      break;
    case 0x22e3cdf9:
      to.x114_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureHealth::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x934d541f:
      size += SLdrDamageVulnerability::CalculateAllocatedMemorySize(in);
      break;
    case 0x1c59f0c1:
      NScriptLoader::AddListSize< SLdrDamageVulnerabilityWithDataEnum >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureHealth::DeepCopyTo(const SLdrCreatureHealth& from, SLdrCreatureHealth& to) {
  SLdrDamageVulnerability::DeepCopyTo(from.mDamageVulnerability, to.mDamageVulnerability);
  NScriptLoader::DeepCopy(from.x80_, to.x80_);
  to.xa8_ = from.xa8_;
  to.xb8_ = from.xb8_;
  NScriptLoader::DeepCopy(from.xc8_, to.xc8_);
  NScriptLoader::DeepCopy(from.xe0_, to.xe0_);
  to.xf8_ = from.xf8_;
  to.xfc_ = from.xfc_;
  to.mActionOnDeath = from.mActionOnDeath;
  to.x104_ = from.x104_;
  to.x108_ = from.x108_;
  to.x10c_ = from.x10c_;
  to.x110_ = from.x110_;
  to.x111_ = from.x111_;
  to.x112_ = from.x112_;
  to.x113_ = from.x113_;
  to.x114_ = from.x114_;
}

SLdrCreatureHealth SLdrCreatureHealth::MakeCopy(const SLdrCreatureHealth& from) {
  SLdrCreatureHealth copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureHealth);

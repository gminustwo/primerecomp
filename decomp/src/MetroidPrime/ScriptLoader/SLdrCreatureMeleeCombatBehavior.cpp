// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureMeleeCombatBehavior.hpp"

SLdrCreatureMeleeCombatBehavior::SLdrCreatureMeleeCombatBehavior()
: xb0_(1e+01f)
, xb4_(1.0f)
, xb8_(1.5f)
, xbc_(1.0f)
, xc0_(0.52f)
, xc4_(4.0f)
, xc8_(1.0f)
, xcc_(1.0f)
, xd0_(1.0f)
, xd4_(3e+01f)
, xd8_(true)
, xd9_(true) {}

SLdrCreatureMeleeCombatBehavior::~SLdrCreatureMeleeCombatBehavior() {}

void SLdrCreatureMeleeCombatBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureMeleeCombatBehavior::Load(SLdrCreatureMeleeCombatBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc4db84fe:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    case 0x2be56af6:
      to.x30_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x301d16c2:
      NScriptLoader::LoadTypedefs(to.x40_, in, context);
      break;
    case 0x82cd18b7:
      to.x68_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x2d719bd3:
      NScriptLoader::LoadTypedefs(to.x78_, in, context);
      break;
    case 0x1752ba18:
      to.xa0_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x190052af:
      to.xb0_ = in.ReadReal32();
      break;
    case 0x252a5437:
      to.xb4_ = in.ReadReal32();
      break;
    case 0x2e1e1bcb:
      to.xb8_ = in.ReadReal32();
      break;
    case 0x898dc9ea:
      to.xbc_ = in.ReadReal32();
      break;
    case 0xbfb531f9:
      to.xc0_ = in.ReadReal32();
      break;
    case 0x13bb7ecc:
      to.xc4_ = in.ReadReal32();
      break;
    case 0x8af1b75d:
      to.xc8_ = in.ReadReal32();
      break;
    case 0xa60a672e:
      to.xcc_ = in.ReadReal32();
      break;
    case 0xb3d97b76:
      to.xd0_ = in.ReadReal32();
      break;
    case 0x287f5121:
      to.xd4_ = in.ReadReal32();
      break;
    case 0x1fa08b74:
      to.xd8_ = in.ReadBool();
      break;
    case 0x82140957:
      to.xd9_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureMeleeCombatBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc4db84fe:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureAction > >(size, in);
      break;
    case 0x2be56af6:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x301d16c2:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureAction > >(size, in);
      break;
    case 0x82cd18b7:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x2d719bd3:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureAction > >(size, in);
      break;
    case 0x1752ba18:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureMeleeCombatBehavior::DeepCopyTo(const SLdrCreatureMeleeCombatBehavior& from, SLdrCreatureMeleeCombatBehavior& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  NScriptLoader::DeepCopy(from.x40_, to.x40_);
  NScriptLoader::DeepCopy(from.x68_, to.x68_);
  NScriptLoader::DeepCopy(from.x78_, to.x78_);
  NScriptLoader::DeepCopy(from.xa0_, to.xa0_);
  to.xb0_ = from.xb0_;
  to.xb4_ = from.xb4_;
  to.xb8_ = from.xb8_;
  to.xbc_ = from.xbc_;
  to.xc0_ = from.xc0_;
  to.xc4_ = from.xc4_;
  to.xc8_ = from.xc8_;
  to.xcc_ = from.xcc_;
  to.xd0_ = from.xd0_;
  to.xd4_ = from.xd4_;
  to.xd8_ = from.xd8_;
  to.xd9_ = from.xd9_;
}

SLdrCreatureMeleeCombatBehavior SLdrCreatureMeleeCombatBehavior::MakeCopy(const SLdrCreatureMeleeCombatBehavior& from) {
  SLdrCreatureMeleeCombatBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureMeleeCombatBehavior);

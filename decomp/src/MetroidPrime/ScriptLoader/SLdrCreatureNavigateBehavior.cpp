// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureNavigateBehavior.hpp"

SLdrCreatureNavigateBehavior::SLdrCreatureNavigateBehavior()
: x30_(45.0f)
, x34_(1e+01f)
, x38_(5.0f)
, x3c_(1e+01f)
, x40_(false)
, x41_(false)
, x42_(true)
, x43_(false) {}

SLdrCreatureNavigateBehavior::~SLdrCreatureNavigateBehavior() {}

void SLdrCreatureNavigateBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureNavigateBehavior::Load(SLdrCreatureNavigateBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0a33e5f7:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    case 0x40d971af:
      to.x30_ = in.ReadReal32();
      break;
    case 0x3986a3bd:
      to.x34_ = in.ReadReal32();
      break;
    case 0x911256a9:
      to.x38_ = in.ReadReal32();
      break;
    case 0xb73c76c5:
      to.x3c_ = in.ReadReal32();
      break;
    case 0x1de16634:
      to.x40_ = in.ReadBool();
      break;
    case 0x6a6149e0:
      to.x41_ = in.ReadBool();
      break;
    case 0x6b12d579:
      to.x42_ = in.ReadBool();
      break;
    case 0xda2c3c1b:
      to.x43_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureNavigateBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0a33e5f7:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureNavigationLogic > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureNavigateBehavior::DeepCopyTo(const SLdrCreatureNavigateBehavior& from, SLdrCreatureNavigateBehavior& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x41_ = from.x41_;
  to.x42_ = from.x42_;
  to.x43_ = from.x43_;
}

SLdrCreatureNavigateBehavior SLdrCreatureNavigateBehavior::MakeCopy(const SLdrCreatureNavigateBehavior& from) {
  SLdrCreatureNavigateBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureNavigateBehavior);

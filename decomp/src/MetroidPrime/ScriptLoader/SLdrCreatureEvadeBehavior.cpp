// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureEvadeBehavior.hpp"

SLdrCreatureEvadeBehavior::SLdrCreatureEvadeBehavior()
: x120_(5.0f)
, mCooldown(0.0f)
, mNumEvadesBeforeMajor(0)
, mNumEvadesTime(0.0f)
, x130_(false)
, x131_(false)
, x132_(false)
, x133_(false)
, x134_(false)
, x135_(false)
, x136_(true)
, x137_(false) {}

SLdrCreatureEvadeBehavior::~SLdrCreatureEvadeBehavior() {}

void SLdrCreatureEvadeBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureEvadeBehavior::Load(SLdrCreatureEvadeBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5739f017:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    case 0x09eb2b46:
      NScriptLoader::LoadTypedefs(to.x30_, in, context);
      break;
    case 0xdf50eaa4:
      NScriptLoader::LoadTypedefs(to.x58_, in, context);
      break;
    case 0xc8346826:
      NScriptLoader::LoadTypedefs(to.x80_, in, context);
      break;
    case 0xb5a1b392:
      NScriptLoader::LoadTypedefs(to.xa8_, in, context);
      break;
    case 0xf32affef:
      NScriptLoader::LoadTypedefs(to.xd0_, in, context);
      break;
    case 0xf7e2d54b:
      NScriptLoader::LoadTypedefs(to.xf8_, in, context);
      break;
    case 0xbbc46e26:
      to.x120_ = in.ReadReal32();
      break;
    case 0x8be18a1c:
      to.mCooldown = in.ReadReal32();
      break;
    case 0xf5cf6aca:
      to.mNumEvadesBeforeMajor = in.ReadInt32();
      break;
    case 0x6f016ad7:
      to.mNumEvadesTime = in.ReadReal32();
      break;
    case 0x91ae0b03:
      to.x130_ = in.ReadBool();
      break;
    case 0x3c4730b2:
      to.x131_ = in.ReadBool();
      break;
    case 0x6008d388:
      to.x132_ = in.ReadBool();
      break;
    case 0x09d35099:
      to.x133_ = in.ReadBool();
      break;
    case 0x1113f83d:
      to.x134_ = in.ReadBool();
      break;
    case 0xfc27f18f:
      to.x135_ = in.ReadBool();
      break;
    case 0x70d3a776:
      to.x136_ = in.ReadBool();
      break;
    case 0x62e69e0f:
      to.x137_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureEvadeBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5739f017:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureCondition > >(size, in);
      break;
    case 0x09eb2b46:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureCondition > >(size, in);
      break;
    case 0xdf50eaa4:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureCondition > >(size, in);
      break;
    case 0xc8346826:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureCondition > >(size, in);
      break;
    case 0xb5a1b392:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureCondition > >(size, in);
      break;
    case 0xf32affef:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureCondition > >(size, in);
      break;
    case 0xf7e2d54b:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureCondition > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureEvadeBehavior::DeepCopyTo(const SLdrCreatureEvadeBehavior& from, SLdrCreatureEvadeBehavior& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  NScriptLoader::DeepCopy(from.x58_, to.x58_);
  NScriptLoader::DeepCopy(from.x80_, to.x80_);
  NScriptLoader::DeepCopy(from.xa8_, to.xa8_);
  NScriptLoader::DeepCopy(from.xd0_, to.xd0_);
  NScriptLoader::DeepCopy(from.xf8_, to.xf8_);
  to.x120_ = from.x120_;
  to.mCooldown = from.mCooldown;
  to.mNumEvadesBeforeMajor = from.mNumEvadesBeforeMajor;
  to.mNumEvadesTime = from.mNumEvadesTime;
  to.x130_ = from.x130_;
  to.x131_ = from.x131_;
  to.x132_ = from.x132_;
  to.x133_ = from.x133_;
  to.x134_ = from.x134_;
  to.x135_ = from.x135_;
  to.x136_ = from.x136_;
  to.x137_ = from.x137_;
}

SLdrCreatureEvadeBehavior SLdrCreatureEvadeBehavior::MakeCopy(const SLdrCreatureEvadeBehavior& from) {
  SLdrCreatureEvadeBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureEvadeBehavior);

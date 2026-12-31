// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"

SLdrCommonActionData::SLdrCommonActionData()
: mAction(CDataEnumValue::Invalid())
, mTokenType(CDataEnumValue::Invalid())
, mTeamAIAction(ELdrTeamAIAction(1))
, mCooldown(0.0f)
, mMaxUses(2147483647)
, mIdealDistance(1.5f)
, mHeight(0.0f)
, mPriority(0)
, mAttemptTimeout(3.0f)
, mEnabled(true)
, x9d_(false)
, x9e_(false)
, x9f_(false) {}

SLdrCommonActionData::~SLdrCommonActionData() {}

void SLdrCommonActionData::Load(SLdrCommonActionData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x496af922:
      to.mAction = CDataEnumValue(in);
      break;
    case 0x914ba9d7:
      to.mTokenType = CDataEnumValue(in);
      break;
    case 0x5f5b7082:
      NScriptLoader::LoadTypedefs(to.mSelectConditions, in, context);
      break;
    case 0xc0747a4a:
      NScriptLoader::LoadTypedefs(to.mUseConditions, in, context);
      break;
    case 0xa27210fc:
      NScriptLoader::LoadTypedefs(to.mCancelConditions, in, context);
      break;
    case 0xab2c63d4:
      to.mTeamAIAction = LdrToEnum_TeamAIAction(in);
      break;
    case 0xb269fdd9:
      to.mCooldown = in.ReadReal32();
      break;
    case 0x379f1e28:
      to.mMaxUses = in.ReadInt32();
      break;
    case 0x010a0ea7:
      to.mIdealDistance = in.ReadReal32();
      break;
    case 0x19d0594e:
      to.mHeight = in.ReadReal32();
      break;
    case 0xbef2ee1d:
      to.mPriority = in.ReadInt32();
      break;
    case 0xbe10ce1d:
      to.mAttemptTimeout = in.ReadReal32();
      break;
    case 0xb7abc594:
      to.mEnabled = in.ReadBool();
      break;
    case 0x1b785ce6:
      to.x9d_ = in.ReadBool();
      break;
    case 0xe3fdbddc:
      to.x9e_ = in.ReadBool();
      break;
    case 0x333c0b4b:
      to.x9f_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCommonActionData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5f5b7082:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureCondition > >(size, in);
      break;
    case 0xc0747a4a:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureCondition > >(size, in);
      break;
    case 0xa27210fc:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureCondition > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCommonActionData::DeepCopyTo(const SLdrCommonActionData& from, SLdrCommonActionData& to) {
  to.mAction = from.mAction;
  to.mTokenType = from.mTokenType;
  NScriptLoader::DeepCopy(from.mSelectConditions, to.mSelectConditions);
  NScriptLoader::DeepCopy(from.mUseConditions, to.mUseConditions);
  NScriptLoader::DeepCopy(from.mCancelConditions, to.mCancelConditions);
  to.mTeamAIAction = from.mTeamAIAction;
  to.mCooldown = from.mCooldown;
  to.mMaxUses = from.mMaxUses;
  to.mIdealDistance = from.mIdealDistance;
  to.mHeight = from.mHeight;
  to.mPriority = from.mPriority;
  to.mAttemptTimeout = from.mAttemptTimeout;
  to.mEnabled = from.mEnabled;
  to.x9d_ = from.x9d_;
  to.x9e_ = from.x9e_;
  to.x9f_ = from.x9f_;
}

SLdrCommonActionData SLdrCommonActionData::MakeCopy(const SLdrCommonActionData& from) {
  SLdrCommonActionData copy;
  DeepCopyTo(from, copy);
  return copy;
}

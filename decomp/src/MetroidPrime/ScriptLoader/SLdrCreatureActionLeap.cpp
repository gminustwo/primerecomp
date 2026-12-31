// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionLeap.hpp"

SLdrCreatureActionLeap::SLdrCreatureActionLeap()
: mActionAnimSet(0)
, mJumpHeight(2.0f)
, mTargetDistance(2.0f)
, mMinDistance(3.0f)
, mMaxHeightDifference(5.0f)
, mLaunchTime(0.0333f)
, mPredictionTime(0.16666667f)
, mJumpTime(1.0f)
, mPredictTarget(false)
, mUseJumpTime(false) {}

SLdrCreatureActionLeap::~SLdrCreatureActionLeap() {}

ETypedefInterfaceType SLdrCreatureActionLeap::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x14127d89); }

void SLdrCreatureActionLeap::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureActionLeap::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureActionLeap > copy = rstl::make_ncrc_ptr< SLdrCreatureActionLeap >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureActionLeap::Load(SLdrCreatureActionLeap& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3b56f9d0:
      SLdrCommonActionData::Load(to.mCommonActionData, in, context);
      break;
    case 0xd5c7bd0a:
      to.mCollisionFilter = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x96771a11:
      NScriptLoader::LoadTypedefs(to.mFollowUpActions, in, context);
      break;
    case 0x1835f015:
      to.mFollowUpActionSelector = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x909ee75f:
      to.mActionAnimSet = in.ReadUint32();
      break;
    case 0x563db34a:
      to.mJumpHeight = in.ReadReal32();
      break;
    case 0xe7a57310:
      to.mTargetDistance = in.ReadReal32();
      break;
    case 0x3a1e4ae7:
      to.mMinDistance = in.ReadReal32();
      break;
    case 0x6c691a87:
      to.mMaxHeightDifference = in.ReadReal32();
      break;
    case 0x5214badf:
      to.mLaunchTime = in.ReadReal32();
      break;
    case 0xed033723:
      to.mPredictionTime = in.ReadReal32();
      break;
    case 0x31d8b0aa:
      to.mJumpTime = in.ReadReal32();
      break;
    case 0x5697296a:
      to.mPredictTarget = in.ReadBool();
      break;
    case 0xecccf3f5:
      to.mUseJumpTime = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionLeap::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3b56f9d0:
      size += SLdrCommonActionData::CalculateAllocatedMemorySize(in);
      break;
    case 0xd5c7bd0a:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x96771a11:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICreatureAction > >(size, in);
      break;
    case 0x1835f015:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureActionLeap::DeepCopyTo(const SLdrCreatureActionLeap& from, SLdrCreatureActionLeap& to) {
  SLdrCommonActionData::DeepCopyTo(from.mCommonActionData, to.mCommonActionData);
  NScriptLoader::DeepCopy(from.mCollisionFilter, to.mCollisionFilter);
  NScriptLoader::DeepCopy(from.mFollowUpActions, to.mFollowUpActions);
  NScriptLoader::DeepCopy(from.mFollowUpActionSelector, to.mFollowUpActionSelector);
  to.mActionAnimSet = from.mActionAnimSet;
  to.mJumpHeight = from.mJumpHeight;
  to.mTargetDistance = from.mTargetDistance;
  to.mMinDistance = from.mMinDistance;
  to.mMaxHeightDifference = from.mMaxHeightDifference;
  to.mLaunchTime = from.mLaunchTime;
  to.mPredictionTime = from.mPredictionTime;
  to.mJumpTime = from.mJumpTime;
  to.mPredictTarget = from.mPredictTarget;
  to.mUseJumpTime = from.mUseJumpTime;
}

SLdrCreatureActionLeap SLdrCreatureActionLeap::MakeCopy(const SLdrCreatureActionLeap& from) {
  SLdrCreatureActionLeap copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureActionLeap);

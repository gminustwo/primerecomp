#include "Kyoto/Animation/CPASAnimState.hpp"

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/algorithm.hpp"

static const float skEpsilon = 1.1920929e-07f;

CPASAnimState::CPASAnimState(const CPASAnimState& other) = default;

CPASAnimState::CPASAnimState(int id) : mStateId(id), mVersion(NPASDatabase::kFV_Pas4) {}

CPASAnimState::CPASAnimState(int id, uint parmCount)
: mStateId(id), mParmInfos(parmCount, CPASParmInfo()), mVersion(NPASDatabase::kFV_Pas4) {}

CPASAnimState::CPASAnimState(NPASDatabase::EFileVersion version, CInputStream& in)
: mStateId(-1), mVersion(version) {
  mStateId = in.Get< int >();
  const uint parmCount = in.Get< uint >();
  const uint animCount = in.Get< uint >();

  mParmInfos.reserve(parmCount);
  mAnims.reserve(animCount);
  mSelectionCache.reserve(animCount);

  for (uint i = 0; i < parmCount; ++i) {
    mParmInfos.push_back(CPASParmInfo(version, in));
  }

  CPASAnimInfo::Values values;
  for (uint i = 0; i < animCount; ++i) {
    const int anim = in.Get< int >();
    values.clear();
    for (uint j = 0; j < parmCount; ++j) {
      CPASAnimParm::UParmValue value;
      switch (mParmInfos[j].GetParameterType()) {
      case CPASAnimParm::kPT_Int32:
        value.mInt = in.Get< int >();
        break;
      case CPASAnimParm::kPT_UInt32:
      case CPASAnimParm::kPT_Hash:
        value.mUint = in.Get< uint >();
        break;
      case CPASAnimParm::kPT_Float:
        value.mFloat = in.Get< float >();
        break;
      case CPASAnimParm::kPT_Bool:
        value.mBool = in.Get< bool >();
        break;
      case CPASAnimParm::kPT_Enum:
        value.mInt = in.Get< int >();
        break;
      default:
        value.mInt = 0;
        break;
      }
      values.push_back(value);
    }
    mAnims.push_back(CPASAnimInfo(anim, values));
  }
}

CPASAnimState::~CPASAnimState() {}

const CPASParmInfo& CPASAnimState::GetParameterInfo(uint index) const { return mParmInfos[index]; }

void CPASAnimState::SetParameterInfo(uint index, const CPASParmInfo& info) { mParmInfos[index] = info; }

const CPASAnimInfo& CPASAnimState::GetAnimInfoByIndex(uint index) const { return mAnims[index]; }

CPASAnimParm CPASAnimState::GetAnimParmDataByIndex(uint anim, uint parm) const {
  return mAnims[anim].GetAnimParmData(parm, mParmInfos[parm].GetParameterType());
}

void CPASAnimState::AddAnimParmData(int anim, const Parms& parms) {
  CPASAnimInfo::Values values;
  for (int i = 0; i < parms.size(); ++i) {
    values.push_back(parms[i].GetParameterValue());
  }
  mAnims.push_back(CPASAnimInfo(anim, values));
}

inline float CPASAnimState::ComputeWeight(const CPASParmInfo& info, const CPASAnimParm& parm,
                                          const CPASAnimParm::UParmValue& value) const {
  float weight = 0.f;
  switch (parm.GetParameterType()) {
  case CPASAnimParm::kPT_Int32:
  case CPASAnimParm::kPT_UInt32:
  case CPASAnimParm::kPT_Float:
  case CPASAnimParm::kPT_Bool:
  case CPASAnimParm::kPT_Enum:
    switch (info.GetWeightFunction()) {
    case CPASParmInfo::kWF_ExactMatch:
      weight = ComputeExactMatchWeight(info, parm, value);
      break;
    case CPASParmInfo::kWF_PercentError:
      weight = ComputePercentErrorWeight(info, parm, value);
      break;
    case CPASParmInfo::kWF_AngularPercent:
      weight = ComputeAngularPercentErrorWeight(info, parm, value);
      break;
    default:
      break;
    }
    break;
  case CPASAnimParm::kPT_Hash:
    if (info.GetWeightFunction() == CPASParmInfo::kWF_ExactMatch) {
      weight = ComputeExactMatchWeight(info, parm, value);
    }
    break;
  default:
    break;
  }
  return weight;
}

CPASSearchResult CPASAnimState::FindFirstAnimation(const Parms& parms, float weight, int ignore) const {
  for (int index = 0; index < mAnims.size(); ++index) {
    const CPASAnimInfo& anim = mAnims[index];
    if (anim.GetAnimId() == ignore) {
      continue;
    }

    float animWeight = mParmInfos.size() > 0 ? 0.f : 100.f;
    for (uint i = 0; i < uint(mParmInfos.size()); ++i) {
      const CPASParmInfo& info = mParmInfos[i];
      const CPASAnimParm::UParmValue& value = anim.GetAnimParmValue(i);
      const float parmWeight = info.GetParameterWeight();
      const float computedWeight = ComputeWeight(info, parms[i], value);
      if (parms[i].GetParameterType() != CPASAnimParm::kPT_None) {
        animWeight += parmWeight * computedWeight;
      }
    }
    if (uint(mParmInfos.size()) == 0) {
      animWeight = 100.f;
    }
    if (animWeight >= weight) {
      return CPASSearchResult(animWeight, anim.GetAnimId(), index);
    }
  }
  return CPASSearchResult(0.f, -1, -1);
}

float CPASAnimState::ComputeExactMatchWeight(const CPASParmInfo& info, const CPASAnimParm& parm,
                                             CPASAnimParm::UParmValue value) const {
  switch (parm.GetParameterType()) {
  case CPASAnimParm::kPT_Int32:
    return parm.GetInt32Value() == value.mInt ? 1.f : 0.f;
  case CPASAnimParm::kPT_UInt32:
    return parm.GetUint32Value() == value.mUint ? 1.f : 0.f;
  case CPASAnimParm::kPT_Float:
    return __builtin_fabsf(parm.GetReal32Value() - value.mFloat) < skEpsilon ? 1.f : 0.f;
  case CPASAnimParm::kPT_Bool:
    return parm.GetBoolValue() == value.mBool ? 1.f : 0.f;
  case CPASAnimParm::kPT_Enum:
    if (value.mInt == skAnyValue) {
      return 1.f;
    }
    return parm.GetEnumValue() == value.mInt ? 1.f : 0.f;
  case CPASAnimParm::kPT_Hash:
    if (value.mUint == 0) {
      return 1.f;
    }
    return parm.GetHashValue() == value.mUint ? 1.f : 0.f;
  default:
    return 0.f;
  }
}

float CPASAnimState::ComputePercentErrorWeight(const CPASParmInfo& info, const CPASAnimParm& parm,
                                               CPASAnimParm::UParmValue value) const {
  const CPASAnimParm::UParmValue& min = info.GetParameterMinValue();
  const CPASAnimParm::UParmValue& max = info.GetParameterMaxValue();
  float range = 0.f;
  float error = 0.f;
  switch (parm.GetParameterType()) {
  case CPASAnimParm::kPT_Int32:
    range = float(max.mInt - min.mInt);
    error = __builtin_fabsf(float(parm.GetInt32Value() - value.mInt));
    break;
  case CPASAnimParm::kPT_UInt32:
    range = float(max.mUint - min.mUint);
    if (parm.GetUint32Value() > value.mUint) {
      error = float(parm.GetUint32Value() - value.mUint);
    } else {
      error = float(value.mUint - parm.GetUint32Value());
    }
    break;
  case CPASAnimParm::kPT_Float:
    range = max.mFloat - min.mFloat;
    error = __builtin_fabsf(parm.GetReal32Value() - value.mFloat);
    break;
  case CPASAnimParm::kPT_Bool:
    error = parm.GetBoolValue() == value.mBool ? 0.f : 1.f;
    break;
  case CPASAnimParm::kPT_Enum:
    if (value.mInt != skAnyValue) {
      range = float(max.mInt - min.mInt);
      error = __builtin_fabsf(float(parm.GetEnumValue() - value.mInt));
    }
    break;
  default:
    break;
  }
  if (range > skEpsilon) {
    return 1.f - error / range;
  }
  return error < skEpsilon ? 1.f : 0.f;
}

float CPASAnimState::ComputeAngularPercentErrorWeight(const CPASParmInfo& info,
                                                      const CPASAnimParm& parm,
                                                      CPASAnimParm::UParmValue value) const {
  const CPASAnimParm::UParmValue& min = info.GetParameterMinValue();
  const CPASAnimParm::UParmValue& max = info.GetParameterMaxValue();
  float range = 0.f;
  float error = 0.f;
  switch (parm.GetParameterType()) {
  case CPASAnimParm::kPT_Int32:
    range = float(max.mInt - min.mInt);
    error = __builtin_fabsf(float(parm.GetInt32Value() - value.mInt));
    break;
  case CPASAnimParm::kPT_UInt32: {
    range = float(max.mUint - min.mUint);
    const uint parmValue = parm.GetUint32Value();
    error = float(parmValue > value.mUint ? parmValue - value.mUint : value.mUint - parmValue);
    break;
  }
  case CPASAnimParm::kPT_Float:
    range = max.mFloat - min.mFloat;
    error = __builtin_fabsf(parm.GetReal32Value() - value.mFloat);
    break;
  case CPASAnimParm::kPT_Bool:
    error = parm.GetBoolValue() == value.mBool ? 0.f : 1.f;
    break;
  case CPASAnimParm::kPT_Enum:
    if (value.mInt != skAnyValue) {
      range = float(max.mInt - min.mInt + 1);
      error = __builtin_fabsf(float(parm.GetEnumValue() - value.mInt));
    }
    break;
  default:
    break;
  }
  if (range > skEpsilon) {
    const float half = range * 0.5f;
    const float weight = 1.f - (error > half ? range - error : error) / half;
    return __builtin_fminf(__builtin_fmaxf(weight, 0.f), 1.f);
  }
  return error < skEpsilon ? 1.f : 0.f;
}

CPASSearchResult CPASAnimState::FindBestAnimation(const Parms& parms, CRandom16& random,
                                                  int ignore) const {
  mSelectionCache.clear();
  float bestWeight = -1.f;
  float bestExactWeight = -1.f;
  for (int index = 0; index < mAnims.size(); ++index) {
    const CPASAnimInfo& anim = mAnims[index];
    if (anim.GetAnimId() == ignore) {
      continue;
    }

    // Between two that fit the same, the one that says so for more parameters wins.
    float animWeight = mParmInfos.size() > 0 ? 0.f : 100.f;
    float exactWeight = animWeight;
    uint unweightedCount = 0;
    for (uint i = 0; i < uint(mParmInfos.size()); ++i) {
      const CPASParmInfo& info = mParmInfos[i];
      if (info.GetWeightFunction() == CPASParmInfo::kWF_NoWeight) {
        ++unweightedCount;
        continue;
      }
      const CPASAnimParm::UParmValue& value = anim.GetAnimParmValue(i);
      const float parmWeight = info.GetParameterWeight();
      const float computedWeight = ComputeWeight(info, parms[i], value);
      const CPASAnimParm::EParmType type = parms[i].GetParameterType();
      if (type != CPASAnimParm::kPT_None) {
        const float weight = parmWeight * computedWeight;
        animWeight += weight;
        if (type != CPASAnimParm::kPT_Enum || value.mInt != skAnyValue) {
          exactWeight += weight;
        }
      }
    }
    if (unweightedCount == uint(mParmInfos.size())) {
      animWeight = 100.f;
      exactWeight = 100.f;
    }

    if (animWeight > bestWeight) {
      mSelectionCache.clear();
      mSelectionCache.push_back(CPASSearchResult(animWeight, anim.GetAnimId(), index));
      bestWeight = animWeight;
      bestExactWeight = exactWeight;
    } else if (animWeight == bestWeight) {
      if (exactWeight > bestExactWeight) {
        mSelectionCache.clear();
        mSelectionCache.push_back(CPASSearchResult(animWeight, anim.GetAnimId(), index));
        bestWeight = animWeight;
        bestExactWeight = exactWeight;
      } else if (exactWeight == bestExactWeight) {
        mSelectionCache.push_back(CPASSearchResult(animWeight, anim.GetAnimId(), index));
      }
    }
  }
  return PickRandomAnimation(random);
}

CPASSearchResult CPASAnimState::PickRandomAnimation(CRandom16& random) const {
  if (mSelectionCache.size() == 0) {
    return CPASSearchResult(0.f, -1, -1);
  }
  CPASSearchResult result = mSelectionCache[random.RangeI(0, mSelectionCache.size() - 1)];
  result.mOthers = mSelectionCache.size() - 1;
  return result;
}

void CPASAnimState::PutTo(NPASDatabase::EFileVersion version, COutputStream& out) const {
  out.WriteInt32(mStateId);
  out.WriteInt32(mParmInfos.size());
  out.WriteInt32(mAnims.size());
  for (uint i = 0; i < uint(mParmInfos.size()); ++i) {
    mParmInfos[i].PutTo(version, out);
  }
  for (const CPASAnimInfo& anim : mAnims) {
    out.WriteInt32(anim.GetAnimId());
    for (uint i = 0; i < uint(mParmInfos.size()); ++i) {
      const CPASAnimParm::UParmValue& value = anim.GetAnimParmValue(i);
      switch (mParmInfos[i].GetParameterType()) {
      case CPASAnimParm::kPT_Int32:
        out.WriteInt32(value.mInt);
        break;
      case CPASAnimParm::kPT_UInt32:
      case CPASAnimParm::kPT_Hash:
        out.WriteUint32(value.mUint);
        break;
      case CPASAnimParm::kPT_Float:
        out.WriteReal32(value.mFloat);
        break;
      case CPASAnimParm::kPT_Bool:
        out.WriteBool(value.mBool);
        break;
      case CPASAnimParm::kPT_Enum:
        out.WriteInt32(value.mInt);
        break;
      default:
        break;
      }
    }
  }
}

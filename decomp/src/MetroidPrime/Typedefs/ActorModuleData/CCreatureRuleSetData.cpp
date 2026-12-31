#include "MetroidPrime/Typedefs/ActorModuleData/CCreatureRuleSetData.hpp"

#include "Kyoto/CCRC32.hpp"
#include "Kyoto/CFourCC.hpp"

static const rstl::string sNoName = rstl::string_l("Unknown_attack_type");

// Its characters the other way around.
static inline uint ToCode(const rstl::string& text) { return __builtin_bswap32(CFourCC(text).GetValue()); }

static inline void AddAttackTypes(const TSLdrVector< SLdrAttackTypeTo4CC >& from,
                                  rstl::key_value_vector< CDataEnumValue, CCreatureRuleSetData::SAttackTypeData >& to) {
  to.reserve(from.size());
  for (const SLdrAttackTypeTo4CC& type : from) {
    if (!to.find_sorted(type.mAttackType)) {
      to.insert_sorted(CDataEnumValue(type.mAttackType),
                       CCreatureRuleSetData::SAttackTypeData{ToCode(type.mFourCC), type.mName});
    }
  }
}

CCreatureRuleSetData::CCreatureRuleSetData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IActorModuleData(properties) {
  mRuleConditions.reserve(GetData().mRuleConditions.size());
  for (int i = 0; i < GetData().mRuleConditions.size(); ++i) {
    const SLdrRuleConditionTo4CC& from = GetData().mRuleConditions[i];
    SRuleCondition condition = {CStringCRC32(0), ~0u, ~0u};
    condition.mName = CStringCRC32(CCRC32::CalculateOnString(from.mName.c_str(), ~0u));
    condition.mSelf4CC = ToCode(from.mSelf4CC);
    condition.mOther4CC = ToCode(from.mOther4CC);
    mRuleConditions.push_back(condition);
  }
  AddAttackTypes(GetData().mSelfAttackTypes, mSelfAttackTypes);
  AddAttackTypes(GetData().mOtherAttackTypes, mOtherAttackTypes);
}

CCreatureRuleSetData::~CCreatureRuleSetData() {}

TYPEDEF_CLASS_SOURCE(CreatureRuleSetData, 0xc1cb7111)
TYPEDEF_CLASS_BUILDS(CreatureRuleSetData, ActorModuleData)

uint CCreatureRuleSetData::GetSelfAttackType4CC(const CDataEnumValue& type) const {
  if (const SAttackTypeData* data = mSelfAttackTypes.find_sorted(type)) {
    return data->m4CC;
  }
  return ~0u;
}

const rstl::string& CCreatureRuleSetData::GetSelfAttackTypeName(const CDataEnumValue& type) const {
  if (const SAttackTypeData* data = mSelfAttackTypes.find_sorted(type)) {
    return data->mName;
  }
  return sNoName;
}

uint CCreatureRuleSetData::GetOtherAttackType4CC(const CDataEnumValue& type) const {
  if (const SAttackTypeData* data = mOtherAttackTypes.find_sorted(type)) {
    return data->m4CC;
  }
  return ~0u;
}

const rstl::string& CCreatureRuleSetData::GetOtherAttackTypeName(const CDataEnumValue& type) const {
  if (const SAttackTypeData* data = mOtherAttackTypes.find_sorted(type)) {
    return data->mName;
  }
  return sNoName;
}

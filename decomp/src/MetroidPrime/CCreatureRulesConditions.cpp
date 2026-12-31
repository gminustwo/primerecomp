#include "MetroidPrime/CCreatureRulesConditions.hpp"

#include "Kyoto/CFourCC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureRuleSetData.hpp"
#include "rstl/algorithm.hpp"

// What every rule set can ask for; a creature's rule set adds its own.
static const uint skConditions[] = {
    'CICO', 'CITO', 'CISC', 'CIED', 'CIWS', 'RSIK', 'RSKI', 'RSGP', 'IATK', 'IBMP', 'IBUR', 'IDIE',
    'IDOR', 'IFLY', 'IHBA', 'IHFR', 'IHLE', 'IHRT', 'IHTO', 'IHUN', 'IHBS', 'IHFS', 'IHRL', 'IIWV',
    'IKNB', 'ISPA', 'ITSP', 'ISWM', 'ISTN', 'IBPO', 'IHON', 'IHSL', 'IARM', 'IAOV', 'IAWC', 'IAUP',
    'SAKB', 'SKBL', 'SATI', 'SJUG', 'ODAI', 'ODMN', 'ODEL', 'ODPL', 'ODBD', 'ODEN', 'ODDF', 'ODSA',
    'ODPH', 'ODFI', 'ODIC', 'ODLI', 'ODLA', 'OAKB', 'OKBL', 'OATI', 'OJUG', 'OCBP', 'OCPC', 'OHON',
    'OHSL', 'OATK', 'OBMP', 'OBUR', 'OCRO', 'OHEL', 'OHBA', 'OHFR', 'OHLT', 'OHRT', 'OHTO', 'OHUN',
    'OHRL', 'ODIE', 'ODOR', 'OFLY', 'OINC', 'OINL', 'OIWV', 'OKNB', 'OIOG', 'OIGC', 'OPTR', 'OPLA',
    'OPRJ', 'OISV', 'OSPA', 'OTSP', 'OSWM', 'OSTN', 'OISW', 'OIRD', 'OTDM', 'OTDD', 'ODKI', 'ODIK',
    'ODIF', 'ODIR', 'OARM', 'OTDA', 'ODDA', 'OIOV', 'OMPH', 'OBST', 'OSPB', 'OPSY', 'OVIO', 'OTDL',
    'OGPL', 'OLCH', 'OIWC', 'OIUP', 'OIIG',
};

static inline uint NameOf(const rstl::string& text) { return __builtin_bswap32(CFourCC(text).GetValue()); }

CCreatureRulesConditions::CCreatureRulesConditions() {}

CCreatureRulesConditions::~CCreatureRulesConditions() {}

void CCreatureRulesConditions::Initialize(const SLdrCreatureRuleSetData* data) {
  if (data != nullptr) {
    InitializeConditionValueMap(*data);
  }
}

void CCreatureRulesConditions::InitializeConditionValueMap(const SLdrCreatureRuleSetData& data) {
  mConditions.reserve(ulong(data.mSelfAttackTypes.size() + data.mOtherAttackTypes.size() +
                            data.mRuleConditions.size() * 2 + int(sizeof(skConditions) / sizeof(skConditions[0]))));
  for (uint name : skConditions) {
    mConditions.push_back(CRuleSetEvaluator::SConditionValuePair(name));
  }
  for (const SLdrAttackTypeTo4CC& type : data.mSelfAttackTypes) {
    mConditions.push_back(CRuleSetEvaluator::SConditionValuePair(NameOf(type.mFourCC)));
  }
  for (const SLdrAttackTypeTo4CC& type : data.mOtherAttackTypes) {
    mConditions.push_back(CRuleSetEvaluator::SConditionValuePair(NameOf(type.mFourCC)));
  }
  for (const SLdrRuleConditionTo4CC& condition : data.mRuleConditions) {
    mConditions.push_back(CRuleSetEvaluator::SConditionValuePair(NameOf(condition.mSelf4CC)));
  }
  for (const SLdrRuleConditionTo4CC& condition : data.mRuleConditions) {
    mConditions.push_back(CRuleSetEvaluator::SConditionValuePair(NameOf(condition.mOther4CC)));
  }
  rstl::sort(mConditions.begin(), mConditions.end());
}

void CCreatureRulesConditions::Initialize(const SLdrCreatureRuleSetData& data) { InitializeConditionValueMap(data); }

void CCreatureRulesConditions::ClearConditions() {
  for (CRuleSetEvaluator::SConditionValuePair& condition : mConditions) {
    condition.mValue = CRuleValue();
  }
}

void CCreatureRulesConditions::SetCondition(uint name, const CRuleValue& value) {
  const auto it = rstl::binary_find(mConditions.begin(), mConditions.end(), name, CRuleSetEvaluator::SNameLess());
  if (it != mConditions.end()) {
    it->mValue = value;
  }
}

bool CCreatureRulesConditions::GetCondition(uint name, CRuleValue& out) const {
  const auto it = rstl::binary_find(mConditions.begin(), mConditions.end(), name, CRuleSetEvaluator::SNameLess());
  if (it != mConditions.end()) {
    out = it->mValue;
    return true;
  }
  return false;
}

int CCreatureRulesConditions::GetType() const { return 0; }

const rstl::vector< CRuleSetEvaluator::SConditionValuePair >& CCreatureRulesConditions::GetConditionValueMap() const {
  return mConditions;
}

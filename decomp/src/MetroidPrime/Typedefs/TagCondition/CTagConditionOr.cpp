#include "MetroidPrime/Typedefs/TagCondition/CTagConditionOr.hpp"

CTagConditionOr::CTagConditionOr(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITagCondition(properties) {
  BuildConditions();
}

CTagConditionOr::~CTagConditionOr() {}

TYPEDEF_CLASS_SOURCE(TagConditionOr, 0x5c9ebd48)
TYPEDEF_CLASS_BUILDS(TagConditionOr, TagCondition)

bool CTagConditionOr::Evaluate(const TTagVector& tags) const {
  for (const rstl::auto_ptr< ITagCondition >& condition : mConditions) {
    if (!condition->Evaluate(tags)) {
      return GetData().mInvert;
    }
  }
  return !GetData().mInvert;
}

void CTagConditionOr::BuildConditions() {
  mConditions.clear();
  mConditions.reserve(GetData().mConditions.size());
  for (const rstl::rc_ptr< SLdrITagCondition >& condition : GetData().mConditions) {
    mConditions.push_back(ITagCondition::BuildFromScriptData(condition));
  }
}

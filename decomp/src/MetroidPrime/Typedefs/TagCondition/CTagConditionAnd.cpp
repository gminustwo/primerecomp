#include "MetroidPrime/Typedefs/TagCondition/CTagConditionAnd.hpp"

CTagConditionAnd::CTagConditionAnd(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITagCondition(properties) {
  BuildConditions();
}

CTagConditionAnd::~CTagConditionAnd() {}

TYPEDEF_CLASS_SOURCE(TagConditionAnd, 0xcd12cb97)
TYPEDEF_CLASS_BUILDS(TagConditionAnd, TagCondition)

bool CTagConditionAnd::Evaluate(const TTagVector& tags) const {
  for (const rstl::auto_ptr< ITagCondition >& condition : mConditions) {
    if (!condition->Evaluate(tags)) {
      return GetData().mInvert;
    }
  }
  return !GetData().mInvert;
}

void CTagConditionAnd::BuildConditions() {
  mConditions.clear();
  mConditions.reserve(GetData().mConditions.size());
  for (const rstl::rc_ptr< SLdrITagCondition >& condition : GetData().mConditions) {
    mConditions.push_back(ITagCondition::BuildFromScriptData(condition));
  }
}

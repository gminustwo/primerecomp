#include "MetroidPrime/Typedefs/TagCondition/CTagConditionHasAll.hpp"

// Where a tag is, or the end.
static const CDataEnumValue* FindTag(const ITagCondition::TTagVector& tags, const CDataEnumValue& tag) {
  const CDataEnumValue* at = tags.data();
  const CDataEnumValue* const end = at + tags.size();
  while (at != end && !(*at == tag)) {
    ++at;
  }
  return at;
}

CTagConditionHasAll::CTagConditionHasAll(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITagCondition(properties) {}

CTagConditionHasAll::~CTagConditionHasAll() {}

TYPEDEF_CLASS_SOURCE(TagConditionHasAll, 0xf6924a2b)
TYPEDEF_CLASS_BUILDS(TagConditionHasAll, TagCondition)

bool CTagConditionHasAll::Evaluate(const TTagVector& tags) const {
  for (const CDataEnumValue& tag : GetData().mTags) {
    if (FindTag(tags, tag) == tags.data() + tags.size()) {
      return GetData().mInvert;
    }
  }
  return !GetData().mInvert;
}

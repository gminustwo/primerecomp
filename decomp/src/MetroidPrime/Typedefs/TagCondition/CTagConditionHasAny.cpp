#include "MetroidPrime/Typedefs/TagCondition/CTagConditionHasAny.hpp"

// Where a tag is, or the end.
static const CDataEnumValue* FindTag(const ITagCondition::TTagVector& tags, const CDataEnumValue& tag) {
  const CDataEnumValue* at = tags.data();
  const CDataEnumValue* const end = at + tags.size();
  while (at != end && !(*at == tag)) {
    ++at;
  }
  return at;
}

CTagConditionHasAny::CTagConditionHasAny(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITagCondition(properties) {}

CTagConditionHasAny::~CTagConditionHasAny() {}

TYPEDEF_CLASS_SOURCE(TagConditionHasAny, 0xd7a450aa)
TYPEDEF_CLASS_BUILDS(TagConditionHasAny, TagCondition)

bool CTagConditionHasAny::Evaluate(const TTagVector& tags) const {
  for (const CDataEnumValue& tag : GetData().mTags) {
    if (FindTag(tags, tag) != tags.data() + tags.size()) {
      return !GetData().mInvert;
    }
  }
  return GetData().mInvert;
}

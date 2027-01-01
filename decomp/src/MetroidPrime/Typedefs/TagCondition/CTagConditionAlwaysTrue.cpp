#include "MetroidPrime/Typedefs/TagCondition/CTagConditionAlwaysTrue.hpp"

CTagConditionAlwaysTrue::CTagConditionAlwaysTrue(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITagCondition(properties) {}

CTagConditionAlwaysTrue::~CTagConditionAlwaysTrue() {}

TYPEDEF_CLASS_SOURCE(TagConditionAlwaysTrue, 0xaf5b8805)
TYPEDEF_CLASS_BUILDS(TagConditionAlwaysTrue, TagCondition)

bool CTagConditionAlwaysTrue::Evaluate(const TTagVector& tags) const { return true; }

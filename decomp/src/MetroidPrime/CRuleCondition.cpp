#include "MetroidPrime/CRuleCondition.hpp"

#include "Kyoto/Streams/CInputStream.hpp"

CRuleCondition::CRuleCondition(CInputStream& in)
: mName(in.ReadUint32())
, mComparison(EComparison(static_cast< signed char >(in.ReadUint8())))
, mValue(CRuleValue::EType(static_cast< signed char >(in.ReadUint8())), in) {}

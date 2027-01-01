#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTagConditionAlwaysTrue.hpp"
#include "MetroidPrime/Typedefs/TagCondition/ITagCondition.hpp"

class CTagConditionAlwaysTrue : public ITagCondition {
public:
  CTagConditionAlwaysTrue(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTagConditionAlwaysTrue() override;

  TYPEDEF_CLASS(TagConditionAlwaysTrue);

  bool Evaluate(const TTagVector& tags) const override;
};
CHECK_SIZEOF(CTagConditionAlwaysTrue, 0x18);

#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTagConditionHasAny.hpp"
#include "MetroidPrime/Typedefs/TagCondition/ITagCondition.hpp"

class CTagConditionHasAny : public ITagCondition {
public:
  CTagConditionHasAny(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTagConditionHasAny() override;

  TYPEDEF_CLASS(TagConditionHasAny);

  bool Evaluate(const TTagVector& tags) const override;

private:
  const SLdrTagConditionHasAny& GetData() const { return static_cast< const SLdrTagConditionHasAny& >(*mProperties); }
};
CHECK_SIZEOF(CTagConditionHasAny, 0x18);

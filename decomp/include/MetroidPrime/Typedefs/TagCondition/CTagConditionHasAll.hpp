#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTagConditionHasAll.hpp"
#include "MetroidPrime/Typedefs/TagCondition/ITagCondition.hpp"

class CTagConditionHasAll : public ITagCondition {
public:
  CTagConditionHasAll(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTagConditionHasAll() override;

  TYPEDEF_CLASS(TagConditionHasAll);

  bool Evaluate(const TTagVector& tags) const override;

private:
  const SLdrTagConditionHasAll& GetData() const { return static_cast< const SLdrTagConditionHasAll& >(*mProperties); }
};
CHECK_SIZEOF(CTagConditionHasAll, 0x18);

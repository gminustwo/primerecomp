#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTagConditionAnd.hpp"
#include "MetroidPrime/Typedefs/TagCondition/ITagCondition.hpp"

class CTagConditionAnd : public ITagCondition {
public:
  CTagConditionAnd(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTagConditionAnd() override;

  TYPEDEF_CLASS(TagConditionAnd);

  bool Evaluate(const TTagVector& tags) const override;

private:
  const SLdrTagConditionAnd& GetData() const { return static_cast< const SLdrTagConditionAnd& >(*mProperties); }

  void BuildConditions();

  rstl::vector< rstl::auto_ptr< ITagCondition > > mConditions;
};
CHECK_SIZEOF(CTagConditionAnd, 0x28);

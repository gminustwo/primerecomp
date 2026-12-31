#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTagConditionOr.hpp"
#include "MetroidPrime/Typedefs/TagCondition/ITagCondition.hpp"

// Does the same as CTagConditionAnd: it wants all of them, not one.
class CTagConditionOr : public ITagCondition {
public:
  CTagConditionOr(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTagConditionOr() override;

  TYPEDEF_CLASS(TagConditionOr);

  bool Evaluate(const TTagVector& tags) const override;

private:
  const SLdrTagConditionOr& GetData() const { return static_cast< const SLdrTagConditionOr& >(*mProperties); }

  void BuildConditions();

  rstl::vector< rstl::auto_ptr< ITagCondition > > mConditions;
};
CHECK_SIZEOF(CTagConditionOr, 0x28);

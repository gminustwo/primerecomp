#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITagCondition.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/vector.hpp"

// Whether a list of tags is one that is wanted.
class ITagCondition : public ITypedefInterface {
public:
  ITagCondition(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ITagCondition() override;

  TYPEDEF_INTERFACE(TagCondition);

  typedef rstl::vector< CDataEnumValue, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > > TTagVector;

  virtual bool Evaluate(const TTagVector& tags) const = 0;
};
CHECK_SIZEOF(ITagCondition, 0x18);

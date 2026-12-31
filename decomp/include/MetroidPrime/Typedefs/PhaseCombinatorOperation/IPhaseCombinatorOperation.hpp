#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPhaseCombinatorOperation.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/vector.hpp"

namespace NPhaseCombinator {
struct SPhaseData {
  rstl::vector< CDataEnumValue, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > > mTags;
  float mPhase;
};
CHECK_SIZEOF(SPhaseData, 0x30);
} // namespace NPhaseCombinator

// Makes one phase of several, each of them with tags.
class IPhaseCombinatorOperation : public ITypedefInterface {
public:
  IPhaseCombinatorOperation(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IPhaseCombinatorOperation() override;

  TYPEDEF_INTERFACE(PhaseCombinatorOperation);

  virtual float CombinePhases(const rstl::vector< NPhaseCombinator::SPhaseData >& phases) const = 0;
};
CHECK_SIZEOF(IPhaseCombinatorOperation, 0x18);

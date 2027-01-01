#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICounterAdapterLogic.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CStateManager;

// Where a counter on the screen gets its numbers.
class ICounterAdapterLogic : public ITypedefInterface {
public:
  ICounterAdapterLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ICounterAdapterLogic() override;

  TYPEDEF_INTERFACE(CounterAdapterLogic);

  // Four numbers that change once the game runs. What they are is unknown, so the type is a guess.
  virtual const int* begin() const = 0;
  virtual const int* end() const = 0;
  virtual int GetMaximum(const CStateManager& mgr, const TUniqueId& id) const = 0;
  virtual int GetCurrent(const CStateManager& mgr, const TUniqueId& id) const = 0;
};
CHECK_SIZEOF(ICounterAdapterLogic, 0x18);

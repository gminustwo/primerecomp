#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCounterAdapterLogic_Health.hpp"
#include "MetroidPrime/Typedefs/CounterAdapterLogic/ICounterAdapterLogic.hpp"

class CCounterAdapterLogic_Health : public ICounterAdapterLogic {
public:
  CCounterAdapterLogic_Health(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCounterAdapterLogic_Health() override;

  TYPEDEF_CLASS(CounterAdapterLogic_Health);

  const int* begin() const override;
  const int* end() const override;
  int GetMaximum(const CStateManager& mgr, const TUniqueId& id) const override;
  int GetCurrent(const CStateManager& mgr, const TUniqueId& id) const override;

private:
  static const int skComponentTypes[4];
};
CHECK_SIZEOF(CCounterAdapterLogic_Health, 0x18);

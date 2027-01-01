#pragma once

#include "MetroidPrime/ScriptLoader/SLdrSequenceObjectSelectionMethod.hpp"
#include "MetroidPrime/Typedefs/ObjectSelectionMethod/IObjectSelectionMethod.hpp"

// One connected object after the other.
class CSequenceObjectSelectionMethod : public IObjectSelectionMethod {
public:
  CSequenceObjectSelectionMethod(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CSequenceObjectSelectionMethod() override;

  TYPEDEF_CLASS(SequenceObjectSelectionMethod);

  SSelectionResult SelectObject(const CStateManager& mgr, const CObjectSelectorGOC& selector) override;
  bool RebuildObjectListOnSelect() override;

private:
  const SLdrSequenceObjectSelectionMethod& GetData() const {
    return static_cast< const SLdrSequenceObjectSelectionMethod& >(*mProperties);
  }

  int mNext;
};
CHECK_SIZEOF(CSequenceObjectSelectionMethod, 0x20);

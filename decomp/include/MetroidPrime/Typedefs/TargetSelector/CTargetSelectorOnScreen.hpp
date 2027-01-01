#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorOnScreen.hpp"
#include "MetroidPrime/Typedefs/TargetSelector/ITargetSelector.hpp"

class CTargetSelectorOnScreen : public ITargetSelector {
public:
  CTargetSelectorOnScreen(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetSelectorOnScreen() override;

  TYPEDEF_CLASS(TargetSelectorOnScreen);

  void Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity) override;
  bool IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                    const CEntityGOC& target) const override;

private:
  const SLdrTargetSelectorOnScreen& GetData() const {
    return static_cast< const SLdrTargetSelectorOnScreen& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetSelectorOnScreen, 0x18);

#pragma once

#include "MetroidPrime/NCreature.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorActionListener.hpp"
#include "MetroidPrime/Typedefs/TargetSelector/ITargetSelector.hpp"

// The ones that tell others what they do, or what those are after.
class CTargetSelectorActionListener : public ITargetSelector {
public:
  CTargetSelectorActionListener(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetSelectorActionListener() override;

  TYPEDEF_CLASS(TargetSelectorActionListener);

  void Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity) override;
  bool IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                    const CEntityGOC& target) const override;

  const SLdrTargetSelectorActionListenerActionData* GetDataForAction(NCreature::EBroadcastAction action) const;

private:
  const SLdrTargetSelectorActionListener& GetData() const {
    return static_cast< const SLdrTargetSelectorActionListener& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetSelectorActionListener, 0x18);

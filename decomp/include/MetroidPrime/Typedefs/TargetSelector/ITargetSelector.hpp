#pragma once

#include "MetroidPrime/ScriptLoader/SLdrITargetSelector.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CCreatureTargetingGOC;
class CEntityGOC;
class CStateManager;

// Which of the things around a creature may be its target.
class ITargetSelector : public ITypedefInterface {
public:
  ITargetSelector(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ITargetSelector() override;

  TYPEDEF_INTERFACE(TargetSelector);

  virtual void Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                         const CEntityGOC& entity) = 0;
  virtual bool IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                            const CEntityGOC& target) const = 0;
};
CHECK_SIZEOF(ITargetSelector, 0x18);

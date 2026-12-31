#pragma once

#include "MetroidPrime/Components/CTouchableTriggerGOC.hpp"
#include "MetroidPrime/NTouchableTriggerUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameTriggerLogic.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"
#include "rstl/vector.hpp"

class CStateManager;
class ITouchableGOC;

// What a trigger reacts to.
class IGameTriggerLogic : public ITypedefInterface {
public:
  IGameTriggerLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IGameTriggerLogic() override;

  TYPEDEF_INTERFACE(GameTriggerLogic);

  virtual void Initialize(CStateManager& mgr, CTouchableTriggerGOC& trigger);
  virtual NTouchableTriggerUtils::EInhabitantType
  PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other,
                   NTouchableTriggerUtils::EInhabitantContext context) const = 0;
  virtual bool CheckSpecialInhabitants(const CStateManager& mgr,
                                       const rstl::vector< CTouchableTriggerGOC::SInhabitant >& inhabitants,
                                       uint& count, uint& total) const;
  virtual void UpdateOptimizations(CStateManager& mgr);
};
CHECK_SIZEOF(IGameTriggerLogic, 0x18);

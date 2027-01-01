#pragma once

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// A part of what a control does, which the editor links to others: it makes the DynamicControl that does it.
class IControlCommandMappingGOC : public CGameObjectComponent {
public:
  inline IControlCommandMappingGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IControlCommandMappingGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;
  virtual rstl::rc_ptr< IDynamicControl > ConstructDynamicControl(CStateManager& mgr) const = 0;

protected:
  // The part behind a link, or null. The name is a guess.
  inline const IControlCommandMappingGOC* GetLinkedMapping(CStateManager& mgr, NScriptMsg::EScriptLink link) const {
    const TUniqueId id = FindLinkedComponent_if(mgr.ObjectManager(), link, EComponentInterfaceType(0x9042a665),
                                                NGOCUtils::CIsActiveGOCPredicate());
    return static_cast< const IControlCommandMappingGOC* >(mgr.ObjectManager().ComponentById(id));
  }
};

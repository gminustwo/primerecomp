#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NChoreography.hpp"
#include "types.h"

// Changes with the colors of a choreography.
class IChoreographyResponderGOC : public CGameObjectComponent {
public:
  inline IChoreographyResponderGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IChoreographyResponderGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;

  virtual void Action(CStateManager& mgr, NChoreography::EColor color) = 0;
};

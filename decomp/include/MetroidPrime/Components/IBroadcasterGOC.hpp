// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class IBroadcasterGOC : public CGameObjectComponent {
public:
  inline IBroadcasterGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IBroadcasterGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;
};

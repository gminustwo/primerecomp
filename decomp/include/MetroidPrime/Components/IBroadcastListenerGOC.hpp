// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class IBroadcastListenerGOC : public CGameObjectComponent {
public:
  inline IBroadcastListenerGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IBroadcastListenerGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;
};

// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class ICreatureGOC : public CGameObjectComponent {
public:
  inline ICreatureGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~ICreatureGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;
};

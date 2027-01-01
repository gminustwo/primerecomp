// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class ICreatureComponentGOC : public CGameObjectComponent {
public:
  inline ICreatureComponentGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~ICreatureComponentGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;
};

// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class ITextPaneGOC : public CGameObjectComponent {
public:
  inline ITextPaneGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~ITextPaneGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;
};

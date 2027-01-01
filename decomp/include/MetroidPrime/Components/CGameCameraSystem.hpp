// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CGameCameraSystem : public CEntityGOC {
public:
  COMPONENT_CASTS(CGameCameraSystem);

  inline CGameCameraSystem(SGOComponentInfo& info) : CEntityGOC(info) {}
  ~CGameCameraSystem() override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
};

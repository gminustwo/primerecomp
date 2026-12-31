#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CGameState;

class ISaveSlot_GameTypeSpecificGOC : public CGameObjectComponent {
public:
  inline ISaveSlot_GameTypeSpecificGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~ISaveSlot_GameTypeSpecificGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;
  virtual void UpdateSaveInfo(CStateManager& mgr, const CGameState* gameState) = 0;
};

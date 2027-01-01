#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrInventoryInitializer.hpp"
#include "types.h"

// What the player starts the game with.
class CInventoryInitializerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CInventoryInitializerGOC);

  CInventoryInitializerGOC(SGOComponentInfo& info);
  ~CInventoryInitializerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines it; the name is a guess.
  inline const SLdrInventoryInitializer& GetSettings() const { return Properties< SLdrInventoryInitializer >(); }
};
CHECK_SIZEOF(CInventoryInitializerGOC, 0x40);

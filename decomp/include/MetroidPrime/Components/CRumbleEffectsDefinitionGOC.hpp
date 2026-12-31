#pragma once

#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CVibration;

// Gives the controllers of a level the rumble effects in its properties, by name.
class CRumbleEffectsDefinitionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRumbleEffectsDefinitionGOC);

  CRumbleEffectsDefinitionGOC(SGOComponentInfo& info);
  ~CRumbleEffectsDefinitionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void ConstructRumbleEffectsDefinition(CStateManager& mgr);
  void DestroyRumbleEffectsDefinition(CStateManager& mgr);

private:
  rstl::rc_ptr< CRumbleManager::SRumbleEffectsDefinition > mDefinition;
  rstl::vector< rstl::single_ptr< CVibration > > mVibrations; // so that they are loaded; the names are guesses
};
CHECK_SIZEOF(CRumbleEffectsDefinitionGOC, 0x80);

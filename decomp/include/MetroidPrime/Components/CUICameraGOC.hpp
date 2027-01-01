#pragma once

#include "Kyoto/Graphics/SProjectionState.hpp"
#include "rstl/TSignal.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGameInstanceState;

// The camera of a flat user interface. Only the first one counts.
class CUICameraGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CUICameraGOC);

  CUICameraGOC(SGOComponentInfo& info);
  ~CUICameraGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  inline const SProjectionState& GetProjectionState() const { return mProjectionState; } // the name is a guess

private:
  void UpdateGameInstanceState(CStateManager& mgr, CGameInstanceState& state);

  // The name is a guess.
  inline void ConnectInstanceState(CStateManager& mgr);

  rstl::single_ptr< ISlot > mInstanceStateSlot;
  SProjectionState mProjectionState;
};
CHECK_SIZEOF(CUICameraGOC, 0x80);

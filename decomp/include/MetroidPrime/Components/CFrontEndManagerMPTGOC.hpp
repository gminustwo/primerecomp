#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CFrontEndManagerGOC;

class CFrontEndManagerMPTGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CFrontEndManagerMPTGOC);

  CFrontEndManagerMPTGOC(SGOComponentInfo& info);
  ~CFrontEndManagerMPTGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_FixupGameOptions(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void BeginFrame(CStateManager& mgr, float dt);
  void FixupGameOptions(CStateManager& mgr);
  CFrontEndManagerGOC* FrontEndManagerBaseGame(CStateManager& mgr) const;

private:
  TFrameSignal::slot mBeginFrameSlot;
  TUniqueId mBaseGameId;
};
CHECK_SIZEOF(CFrontEndManagerMPTGOC, 0xc0);

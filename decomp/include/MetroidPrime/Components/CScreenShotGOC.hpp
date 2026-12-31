#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CRenderGOC;

class CScreenShotGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CScreenShotGOC);

  CScreenShotGOC(SGOComponentInfo& info);
  ~CScreenShotGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Release(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Capture(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  CRenderGOC* RenderGOC(CStateManager& mgr) const;

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mRenderId;
};
CHECK_SIZEOF(CScreenShotGOC, 0xc0);

#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CTimePlaybackManager.hpp"
#include "MetroidPrime/Components/CVolumetricFogRegionGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CVolumetricFogRegionTransitionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CVolumetricFogRegionTransitionGOC);

  CVolumetricFogRegionTransitionGOC(SGOComponentInfo& info);
  ~CVolumetricFogRegionTransitionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void CheckOnLoad(const CStateManager& mgr);
  void Reset();
  void Start(const CStateManager& mgr);
  const CVolumetricFogRegionGOC* GetTarget(const CStateManager& mgr) const;
  void UpdateThinkState();
  void Stop();
  CVolumetricFogRegionGOC* Target(CStateManager& mgr);

private:
  TFrameSignal::slot mThinkSlot;
  CTimePlaybackManager mTime;
  SVolumetricFogRegionTransitionState mFrom;
  SVolumetricFogRegionTransitionState mTo;
};
CHECK_SIZEOF(CVolumetricFogRegionTransitionGOC, 0x100);

#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CPhazonDriverMP1GOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPhazonDriverMP1GOC);

  CPhazonDriverMP1GOC(SGOComponentInfo& info);
  ~CPhazonDriverMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void RebuildPhaseUtil(CStateManager& mgr);

  void UpdateThinkHandle();

  void UpdatePhaseResponders(CStateManager& mgr, float phase);

  float GetPhazonLevel(CStateManager& mgr);

private:
  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< CPhaseDriverUtil > mPhaseUtil;
  float mPhazonLevel;
};
CHECK_SIZEOF(CPhazonDriverMP1GOC, 0xc0);

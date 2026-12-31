#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CColorSamplerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CColorSamplerGOC);

  CColorSamplerGOC(SGOComponentInfo& info);
  ~CColorSamplerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SampleColor(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DeactivateAutoColorSampling(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ActivateAutoColorSampling(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void UpdateModifyTargets(CStateManager& mgr);
  void UpdateTargetColors(CStateManager& mgr);

private:
  TFrameSignal::slot mThinkSlot;
  bool mAutoSampling;
  TUniqueId mSourceId;
};
CHECK_SIZEOF(CColorSamplerGOC, 0xc0);

#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CHeatDistortionHintManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CHeatDistortionHintGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CHeatDistortionHintGOC);

  CHeatDistortionHintGOC(SGOComponentInfo& info);
  ~CHeatDistortionHintGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OnRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OffRequest(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void AddToHintManager(CStateManager& mgr);

  void RemoveFromHintManager(CStateManager& mgr);

private:
  TFrameSignal::slot mThinkSlot;
  SHeatDistortionHint mHint;
  TUniqueId mShapeProvider;
};
CHECK_SIZEOF(CHeatDistortionHintGOC, 0xc0);

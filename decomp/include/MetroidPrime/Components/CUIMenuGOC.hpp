#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrBoolActionPayload;
class CSplineMotionGOC;
class CUIWidgetGOC;

class CUIMenuGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CUIMenuGOC);

  CUIMenuGOC(SGOComponentInfo& info);
  ~CUIMenuGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DetermineSelectedWidget(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_GiveFocus(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);
  void OnAction_ResetWidgetsToInitialState(CStateManager& mgr, const CScriptMsg& msg);

  void AfterThink(CStateManager& mgr, float dt);
  void BeforeThink(CStateManager& mgr, float dt);

  CSplineMotionGOC* SplineMotion(CStateManager& mgr) const;
  CUIWidgetGOC* UIWidget(CStateManager& mgr, TUniqueId id) const;
  void UpdateLeadIndex(CStateManager& mgr, int index, bool force);
  void UpdateScrollWindow(CStateManager& mgr, int index, int fromIndex);
  void UpdateFocus(CStateManager& mgr);
  TUniqueId FindSelectedWidget(CStateManager& mgr);

private:
  TFrameSignal::slot mBeforeThinkSlot;
  TFrameSignal::slot mAfterThinkSlot;
  rstl::vector< TUniqueId > mWidgets;
  TUniqueId mFirstWidgetId;
  bool mWantsFocus;
  bool mHasFocus;
  bool mScrolls; // there are more than fit
  rstl::vector< TUniqueId > mScrollWidgets; // in order, from the first
  TUniqueId mSplineMotionId;
  int mLeadIndex; // the first one in the window, or -1
  float mScrollSteps;
};
CHECK_SIZEOF(CUIMenuGOC, 0x100);

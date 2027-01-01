#pragma once

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTimeDilationData.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CTimeDilationGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CTimeDilationGOC);

  CTimeDilationGOC(SGOComponentInfo& info);
  ~CTimeDilationGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_BeginTimeScale(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CancelTimeScale(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EndTimeScale(CStateManager& mgr, const CScriptMsg& msg);

  void BeginTimeScale(CStateManager& mgr);
  void EndTimeScale(CStateManager& mgr);
  void SetTimeDilationData(const SLdrTimeDilationData& data);
  void StopTimeScale(CStateManager& mgr);
  void OnRequestComplete(CStateManager& mgr, CTimeScaleRequest::ERequestCompletionReason reason);

private:
  SLdrTimeDilationData mData;
  uint mRequestId; // 0: none
  bool mDataSet;   // guess: not from the room's file
  rstl::single_ptr< ISlot > mOnRequestCompleteSlot;
};
CHECK_SIZEOF(CTimeDilationGOC, 0x80);

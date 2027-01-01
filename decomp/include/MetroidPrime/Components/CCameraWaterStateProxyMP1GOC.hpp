#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/ScriptObjects/CScriptCameraWaterStateProxyMP1.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CCameraWaterStateProxyMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CCameraWaterStateProxyMP1GOC);

  CCameraWaterStateProxyMP1GOC(SGOComponentInfo& info);
  ~CCameraWaterStateProxyMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

private:
  void InsideFluidStateChanged(CStateManager& mgr, bool inside);

  rstl::single_ptr< ISlot > mInsideFluidSlot;
  rstl::optional_object< CScriptCameraWaterStateProxyMP1 > mEntity;
};
CHECK_SIZEOF(CCameraWaterStateProxyMP1GOC, 0x140);

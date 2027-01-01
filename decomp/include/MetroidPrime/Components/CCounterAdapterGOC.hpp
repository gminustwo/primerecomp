#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/CounterAdapterLogic/ICounterAdapterLogic.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

class CCounterAdapterGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCounterAdapterGOC);

  CCounterAdapterGOC(SGOComponentInfo& info);
  ~CCounterAdapterGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void UpdateThink();
  void BuildLogic();
  void CacheTarget(CStateManager& mgr);

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mTargetId;
  rstl::auto_ptr< ICounterAdapterLogic > mLogic;
};
CHECK_SIZEOF(CCounterAdapterGOC, 0xc0);

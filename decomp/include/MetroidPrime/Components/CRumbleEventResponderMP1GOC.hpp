#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CDataEnumValue;

class CRumbleEventResponderMP1GOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRumbleEventResponderMP1GOC);

  CRumbleEventResponderMP1GOC(SGOComponentInfo& info);
  ~CRumbleEventResponderMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void OnRumbleEvent(CStateManager& mgr, const CRumbleManager::ERumbleEventType type, const CDataEnumValue& effect,
                     const float strength);

private:
  rstl::single_ptr< ISlot > mRumbleSlot;
  TFrameSignal::slot mThinkSlot;
  float mTimeToNextEvent; // guess
};
CHECK_SIZEOF(CRumbleEventResponderMP1GOC, 0x100);

#pragma once

#include "Kyoto/Audio/CRetronomeSignalData.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CRetronomeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRetronomeGOC);

  CRetronomeGOC(SGOComponentInfo& info);
  ~CRetronomeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SetupEventHandle(CStateManager& mgr);

  void RetronomeEventCallback(NAxal::EEventType type, uint marker, const NAxal::SRetronomeBeatSettings& settings);

private:
  rstl::single_ptr< ISlot > mEventSlot;
  CStateManager* mMgr; // set with the slot
};
CHECK_SIZEOF(CRetronomeGOC, 0x80);

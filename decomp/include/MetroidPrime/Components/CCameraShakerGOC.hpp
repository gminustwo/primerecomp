#pragma once

#include "MetroidPrime/Cameras/CCameraShakerData.hpp"
#include "MetroidPrime/Cameras/NCameraShakerUtils.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimUserNotify;

class CCameraShakerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCameraShakerGOC);

  CCameraShakerGOC(SGOComponentInfo& info);
  ~CCameraShakerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_On_13(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_00(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_08(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_17(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_04(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_16(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableCameraShakes(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_03(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_12(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_15(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_07(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableCameraShakes(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_11(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_19(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_06(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Off(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_10(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_18(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_02(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_05(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_14(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_01(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_On_09(CStateManager& mgr, const CScriptMsg& msg);

  void HandleActionOn(CStateManager& mgr, const CScriptMsg& msg, int index);
  void StartCameraShake(CStateManager& mgr, CCameraShakerData& data, const NScriptMsg::SOriginator& originator);
  void StopCameraShake(CStateManager& mgr);

  static NScriptMsg::EScriptAction GetOnAction();
  static void OnUserEvent(void* listener, const CAnimUserNotify& notify);

private:
  // What an animation's events come back with. The names are guesses.
  struct SListener {
    inline SListener(CCameraShakerGOC& shaker, TUniqueId characterId) : mShaker(&shaker), mCharacterId(characterId) {}

    CCameraShakerGOC* mShaker;
    TUniqueId mCharacterId;
  };

  void SetupShakerData(const CStateManager& mgr);

  rstl::vector< SListener > mListeners;
  rstl::vector< CCameraShakerData > mShakers;
  NCameraShakerUtils::CCameraShakerTracker mTracker;
};
CHECK_SIZEOF(CCameraShakerGOC, 0x80);

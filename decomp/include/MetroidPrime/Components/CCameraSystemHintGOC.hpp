#pragma once

#include "MetroidPrime/Cameras/CGameCameraSystem.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IGameHintGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraSystemHint.hpp"
#include "types.h"

// Says which camera system the game is to use while the hint holds, and makes that system.
class CCameraSystemHintGOC : public IGameHintGOC {
public:
  COMPONENT_CASTS(CCameraSystemHintGOC);

  CCameraSystemHintGOC(SGOComponentInfo& info);
  ~CCameraSystemHintGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  const SLdrGameHintData& GetHintData() const override;

  void OnAction_OnRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryCameraSystemState(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Remove(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetCamera(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PlayResetSound(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OffRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static NScriptMsg::EScriptAction GetOnRequestAction();
  static NScriptMsg::EScriptAction GetOffRequestAction();

  TUniqueId CreateCameraSystemFromHint(CStateManager& mgr);
  void CreateDefaultCameraSystem(CStateManager& mgr);
  void DeleteGameCameraSystem(CStateManager& mgr);
  void RemoveCameraSystemHint(CStateManager& mgr, TUniqueId originator);

  // The game inlines this; the name is a guess.
  inline const SLdrCameraSystemHint& GetData() const { return Properties< SLdrCameraSystemHint >(); }

private:
  CGameCameraSystem::THints mCameraHints; // linked to it
  TUniqueId mCameraSystemId;
};
CHECK_SIZEOF(CCameraSystemHintGOC, 0x80);

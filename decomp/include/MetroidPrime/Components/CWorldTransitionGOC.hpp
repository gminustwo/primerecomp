#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CWorldTransitionIOWin.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

struct SLdrBoolActionPayload;

class CDataEnumValue;

namespace NWorldTransitionIOWin {
struct STextTeleportData;
} // namespace NWorldTransitionIOWin

class CWorldTransitionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CWorldTransitionGOC);

  CWorldTransitionGOC(SGOComponentInfo& info);
  ~CWorldTransitionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TeleportTextStarted(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);
  void OnAction_TeleportTextFinished(CStateManager& mgr, const CScriptMsg& msg);

  void OnBeginTransitionUp(CStateManager& mgr);
  void OnBeginTransitionDown(CStateManager& mgr);
  void OnGameLoadComplete(CStateManager& mgr);
  void OnTransitionEnded(CStateManager& mgr);
  void OnPlayerWeaponChanged(CStateManager& mgr, const CDataEnumValue& beam);
  void OnPlayerSuitChanged(CStateManager& mgr, const CDataEnumValue& suit);
  void OnBeginPrimaryAnimation(CStateManager& mgr);
  void OnBeginSecondaryAnimation(CStateManager& mgr);
  void OnNotifyCrossFadeComplete(CStateManager& mgr);
  void OnBeginTextTeleport(CStateManager& mgr, const NWorldTransitionIOWin::STextTeleportData& data);
  void OnBecomeBackgroundScene(CStateManager& mgr);
  void OnBecomeForegroundScene(CStateManager& mgr);

private:
  TUniqueId mTextPaneId;
  rstl::optional_object< TLockedToken< CAudioSoundEffect > > mTextSound;
  CAudioHandle mTextSoundHandle;
};
CHECK_SIZEOF(CWorldTransitionGOC, 0x80);

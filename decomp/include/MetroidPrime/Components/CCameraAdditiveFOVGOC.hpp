#pragma once

#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraAdditiveFOV.hpp"
#include "types.h"

class CCameraAdditiveFOVGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCameraAdditiveFOVGOC);

  CCameraAdditiveFOVGOC(SGOComponentInfo& info);
  ~CCameraAdditiveFOVGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Disable(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Enable(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Remove(CStateManager& mgr, const CScriptMsg& msg);
  static NScriptMsg::EScriptAction GetEnableAction();

  bool IsDisabled() const;
  void Update(float dt);

  // The game inlines this; the name is a guess.
  inline const CRelAngle& GetFOV() const { return mFOV; }

private:
  enum EState { kS_Disabled, kS_BlendIn, kS_Hold, kS_BlendOut }; // names are guesses

  inline const SLdrCameraAdditiveFOV& GetData() const { return Properties< SLdrCameraAdditiveFOV >(); }

  CRelAngle mFOV;
  EState mState;
  float mHoldTime; // below 0 it holds until it is disabled
};
CHECK_SIZEOF(CCameraAdditiveFOVGOC, 0x80);

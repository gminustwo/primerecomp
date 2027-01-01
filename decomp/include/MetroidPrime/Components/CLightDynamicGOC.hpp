#pragma once

#include "Kyoto/Graphics/CLight.hpp"
#include "Kyoto/Graphics/CLightSceneNodeProxy.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CTimePlaybackManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CLight;
struct SLdrLightDynamic;

// A light whose intensity, colors and attenuation follow splines over the time, or that others drive.
class CLightDynamicGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CLightDynamicGOC);

  CLightDynamicGOC(SGOComponentInfo& info);
  ~CLightDynamicGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PlayBackward(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TogglePlaybackDirection(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PlayForward(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void UpdateRenderState(const CStateManager& mgr);
  const CLight* GetLight() const;
  static NScriptMsg::EScriptAction GetResetAction();
  void ResetTimeMgr(const SLdrLightDynamic& properties);
  void RebuildLightProxy(CStateManager& mgr, const SLdrLightDynamic& properties);
  void UpdateExclusiveActivation(CStateManager& mgr, bool active);
  void UpdateThinkStatus();
  void SetUseExternalTime(const CStateManager& mgr, bool use);
  void SetPhase(CStateManager& mgr, float phase);
  void SetExternalIntensity(float intensity);
  void SetShowLight(CStateManager& mgr, bool show);
  ELightType GetLightType() const;
  bool GetCastsShadows() const;
  bool GetLightProxyActive() const;
  const CColor4f& GetLightDiffuseColor() const;
  void GetLightDirectionAndDiffuseColor(CVector3f& direction, CColor4f& color) const;
  static void Interpolate(CLightDynamicGOC& result, const CLightDynamicGOC& from, const CLightDynamicGOC& to, float t);
  void UpdateLight(const CVector3f& scale, CLightSceneNodeProxy& light);
  void UpdateIntensity(CLightSceneNodeProxy& light);
  void UpdateColor(CLightSceneNodeProxy& light);
  void UpdateDistanceAttn(const CVector3f& scale, CLightSceneNodeProxy& light);
  void UpdateAngleAttn(CLightSceneNodeProxy& light);

private:
  inline bool ShouldThink() const;

  // The names of the fields are guesses.
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< CLightSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mLight;
  float mIntensity;
  float mExternalIntensity;
  CTimePlaybackManager mTime;
  bool mUseExternalTime;
  bool mChanged;
  bool mShowLight;
};
CHECK_SIZEOF(CLightDynamicGOC, 0x100);

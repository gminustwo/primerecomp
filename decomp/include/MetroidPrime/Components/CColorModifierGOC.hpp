#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CTimePlaybackManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NColorModifierUtils.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "types.h"

struct SLdrRealActionPayload;

struct SLdrColorModifier;

class CColorModifierGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CColorModifierGOC);

  CColorModifierGOC(SGOComponentInfo& info);
  ~CColorModifierGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void SetNewTimeAndColor(CStateManager& mgr, float time);

  void OnAction_SetToInitialColor(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetTimeAndUpdate(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetTimeAndStop(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_SetDirectionForwards(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetTimeAndStart(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToEndColor(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDirectionBackwards(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  static NScriptMsg::EScriptAction GetResetAction();
  void ResetTimeMgr(const SLdrColorModifier& properties);
  void UpdateThinkStatus();
  void Start();
  void Stop();
  void Reset(CStateManager& mgr);
  void SetPhase(CStateManager& mgr, float phase);
  void SetUseExternalTime(bool use);
  void HandleNewColor(CStateManager& mgr, const CColor4f& color);
  void HandleNewColorForTime(CStateManager& mgr, float time);
  void HandleColorEffect(CStateManager& mgr, IRenderMethod::EColorEffect effect, const CColor4f& color);
  void CheckToSendEvents(CStateManager& mgr, CTimePlaybackManager::EResult result);
  CColor4f GetColorForTime(float time) const;
  CColor4f GetColorAtCurrentTime() const;
  float GetSplineValueAtCurrentTime() const;
  NColorModifierUtils::EMode GetColorModifierMode() const;
  // The game inlines these; the names are guesses.
  inline void SetPlaybackRate(float rate) {
    if (!mUseExternalTime) {
      mPlaybackRate = rate;
    }
  }

private:
  TFrameSignal::slot mThinkSlot;
  CColor4f mStartColor;
  CColor4f mEndColor;
  CTimePlaybackManager mTime;
  float mPlaybackRate;
  bool mUseExternalTime;
};
CHECK_SIZEOF(CColorModifierGOC, 0xc0);

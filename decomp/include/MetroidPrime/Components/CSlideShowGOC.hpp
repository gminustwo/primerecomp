#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CObjectId;

class CSlideShowGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CSlideShowGOC);

  CSlideShowGOC(SGOComponentInfo& info);
  ~CSlideShowGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SkipFrame(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SkipAll(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void StopPlaying(CStateManager& mgr);
  void SetToFrame(CStateManager& mgr, int frame);
  void NextFrame(CStateManager& mgr);
  void SetImage(CStateManager& mgr, CObjectId texture);
  void SetSubtitle(CStateManager& mgr, rstl::string text);
  void SetSound(CObjectId sound);
  void StopSound();

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mRenderId;
  TUniqueId mSubtitleId;
  rstl::optional_object< TLockedToken< CAudioSoundEffect > > mSound;
  CAudioHandle mSoundHandle;
  bool mPlaying;
  bool mFinished; // it stays at the last picture
  int mFrame;
  float mTime;
};
CHECK_SIZEOF(CSlideShowGOC, 0xc0);

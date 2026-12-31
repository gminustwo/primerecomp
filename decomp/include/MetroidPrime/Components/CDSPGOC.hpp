#pragma once

#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CDSPGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CDSPGOC);

  CDSPGOC(SGOComponentInfo& info);
  ~CDSPGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartEffect(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopEffect(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void StartEffect(CStateManager& mgr);
  void StopEffect(CStateManager& mgr);
  float GetSoundLevel() const;

private:
  TFrameSignal::slot mThinkSlot;
  rstl::optional_object< NAxal::SAcousticBounds > mBounds;
  NAxal::SAcousticEffectsProperties mProperties;
  NAxal::SChannelContribution mContribution;
  bool mStarted;
};
CHECK_SIZEOF(CDSPGOC, 0x7c0);

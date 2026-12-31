#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

// Tells a health bar how much health an object has left.
class CHealthDisplaySourceGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CHealthDisplaySourceGOC);

  CHealthDisplaySourceGOC(SGOComponentInfo& info);
  ~CHealthDisplaySourceGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void AreaLoadedCallback(CStateManager& mgr) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void UpdateHealthState(const CStateManager& mgr);
  void InitializeHealthSource(CStateManager& mgr);
  float GetHealthPercentage() const;
  inline int GetHealth() const { return mHealth; }
  inline int GetMaxHealth() const { return mMaxHealth; }

private:
  enum ESource { kS_None = -1, kS_Health, kS_Unknown1, kS_CreatureHealth }; // names are guesses

  TFrameSignal::slot mThinkSlot;
  int mMaxHealth;
  int mHealth;
  TUniqueId mHealthId;
  ESource mSource;
};
CHECK_SIZEOF(CHealthDisplaySourceGOC, 0xc0);

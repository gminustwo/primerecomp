#pragma once

#include "Kyoto/Audio/IAudioSamplerBank.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CAudioSampleBankGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAudioSampleBankGOC);

  CAudioSampleBankGOC(SGOComponentInfo& info);
  ~CAudioSampleBankGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void LoadResource();
  const IAudioSamplerBank* GetBankResource() const; // null while off
  bool HasPolyphonicBank() const;
  float GetVolumeAdjustment() const;

private:
  rstl::optional_object< TLockedToken< IAudioSamplerBank > > mBank;
};
CHECK_SIZEOF(CAudioSampleBankGOC, 0x80);

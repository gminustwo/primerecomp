#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CVector3f;

class CToneDataGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CToneDataGOC);

  CToneDataGOC(SGOComponentInfo& info);
  ~CToneDataGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  ulong GetToneCount() const;
  bool TryGetToneStoppedFadeOut(float& time) const;
  CAudioHandle PlayTapAtIndex(ulong index, const CVector3f& position);
  CAudioHandle PlayHoldAtIndex(ulong index, const CVector3f& position);

private:
  // One for each tone, or none.
  rstl::vector< rstl::optional_object< TLockedToken< CAudioSoundEffect > > > mTapSounds;
  rstl::vector< rstl::optional_object< TLockedToken< CAudioSoundEffect > > > mHoldSounds;
};
CHECK_SIZEOF(CToneDataGOC, 0x80);

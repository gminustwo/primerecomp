#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CVector3f;

class CSimpleSoundGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CSimpleSoundGOC);

  CSimpleSoundGOC(SGOComponentInfo& info);
  ~CSimpleSoundGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Stop();
  bool IsValid() const;
  bool IsAmbient() const;
  void Play(const CVector3f& position);
  void SetSplineTime(float time);
  void SetVolume(float volume);
  void SetPitchBend(float bend);
  void SetVoiceFilter(const NAxal::SFilterSettings& filter);
  void SetTranslationAndFrameDelta(const CVector3f& translation, const CVector3f& delta, float dt);

private:
  rstl::optional_object< TLockedToken< CAudioSoundEffect > > mSound;
  CAudioHandle mHandle;
};
CHECK_SIZEOF(CSimpleSoundGOC, 0x80);

#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// The GameCube game's sequenced music. Remastered streams all of its music: nothing is left of it but the times.
class CScriptMidiMP1 : public CEntityMP1 {
public:
  CScriptMidiMP1(const CEntityInfoMP1& info, CObjectId song, float fadeIn, float fadeOut, int volume);
  ~CScriptMidiMP1() override;

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  void Play(CStateManager& mgr, float fadeTime);
  void Stop(CStateManager& mgr, float fadeTime);
  void StopInternal(float fadeTime);

private:
  float mFadeInTime;
  float mFadeOutTime;
  ushort mVolume;
};
CHECK_SIZEOF(CScriptMidiMP1, 0x28);

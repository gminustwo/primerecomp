#pragma once

#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CAudioSoundEffect;

// Plays a piece of music, on a message or by itself after some time.
class CScriptStreamedMusicMP1 : public CEntityMP1 {
public:
  CScriptStreamedMusicMP1(const CEntityInfoMP1& info, const rstl::string& fileName, bool noStopOnDeactivate,
                          float fadeIn, float fadeOut, int volume, bool loop, bool music, bool preload);
  ~CScriptStreamedMusicMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  static bool IsAudioTrackNameSoftware(const rstl::string& fileName);
  void SetAutoPlayTimings(float start, float stop, CStateManagerGameLogicMP1::ECinematicTimerUpdate update);
  void Play(CStateManager& mgr);
  void Stop(CStateManager& mgr);

private:
  rstl::string mFileName;
  bool mNoStopOnDeactivate; // nobody asks
  bool mLoop;
  bool mMusic;
  float mFadeIn;
  float mFadeOut;
  int mVolume;
  float mTimeToStart;
  float mTimeToStop; // then it deletes itself
  bool mAutoPlay : 1;
  bool mRunsInCinematics : 1;
  rstl::optional_object< TToken< CAudioSoundEffect > > mSound; // only so that it is loaded

  friend struct SScriptStreamedMusicMP1Layout;
};
CHECK_SIZEOF(CScriptStreamedMusicMP1, 0x68);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptStreamedMusicMP1Layout {
  CHECK_OFFSETOF(CScriptStreamedMusicMP1, mFileName, 0x20);
  CHECK_OFFSETOF(CScriptStreamedMusicMP1, mTimeToStart, 0x48);
  CHECK_OFFSETOF(CScriptStreamedMusicMP1, mSound, 0x54);
};
#pragma clang diagnostic pop

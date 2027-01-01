#pragma once

#include "Kyoto/Audio/NAxal.hpp"
#include "rstl/bitset.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CAxalSystem;
class CGuid;
struct CAxalAcousticFade;

namespace NAxal {

typedef rstl::bitset< 255 > TAudioBusses; // the name is a guess

// Something done to audio busses for a while, for example by a script object.
struct SAudioBusCommand {
  // The sum of both is what a bus gets.
  inline bool IsNothing() const {
    return mVolume == 0.f && mFilter.mType == kFT_None && mSharedFilter.mType == kFT_None && mWet == -96.f &&
           mDry == 0.f && mPitch == 1.f && mAcousticEffect == uint(-1) && mVoiceEffect == uint(-1) && !mMute;
  }

  TAudioBusses mBusses;
  bool mWithBussesBelow : 1; // of those named; the name is a guess
  bool mAllOthers : 1;       // instead of those; the name is a guess
  bool mMute : 1;
  bool mSeparateVolume : 1; // a guess
  uint mPriority;
  float mFadeInTime;
  float mFadeOutTime;
  float mVolume; // in dB
  SFilterSettings mFilter;
  SFilterSettings mSharedFilter; // several of these work as one
  float mWet;                    // in dB
  float mDry;
  float mPitch;
  uint mAcousticEffect; // the ids, or -1
  uint mVoiceEffect;
};
CHECK_SIZEOF(SAudioBusCommand, 0x68);

} // namespace NAxal

// The commands that work on the busses, the most important first.
class CAxalAudioBusCommands {
public:
  // The names in here are guesses.
  struct SActiveCommand {
    inline SActiveCommand(const NAxal::SAudioBusCommand& command, const NAxal::TAudioBusses& busses, uint id)
    : mCommand(command), mBusses(busses), mId(id), mFade(0.f), mActive(true) {}

    NAxal::SAudioBusCommand mCommand;
    NAxal::TAudioBusses mBusses; // all that it reaches
    uint mId;
    float mFade;
    bool mActive; // fades in, or out before it goes
  };

  CAxalAudioBusCommands();
  ~CAxalAudioBusCommands();

  void RegisterHierarchyBits(const NAxal::TAudioBusses& busses);
  void UnregisterHierarchyBits();
  void Update(float dt, CAxalSystem& system);
  bool AddCommand(uint id, const NAxal::TAudioBusses& busses, const NAxal::SAudioBusCommand& command,
                  const CGuid& bus, const CGuid& owner);
  // Both false when there is none that it can be done with.
  bool RemoveCommand(uint id);
  bool SalvageCommand(uint id);
  const SActiveCommand* GetCommandForId(uint id) const;
  SActiveCommand* CommandForId(uint id);
  void GetAudioBusVolume(uchar bus, float& volume, float& separateVolume) const;
  bool GetAudioBusMute(uchar bus) const;
  float GetAudioBusPitchRatio(uchar bus) const;
  bool MergeAudioBusFilters(uchar bus, rstl::reserved_vector< NAxal::SFilterSettings, 4 >& bank) const;
  float GetVoiceEffectUsage(uint effect, uchar bus) const;
  rstl::optional_object< CAxalAcousticFade > GetAcousticEffectFade(uint effect, uchar bus) const;
  void ClearAllCommands();

  inline const NAxal::TAudioBusses& GetChangedBusses() const { return mChangedBusses; }
  inline void AddChangedBusses(const NAxal::TAudioBusses& busses) { mChangedBusses |= busses; }
  inline void ClearChangedBus(uchar bus) { mChangedBusses.reset(bus); }

private:
  typedef rstl::reserved_vector< rstl::optional_object< SActiveCommand >, 32 > TCommands;

  NAxal::TAudioBusses mBusses; // those that exist
  NAxal::TAudioBusses mChangedBusses;
  TCommands mCommands; // always full
};
CHECK_SIZEOF(CAxalAudioBusCommands, 0x1344);
CHECK_SIZEOF(CAxalAudioBusCommands::SActiveCommand, 0x94);

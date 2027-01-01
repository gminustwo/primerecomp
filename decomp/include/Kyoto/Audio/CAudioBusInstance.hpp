#pragma once

#include "Kyoto/Audio/CAudioBusData.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "rstl/bitset.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CAudioBus;
class CRandom16;

// A bus as it is played now: the commands, and other busses that play solo.
class CAudioBusInstance {
public:
  typedef rstl::reserved_vector< NAxal::SFilterSettings, 4 > TFilters; // the name is a guess

  // What was set, until ClearChanged. The names are guesses.
  enum EFlag {
    kF_Volume = 1 << 0,
    kF_Pitch = 1 << 1,
    kF_Filters = 1 << 2,
    kF_Muted = 1 << 4,
  };

  CAudioBusInstance(const CAudioBus& bus);

  float GetFinalVolume_Scale() const;
  float GetFinalSend_dB() const;
  void SetCommandedVolume(float volume, bool mute);
  void SetCommandedFilters(const TFilters& filters);
  void SetCommandedPitchRatio(float ratio);
  bool Update(float dt); // whether its volume changed
  // They take this many seconds to be heard.
  void IncrementSoloCount(float time);
  void DecrementSoloCount(float time);
  void IncrementMuteCountDueToOtherSoloedBuses(float time);
  void DecrementMuteCountDueToOtherSoloedBuses(float time);
  float GetFinalSourroundSend_Scale() const;
  bool MergeFinalFilters(TFilters& bank);
  int CalculateRandomPitch(CRandom16& random) const;

  // The names of these are guesses.
  inline uchar GetId() const { return mId; }
  inline bool HasFlag(EFlag flag) const { return (mFlags & flag) != 0; }
  inline bool HasChanged() const { return (mFlags & ~kF_Muted) != 0; }
  inline void ClearChanged() { mFlags &= kF_Muted; }
  inline const rstl::bitset< 255 >& GetBusses() const { return mBusses; }
  inline void AddBus(uchar id) { mBusses.set(id); }
  inline const CAudioBusData& GetData() const { return mData; }
  inline float GetCommandedPitchRatio() const { return mCommandedPitchRatio; }

private:
  inline void FadeTo(float volume, float time) {
    mSoloSpeed = 1.f / time;
    mSoloTarget = volume;
  }

  uchar mId;
  uchar mParentId;
  uchar mFlags;
  rstl::bitset< 255 > mBusses; // itself and all below it
  CAudioBusData mData;
  float mCommandedVolume; // in dB
  float mCommandedPitchRatio;
  TFilters mCommandedFilters;
  float mSoloSpeed; // per second
  float mSoloVolume;
  float mSoloTarget; // 0 or 1
  short mSoloCount;
  short mMuteCount;
};
CHECK_SIZEOF(CAudioBusInstance, 0xb0);

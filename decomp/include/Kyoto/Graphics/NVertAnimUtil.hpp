#pragma once

#include "rstl/circular_buffer.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// Models with an animation of their corners: one long recording, of which a clip is a part.
// The names of fields and enum values are guesses.
namespace NVertAnimUtil {
enum EPlayDirection { kPD_Forward, kPD_Backward };
enum EPlayWrapMode {
  kPWM_None = -1,
  kPWM_Clamp,
  kPWM_Loop,
  kPWM_PingPong,
  kPWM_PingPongOnce, // there and back
};
enum EPhaseUnits { kPU_Seconds, kPU_Phase };
enum ESimulateFlag { kSF_StopAtEnd, kSF_Last = 1 };
enum ESimulateResult { kSR_End, kSR_NextClip, kSR_Last = 2 };
typedef rstl::enum_bit_field< ESimulateFlag, uchar, kSF_Last > TSimulateFlags;
typedef rstl::enum_bit_field< ESimulateResult, uchar, kSR_Last > TSimulateResult;

class SClipRange {
public:
  SClipRange();
  SClipRange(const rstl::string& name, float start, float end, float rate);
  SClipRange(CInputStream& in);
  void PutTo(COutputStream& out) const;

  rstl::string mName;
  float mStart;
  float mEnd;
  float mRate; // how far it gets in a second
};
CHECK_SIZEOF(SClipRange, 0x28);

struct SPhaseValue {
  SPhaseValue();
  SPhaseValue(float value, EPhaseUnits units);

  float mValue;
  EPhaseUnits mUnits;
};
CHECK_SIZEOF(SPhaseValue, 0x8);

class CClipSimulation {
public:
  enum EPlayState { kPS_Stopped, kPS_StartForward, kPS_Forward, kPS_StartBackward, kPS_Backward };

  CClipSimulation();
  explicit CClipSimulation(float coord);
  CClipSimulation(SClipRange range, EPlayDirection direction, EPlayWrapMode wrap, float playRate,
                  const SPhaseValue& phase);

  static EPlayState BuildInitialPlayState(EPlayDirection direction);
  static float Wrap(EPlayWrapMode mode, float value, float min, float max);
  TSimulateResult Simulate(const TSimulateFlags& flags, float dt);
  float GetCoord() const;
  void Stop();
  bool IsStopped() const;

  inline void SetPlayRate(float rate) { mPlayRate = rate; }

private:
  float mStart;
  float mEnd;
  float mLength;
  float mRate;
  EPlayState mState;
  EPlayWrapMode mWrapMode;
  float mPlayRate;
  float mTime;
  float mCoord;
};
CHECK_SIZEOF(CClipSimulation, 0x24);

// Plays one clip after the other.
class CClipSimulationQueue {
public:
  struct SClipQueueItem {
    SClipQueueItem();
    SClipQueueItem(uint clip, uint playlistIndex, EPlayDirection direction, EPlayWrapMode wrap, float playRate,
                   const SPhaseValue& phase);

    uint mClip;
    uint mPlaylistIndex;
    EPlayDirection mDirection;
    EPlayWrapMode mWrapMode;
    float mPlayRate;
    SPhaseValue mPhase;
  };

  CClipSimulationQueue();
  CClipSimulationQueue(const rstl::memory_array< SClipRange >& clips);
  CClipSimulationQueue(CClipSimulationQueue&& other);
  CClipSimulationQueue(const CClipSimulationQueue& other);
  ~CClipSimulationQueue();
  CClipSimulationQueue& operator=(CClipSimulationQueue&& other);
  CClipSimulationQueue& operator=(const CClipSimulationQueue& other);

  TSimulateResult Simulate(float dt);
  void ActivateAnim(uint clip, uint playlistIndex, EPlayDirection direction, EPlayWrapMode wrap, float playRate,
                    const SPhaseValue& phase);
  float GetCoord() const;
  void Stop();
  bool IsStopped() const;
  uint GetActiveClipIndex() const;
  uint GetActivePlaylistIndex() const;
  void PlayAnim(uint clip, uint playlistIndex, EPlayDirection direction, EPlayWrapMode wrap, float playRate,
                const SPhaseValue& phase);
  void QueueAnim(uint clip, uint playlistIndex, EPlayDirection direction, EPlayWrapMode wrap, float playRate,
                 const SPhaseValue& phase);
  void SetPhase(uint clip, EPlayDirection direction, EPlayWrapMode wrap, const SPhaseValue& phase);
  void SetDynamicPlayRate(float rate);

private:
  rstl::memory_array< SClipRange > mClips;
  uint mActiveClip;
  uint mActivePlaylistIndex;
  CClipSimulation mSimulation;
  rstl::circular_buffer< SClipQueueItem > mQueue;
};
CHECK_SIZEOF(CClipSimulationQueue, 0x68);

enum EVertAnimUserNotifyType { kVUN_None = -1, kVUN_Stopped, kVUN_End, kVUN_NextClip };

class CVertAnimUserNotify {
public:
  CVertAnimUserNotify();
  CVertAnimUserNotify(const EVertAnimUserNotifyType& type, uint clip, uint playlistIndex);

  EVertAnimUserNotifyType GetNotifyType() const;
  uint GetClipIndex() const;
  uint GetPlaylistIndex() const;

private:
  EVertAnimUserNotifyType mType;
  uint mClip;
  uint mPlaylistIndex;
};
CHECK_SIZEOF(CVertAnimUserNotify, 0xc);
} // namespace NVertAnimUtil

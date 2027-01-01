#pragma once

#include "Kyoto/Audio/CRetronomeSignalData.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CAxalSystem;
class CAxalVoice;
class CTransform4f;

namespace NAxal {
class CInstanceLimit;
}

// One of the system's voices, as long as it plays. Afterwards nothing happens any more.
class CAxalHandle {
public:
  inline CAxalHandle() : mId(-1), mSystem(nullptr) {}
  CAxalHandle(int id, CAxalSystem* system);

  CAxalVoice* GetAxalVoice() const;
  CAxalVoice* AxalVoice() const;
  void SetTransform(const CTransform4f& xf);
  void SetPaused(bool paused);
  void SetInstanceLimit(const rstl::ncrc_ptr< NAxal::CInstanceLimit >& limit);
  uint GetDefaultFrequency() const;
  uint GetSampleCount() const;
  void Stop();
  bool IsHandlePlaying() const;
  bool IsVirtual() const;
  bool IsLooping() const;
  bool IsStreaming() const;
  float GetAudibility() const;
  void SetPriority(int priority); // from 0 to 255, the least important
  int GetPriority() const;        // from 0 to 100, the most important
  float GetDynamicPriority() const;
  void AllowAcoustics(bool allow);
  void SetPositionInSeconds(float time);
  void SetIsMusic(bool music);
  rstl::single_ptr< ISlot > ConnectToRetronome(FRetronomeCallback callback, float offset, ulong events);
  float GetCurrentPlaybackTime() const;
  float GetDuration() const;
  void MakeRetronomeMusicForChannel(int channel);

  inline int GetId() const { return mId; }
  inline CAxalSystem* GetSystem() const { return mSystem; }

private:
  int mId;
  CAxalSystem* mSystem;
};
CHECK_SIZEOF(CAxalHandle, 0x10);

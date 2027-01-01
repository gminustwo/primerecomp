#pragma once

#include "Kyoto/Animation/CAnim.hpp"
#include "types.h"

class CAnimStreamObj;
class CChar;

class CCoordsNoScale;

namespace NAnimComp {
struct SStreamInfo;
} // namespace NAnimComp

// An animation with the values of its nodes over time. Only what the characters use.
class CAnimStream : public CAnim {
public:
  inline CAnimStream(const CAnim::SBaseInfo& info, float rate, ushort streamCount, ushort frameCount)
  : CAnim(info), mRate(rate), mStreamCount(streamCount), mFrameCount(frameCount) {}
  float GetNativeDuration(const CChar& chr) const override;
  virtual CAnimStreamObj* NewObj(CChar& chr, bool transition) const = 0;

  // The game inlines these; the names are guesses.
  inline float GetRate() const { return mRate; }
  inline int GetFrameCount() const { return mFrameCount; }

protected:
  float mRate; // in frames for each native one
  ushort mStreamCount;
  ushort mFrameCount;
};

class CAnimCompStream : public CAnimStream {
public:
  // What it is made of. The names of the fields are guesses.
  struct SCompConstructInfo {
    inline int GetStreamsSize() const {
      return mStreamCount == 0 ? 0
                               : mStreamCount * int(sizeof(char*)) + int(reinterpret_cast< long >(mStreams[mStreamCount])) -
                                     int(reinterpret_cast< long >(mStreams[0])) + int(sizeof(ulong));
    }

    float mRate;
    ushort mStreamCount;
    ushort mFrameCount;
    uint mFrags;
    ushort mDataSize;
    const uchar* mBits;
    uint mBitsSize;
    uint mInfosOffset; // where what follows starts in them
    uint mInitOffset;
    uint mStateOffset;
    NAnimComp::SStreamInfo** mStreams; // one more than there are, for the end
  };

  CAnimCompStream(const SCompConstructInfo& construct, const CAnim::SBaseInfo& info);
  ~CAnimCompStream() override;
  static CAnimCompStream* New(const SCompConstructInfo& construct, const CAnim::SBaseInfo& info);
  static CAnimCompStream* Load(CDataStream& in, const CAnim::SBaseInfo& info);
  bool InitConstData(const CCharInfo& info);

  CGraphNode* Play(CChar& chr, const CAnimParms& parms) const override;
  CGraphNode* Transition(CChar& chr, const CAnimParms& parms) const override;
  float GetNativeDuration(const CChar& chr) const override;
  const CAnimTransTarget* GetTransition() const override;
  const CAnimTransFade* GetFade() const override;
  void SetTransition(const CAnimTransTarget* transition) override;
  void SetFade(const CAnimTransFade* fade) override;
  void SetEventStream(const CEventStream* events) override;
  const CEventStream* GetEventStream() const override;
  void GatherStateNodeIds(CChar& chr) const override;
  bool GatherActionIds(const CCharInfo& info, rstl::vector< int >& ids) const override;
  float GetAvgVelocityMag(const CChar& chr) const override;
  uchar GetAvgMovement(CCoordsNoScale* movement, const CChar& chr) const override;
  CAnimStreamObj* NewObj(CChar& chr, bool transition) const override;

  // The game inlines these; the names are guesses.
  inline int GetStreamCount() const { return mStreamCount; }
  inline const NAnimComp::SStreamInfo* GetStream(int idx) const { return mStreams[idx]; }
  inline uint GetFragBits() const { return mFrags; }
  inline int GetDataSize() const { return mDataSize; }
  inline const uchar* GetInitBits() const { return reinterpret_cast< const uchar* >(this) + mInitOffset; }

private:
  NAnimComp::SStreamInfo** mStreams;
  const CAnimTransTarget* mTransition;
  const CAnimTransFade* mFade;
  const CEventStream* mEvents;
  uint mFrags;       // bits: the fragments it has values for
  int mDataSize;     // of those
  uint mInitOffset;  // bits, how to start
  uint mStateOffset;
  uint mBitsOffset;
  uint mBitsSize;
};
CHECK_SIZEOF(CAnimCompStream, 0x60);

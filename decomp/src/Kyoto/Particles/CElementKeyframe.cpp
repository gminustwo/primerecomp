#include "Kyoto/Particles/CElementKeyframe.hpp"

#include "Kyoto/Streams/CInputStream.hpp"

SKeyframeDataHeader::SKeyframeDataHeader(CInputStream& in)
: mTimeType(NParticle::EKeyframeTimeType(in.ReadInt32()))
, x4_(in.ReadInt32())
, mLoop(in.ReadBool())
, x9_(in.ReadBool())
, mCount(in.ReadInt32())
, mLoopStart(in.ReadReal32())
, mStart(0.f)
, mRate(0.f) {
  if (mTimeType == NParticle::kKTT_Input) {
    mStart = in.ReadReal32();
    mRate = in.ReadReal32();
  }
}

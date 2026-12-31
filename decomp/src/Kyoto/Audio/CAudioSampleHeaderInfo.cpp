#include "Kyoto/Audio/CAudioSampleHeaderInfo.hpp"

#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"

CAudioSampleHeaderInfo::CAudioSampleHeaderInfo(const CAudioSampleHeaderInfo& other)
: mLabels(other.mLabels)
, mChannelInfo(other.mChannelInfo)
, mDataFormat(other.mDataFormat)
, mEnvelope(other.mEnvelope) {
  if (other.mPCMFormat.get() != nullptr) {
    mPCMFormat.reset(NEW NAxal::SPCMFormatInfo(*other.mPCMFormat));
  }
  if (other.mStream.get() != nullptr) {
    mStream.reset(NEW NAxal::SRASHeader3(*other.mStream));
  }
}

CAudioSampleHeaderInfo& CAudioSampleHeaderInfo::operator=(const CAudioSampleHeaderInfo& other) {
  mLabels = other.mLabels;
  mChannelInfo = other.mChannelInfo;
  mDataFormat = other.mDataFormat;
  mEnvelope = other.mEnvelope;
  mPCMFormat.reset();
  mStream.reset();
  if (other.mPCMFormat.get() != nullptr) {
    mPCMFormat.reset(NEW NAxal::SPCMFormatInfo(*other.mPCMFormat));
  }
  if (other.mStream.get() != nullptr) {
    mStream.reset(NEW NAxal::SRASHeader3(*other.mStream));
  }
  return *this;
}

CAudioSampleHeaderInfo::CAudioSampleHeaderInfo(CInputStream& in, const CObjectTag& tag) {
  for (;;) {
    const CChunkDescriptor chunk(in);
    const uint size = uint(chunk.GetSize());
    switch (__builtin_bswap32(chunk.GetType().GetValue())) {
    case 'FMTA':
      mDataFormat = NAxal::kDF_Adpcm;
      mChannelInfo.mCount = in.ReadUint8();
      mChannelInfo.mMask = in.ReadUint32();
      break;
    case 'FMT ':
      mDataFormat = NAxal::kDF_Pcm16;
      mChannelInfo.mCount = in.ReadUint8();
      mPCMFormat.reset(NEW NAxal::SPCMFormatInfo(in));
      mChannelInfo.mMask = in.ReadUint32();
      break;
    case 'RAS3':
      mStream.reset(NEW NAxal::SRASHeader3(in));
      break;
    case 'LOOP':
      mPCMFormat->ReadLoopData(in);
      break;
    case 'LABL': {
      const uint count = size / uint(sizeof(NAxal::SParsedLabelData));
      mLabels.reserve(count);
      for (uint i = 0; i < count; ++i) {
        mLabels.emplace_back(in);
      }
      break;
    }
    case 'CRMS':
      mEnvelope = NAxal::CSampleEnvelopeData(in);
      break;
    case 'DATA':
      return;
    default:
      in.SkipAhead(size);
      break;
    }
  }
}

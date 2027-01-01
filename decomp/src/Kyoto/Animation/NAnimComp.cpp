#include "Kyoto/Animation/NAnimComp.hpp"

#include "Kyoto/Animation/CAnimCompStream.hpp"
#include "Kyoto/Animation/CAnimCompStreamObj.hpp"
#include "Kyoto/Animation/NAnimOp.hpp"

namespace NAnimComp {

SInitDequantContext* init_stream_inst(SInitDequantContext* context) {
  context->mStream = context->mObj->Stream(uint(context->mBits->ReadBits(4)));
  return context;
}

SInitDequantContext* init_dequant_done(SInitDequantContext*) { return nullptr; }

// Which of x, y and z there are, two bits each.
static inline uint GetOrder(uint axes, uint& count) {
  uint order = 0;
  uint found = 0;
  for (uint i = 0; i < 3; ++i) {
    if ((axes >> i & 1) != 0) {
      order |= i << (found * 2);
      ++found;
    }
  }
  count = found;
  return order;
}

SInitDequantContext* init_dequant_rot(SInitDequantContext* context) {
  const uint idx = uint(context->mBits->ReadBits(4));
  const STrack& track = context->mStream->mInfo->GetTrack(idx);
  SRotationValue* value = context->mStream->Values< SRotationValue >(track);
  for (uint i = 0; i < track.mCount; ++i, ++value) {
    value->mBits = uint(context->mBits->ReadBits(5));
    value->mFraction = uint(context->mBits->ReadBits(5));
    const uint sign = uint(context->mBits->ReadBits(1));
    uint count;
    const uint order = GetOrder(uint(context->mBits->ReadBits(3)), count);
    value->mCount = count;
    value->mShift = 31 - value->mBits + sign;
    value->mOrder = order;
  }
  return context;
}

SInitDequantContext* init_dequant_vec3(SInitDequantContext* context) {
  const uint idx = uint(context->mBits->ReadBits(4));
  const STrack& track = context->mStream->mInfo->GetTrack(idx);
  SVectorValue* value = context->mStream->Values< SVectorValue >(track);
  for (uint i = 0; i < track.mCount; ++i, ++value) {
    value->mBits = uchar(context->mBits->ReadBits(5));
    value->mFraction = uchar(context->mBits->ReadBits(5));
    const uint sign = uint(context->mBits->ReadBits(1));
    uint count;
    const uint order = GetOrder(uint(context->mBits->ReadBits(3)), count);
    value->mCount = ushort(count);
    value->mShift = ushort(31 - value->mBits + sign);
    value->mOrder = ushort(order);
  }
  return context;
}

SInitDequantContext* init_dequant_real32(SInitDequantContext* context) {
  const uint idx = uint(context->mBits->ReadBits(4));
  const STrack& track = context->mStream->mInfo->GetTrack(idx);
  SNumberValue* value = context->mStream->Values< SNumberValue >(track);
  for (uint i = 0; i < track.mCount; ++i, ++value) {
    value->mBits = uchar(context->mBits->ReadBits(5));
    value->mFraction = uchar(context->mBits->ReadBits(5));
    value->mShift = uchar(31 - value->mBits + uint(context->mBits->ReadBits(1)));
  }
  return context;
}

SInitDequantContext* init_dequant_int32(SInitDequantContext* context) {
  const uint idx = uint(context->mBits->ReadBits(4));
  const STrack& track = context->mStream->mInfo->GetTrack(idx);
  SNumberValue* value = context->mStream->Values< SNumberValue >(track);
  for (uint i = 0; i < track.mCount; ++i, ++value) {
    value->mBits = uchar(context->mBits->ReadBits(5));
    value->mShift = uchar(31 - value->mBits + uint(context->mBits->ReadBits(1)));
  }
  return context;
}

SInitDequantContext* init_dequant_bool(SInitDequantContext* context) {
  const uint idx = uint(context->mBits->ReadBits(4));
  const STrack& track = context->mStream->mInfo->GetTrack(idx);
  SBoolValues& values = *context->mStream->Values< SBoolValues >(track);
  values.mWordCount = track.mWordCount;
  values.mPlacesOffset = ushort(track.mWordCount * 8 + sizeof(SBoolValues));
  for (uint i = 0; i < values.mWordCount; ++i) {
    values.GetValues()[i] = 0;
    values.GetMasks()[i] = 0;
  }
  const uint count = uint(context->mBits->ReadBits(12));
  int word = -1;
  int lastFrag = -1;
  uint lastPlace = 0;
  int changing = 0;
  for (uint i = 0; i < count; ++i) {
    const bool isConst = context->mBits->ReadBit();
    const uint node = uint(context->mBits->ReadBits(16));
    const int frag = int(node & 0x1f);
    const uint place = node >> 10 & 0x3f;
    if (lastFrag < frag || lastPlace < place) {
      ++word;
      lastPlace = place;
    }
    if (lastFrag < frag) {
      lastFrag = frag;
    }
    const uint bit = 1u << (node >> 5 & 0x1f);
    if (isConst) {
      values.GetValues()[word] |= bit;
    } else {
      values.GetPlaces()[changing++] = ushort(word | (node >> 5 & 0x7ff) << 10);
    }
    values.GetMasks()[word] |= bit;
  }
  return context;
}

SGatherDequantContext* gather_stream_info(SGatherDequantContext* context) {
  context->mStream = context->mAnim->GetStream(int(context->mBits->ReadBits(4)));
  return context;
}

SGatherDequantContext* gather_aid_dequant_rot(SGatherDequantContext* context) {
  const uint idx = uint(context->mBits->ReadBits(4));
  const STrack& track = context->mStream->GetTrack(idx);
  for (uint i = 0; i < track.mCount; ++i) {
    context->mBits->ReadBits(5);
    context->mBits->ReadBits(5);
    context->mBits->ReadBits(1);
    context->mBits->ReadBits(3);
  }
  return context;
}

SGatherDequantContext* gather_aid_dequant_vec3(SGatherDequantContext* context) {
  const uint idx = uint(context->mBits->ReadBits(4));
  const STrack& track = context->mStream->GetTrack(idx);
  for (uint i = 0; i < track.mCount; ++i) {
    context->mBits->ReadBits(5);
    context->mBits->ReadBits(5);
    context->mBits->ReadBits(1);
    context->mBits->ReadBits(3);
  }
  return context;
}

SGatherDequantContext* gather_aid_dequant_real32(SGatherDequantContext* context) {
  const uint idx = uint(context->mBits->ReadBits(4));
  const STrack& track = context->mStream->GetTrack(idx);
  for (uint i = 0; i < track.mCount; ++i) {
    context->mBits->ReadBits(5);
    context->mBits->ReadBits(5);
    context->mBits->ReadBits(1);
  }
  return context;
}

SGatherDequantContext* gather_aid_dequant_int32(SGatherDequantContext* context) {
  const uint idx = uint(context->mBits->ReadBits(4));
  const STrack& track = context->mStream->GetTrack(idx);
  for (uint i = 0; i < track.mCount; ++i) {
    context->mBits->ReadBits(5);
    context->mBits->ReadBits(1);
  }
  return context;
}

SGatherDequantContext* gather_aid_dequant_bool(SGatherDequantContext* context) {
  context->mBits->ReadBits(4);
  const uint count = uint(context->mBits->ReadBits(12));
  rstl::vector< ushort >* const states = context->mStates;
  if (states != nullptr) {
    states->reserve_back(count);
  }
  for (uint i = 0; i < count; ++i) {
    context->mBits->ReadBits(1);
    const ushort node = ushort(context->mBits->ReadBits(16));
    if (states != nullptr) {
      states->push_back(node);
    }
  }
  return context;
}

const FInitDequant sInitDequantFuncSet[7] = {init_stream_inst,    init_dequant_done, init_dequant_rot,  init_dequant_vec3,
                                             init_dequant_real32, init_dequant_bool, init_dequant_int32};
const FGatherDequant sGatherDequantFuncSet[7] = {
    gather_stream_info,        reinterpret_cast< FGatherDequant >(init_dequant_done),
    gather_aid_dequant_rot,    gather_aid_dequant_vec3,
    gather_aid_dequant_real32, gather_aid_dequant_bool,
    gather_aid_dequant_int32};

SStreamInst::SStreamInst(const SStreamInfo* info)
: mInfo(info)
, mFrame(0)
, mPoseOnly(false)
, mHasStates(info->mHasStates)
, mHasMove(info->mHasMoves)
, mMoveOffset(0)
, mBitPosition(0)
, mTime(-1.f)
, mLoops(0)
, mKeysOffset(0)
, mValuesOffset(0) {
  if (!info->mHasStates && !info->mHasMoves) {
    mPoseOnly = true;
  }
}

// The sets are lists: a track, how many of its values follow, and how far each one is from the one before.
void SStreamInst::SetupNextDataSet(CAnimDecompContext& context, ushort* sets, int count) {
  SKey* key = Keys();
  const int bits = int(context.Bits().ReadBits(4));
  const SStreamInfo* const info = mInfo;
  const uint trackCount = info->mTrackCount;
  for (uint i = 0; i < trackCount; ++i) {
    const uint valueCount = info->GetTrack(i).mCount;
    ushort* to = sets + 2;
    int found = 0;
    uint last = 0;
    for (uint value = 0; value < valueCount; ++value, ++key) {
      if (key->mTo == mFrame) {
        key->mFrom = key->mTo;
        const ushort frames = ushort(context.Bits().ReadBits(bits));
        key->mTo += frames;
        key->mRate = 1.f / static_cast< float >(frames);
        ++found;
        *to++ = ushort(value - last);
        last = value;
      }
    }
    if (found != 0) {
      sets[0] = ushort(i);
      sets[1] = ushort(found);
      sets += found + 2;
    }
  }
}

void SStreamInst::LoadNextData(CAnimDecompContext& context, const ushort* sets, int count) {
  const SStreamInfo* const info = mInfo;
  for (int loaded = 0; loaded != count;) {
    const STrack& track = info->GetTrack(sets[0]);
    const int found = sets[1];
    NAnimOp::sDequantOpSet[track.mKind](&context, Values< void >(track), sets + 1);
    sets += found + 2;
    loaded += found;
  }
}

int SStreamInst::SetupSteppedDataSet(ushort* sets, bool atEachLoop) {
  int total = 0;
  const SStreamInfo* const info = mInfo;
  const uint trackCount = info->mTrackCount;
  for (uint i = 0; i < trackCount; ++i) {
    const STrack& track = info->GetTrack(i);
    if (track.mAtEachLoop == uint(atEachLoop)) {
      const int count = track.mCount;
      if (count != 0) {
        sets[0] = ushort(i);
        sets[1] = ushort(count);
        int last = 0;
        for (int value = 0; value < count; ++value) {
          sets[value + 2] = ushort(value - last);
          last = value;
        }
        total += count;
        sets += count + 2;
      }
    }
  }
  return total;
}

void SStreamInst::InitFrames() {
  mBitPosition = 0;
  mFrame = 0;
  const uint trackCount = mInfo->mTrackCount;
  if (trackCount == 0) {
    return;
  }
  const int keyCount = mInfo->GetKeyCount();
  SKey* const keys = Keys();
  for (int i = 0; i < keyCount; ++i) {
    keys[i].mFrom = 0;
    keys[i].mTo = 0;
    keys[i].mRate = 0.f;
  }
  ushort* const sets = static_cast< ushort* >(__builtin_alloca((trackCount * 2 + uint(keyCount)) * sizeof(ushort)));
  CAnimDecompContext context(this);
  SetupNextDataSet(context, sets, keyCount);
  LoadNextData(context, sets, keyCount);
  LoadNextData(context, sets, SetupSteppedDataSet(sets, false));
  context.Finish();
}

void SStreamInst::DequantFrame() {
  ++mFrame;
  const uint trackCount = mInfo->mTrackCount;
  if (trackCount == 0) {
    return;
  }
  CAnimDecompContext context(this);
  const int count = int(context.Bits().ReadBits(mInfo->mCountBits));
  if (count != 0) {
    ushort* const sets = static_cast< ushort* >(__builtin_alloca((uint(count) + trackCount * 2) * sizeof(ushort)));
    if (mFrame == mInfo->mFrameCount) {
      SetupSteppedDataSet(sets, true);
    } else {
      SetupNextDataSet(context, sets, count);
    }
    LoadNextData(context, sets, count);
  }
  context.Finish();
}

} // namespace NAnimComp

namespace NAnimStreamInst {

void SMoveInstBase::Update(int loops, const CAnimFragData* const* data) {
  const CCoordsNoScale previous = mPrevious;
  SetFrom(data);
  if (loops != 0) {
    const CCoordsNoScale whole = mWhole;
    for (; loops > 1; --loops) {
      CCoordsNoScale::x_y(mWhole, whole);
    }
    CCoordsNoScale::x_y(whole, mPrevious); // The game doesn't use what these two return.
    mMovement = CCoordsNoScale::xinv_y_local(previous, whole);
  } else {
    mMovement = CCoordsNoScale::xinv_y_local(previous, mPrevious);
  }
  mMovement.Rotation() = mMovement.Rotation().BuildNormalized();
}

} // namespace NAnimStreamInst

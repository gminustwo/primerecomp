#pragma once

#include "Kyoto/Animation/CAnimBitStream.hpp"
#include "Kyoto/Animation/CAnimFragData.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimCompStreamObj;
class CAnimCompStream;
class CAnimDecompContext;
class CDataStream;
class COutputStream;

namespace NAnimStreamInst {

// How far an animation moved the character. The names of the fields are guesses.
struct SMoveInstBase {
  void Update(int loops, const CAnimFragData* const* data); // loops: how many times it started again

  inline void SetFrom(const CAnimFragData* const* data);
  inline uchar GetParts() const { return mParts; }
  inline const CCoordsNoScale& GetMovement() const { return mMovement; }

  short mMove;
  short mMoveCount;
  ushort mAnchor; // its node: the fragment in bits 0-4, where in it
  uchar mParts;   // CAnimFragMove::EParts
  CCoordsNoScale mPrevious;
  CCoordsNoScale mMovement;
  CCoordsNoScale mWhole; // from the start of the animation to its end
};
CHECK_SIZEOF(SMoveInstBase, 0x5c);

inline void SMoveInstBase::SetFrom(const CAnimFragData* const* data) {
  const CAnimFragData* const frag = data[mAnchor & 0x1f];
  const uint at = mAnchor >> 5;
  if (frag->GetKind() == 3) {
    const CCoords& coords =
        *reinterpret_cast< const CCoords* >(static_cast< const char* >(frag->GetData()) + at * sizeof(ulong));
    if ((mParts & 1) != 0) {
      mPrevious.Rotation() = coords.GetRotation();
    }
    if ((mParts & 4) != 0) {
      mPrevious.Translation() = coords.GetTranslation();
    }
  } else {
    const CCoordsNoScale& coords =
        *reinterpret_cast< const CCoordsNoScale* >(static_cast< const char* >(frag->GetData()) + at * sizeof(float));
    if ((mParts & 1) != 0) {
      mPrevious.Rotation() = coords.GetRotation();
    }
    if ((mParts & 4) != 0) {
      mPrevious.Translation() = coords.GetTranslation();
    }
  }
}

} // namespace NAnimStreamInst

namespace NAnimComp {

// Values that several streams share. The names of the fields are guesses.
struct SConstPool {
  inline SConstPool(ushort count, ushort id) : mCount(count), mId(id) {}
  static SConstPool* New(int id, const rstl::vector< uint >& data);
  static SConstPool* Load(CDataStream& in);
  void PutTo(COutputStream& out) const;

  short mCount;
  ushort mId;
  uint mData[1]; // as many as there are
};

// Where the character moves in a part of an animation, for one anchor.
struct SMove {
  ushort mAnchor;
  uchar mParts; // CAnimFragMove::EParts
  float mAvgVelocity;
  CCoordsNoScale mWhole;
};
CHECK_SIZEOF(SMove, 0x24);

enum ETrackKind {
  kTK_Rotation,
  kTK_Translation,
  kTK_Scale,
  kTK_Bool,
  kTK_Int32,
  kTK_Real32,
};

// Several values of one kind. The names of the fields are guesses.
struct STrack {
  inline int GetValuesSize() const;

  ushort mCount : 10;
  ushort mKind : 3;       // ETrackKind
  ushort mAtEachLoop : 1; // only from one pass to the next
  ushort mFirstKey : 10;
  ushort mWordCount : 6; // for kTK_Bool
  ushort mValuesOffset;
};
CHECK_SIZEOF(STrack, 0x6);

// How much memory the values of a kind need: something once, and something for each.
struct SKindInfo {
  uchar mKind;
  uchar mSize;
  uchar mValueSize;
};
static const SKindInfo skKindInfos[8] = {{kTK_Rotation, 0, 0x1c}, {kTK_Translation, 0, 0x1c}, {kTK_Scale, 0, 0x1c},
                                         {kTK_Bool, 4, 2},        {kTK_Int32, 0, 0xc},        {kTK_Real32, 0, 0xc}};

inline int STrack::GetValuesSize() const {
  int size = skKindInfos[mKind].mSize + skKindInfos[mKind].mValueSize * mCount;
  if (mKind == kTK_Bool) {
    size += mWordCount * 8;
  }
  return size;
}

// A part of an animation as it is in the file, then its tracks and moves. The names of the fields are guesses.
struct SStreamInfo {
  const SMove* GetActiveMove(ushort anchor) const;

  inline bool HasStates() const { return mHasStates; }
  inline bool HasMoves() const { return mHasMoves; }
  inline float GetRate() const { return static_cast< float >(mRate); }
  inline const uchar* GetOps() const { return reinterpret_cast< const uchar* >(this) + mOpsOffset; }
  inline const uchar* GetData() const { return reinterpret_cast< const uchar* >(this) + mDataOffset; }
  inline const SMove* GetMoves() const {
    return reinterpret_cast< const SMove* >(reinterpret_cast< const char* >(this) + mMovesOffset);
  }
  inline int GetMoveCount() const { return mMoveCount; }
  inline const SMove* FindMove(ushort anchor) const {
    if (mHasMoves) {
      for (uint i = 0; i < mMoveCount; ++i) {
        if (GetMoves()[i].mAnchor == anchor) {
          return &GetMoves()[i];
        }
      }
    }
    return nullptr;
  }
  inline uint GetTrackCount() const { return mTrackCount; }
  inline const STrack* GetTracks() const { return reinterpret_cast< const STrack* >(this + 1); }
  inline const STrack& GetTrack(uint idx) const { return GetTracks()[idx]; }
  inline int GetKeyCount() const {
    int count = 0;
    for (uint i = 0; i < mTrackCount; ++i) {
      count += GetTracks()[i].mCount;
    }
    return count;
  }
  // How much memory it needs while it plays.
  inline void GetSizes(int& keyCount, int& valuesSize) const {
    keyCount = 0;
    valuesSize = 0;
    for (uint i = 0; i < mTrackCount; ++i) {
      keyCount += GetTracks()[i].mCount;
      valuesSize += GetTracks()[i].GetValuesSize();
    }
  }

  uchar mTrackCount;
  uchar mHasStates : 1;
  uchar mHasMoves : 1; // it moves the character
  uchar mRate : 6;     // frames for each of the animation's
  ushort mFrameCount;
  ushort mMovesOffset;
  uchar mCountBits; // how many bits say how many values change in a frame
  uchar mConstPool : 4;
  uchar mMoveCount : 4;
  uint mDataOffset; // the bits
  uint mOpsOffset;  // a program for NAnimOp::sTweenFuncSet
  const uint* mConsts; // values that don't change
};
CHECK_SIZEOF(SStreamInfo, 0x18);

struct SMoveInst : NAnimStreamInst::SMoveInstBase {
  inline void Init(const SStreamInfo& info, const SMove& move) {
    mMove = &move - info.GetMoves();
    mMoveCount = info.GetMoveCount();
    mAnchor = move.mAnchor;
    mParts = move.mParts;
    mPrevious = CCoordsNoScale::sIdentity;
    mMovement = CCoordsNoScale::sIdentity;
    mWhole = move.mWhole;
  }
};
CHECK_SIZEOF(SMoveInst, 0x5c);

// The frames that a value is between.
struct SKey {
  ushort mFrom;
  ushort mTo;
  float mRate; // 1 / (to - from)
};
CHECK_SIZEOF(SKey, 0x8);

// A rotation's x, y and z before and after, as whole numbers. The names of the fields are guesses.
struct SRotationValue {
  uint mBits : 8;     // for each number in the file
  uint mFraction : 7; // of those bits
  uint mFar : 1;      // the two are far apart
  uint mCount : 3;    // how many of the numbers there are, and which ones, two bits each
  uint mShift : 5;    // 32 less the bits and the sign
  uint mOrder : 6;
  uint mFromNegative : 1; // w
  uint mToNegative : 1;
  int mFrom[3];
  int mTo[3];
};
CHECK_SIZEOF(SRotationValue, 0x1c);

// The same for a translation or a scale.
struct SVectorValue {
  uchar mBits;
  uchar mFraction;
  ushort mCount : 3;
  ushort mShift : 5;
  ushort mOrder : 6;
  int mFrom[3];
  int mTo[3];
};
CHECK_SIZEOF(SVectorValue, 0x1c);

struct SNumberValue {
  uchar mBits;
  uchar mShift;
  uchar mFraction; // only for kTK_Real32
  int mFrom;
  int mTo;
};
CHECK_SIZEOF(SNumberValue, 0xc);

// The words with states: their values, which of the bits there are, then a list where each of those that change is.
struct SBoolValues {
  inline uint* GetValues() { return reinterpret_cast< uint* >(this + 1); }
  inline const uint* GetValues() const { return reinterpret_cast< const uint* >(this + 1); }
  inline uint* GetMasks() { return GetValues() + mWordCount; }
  inline const uint* GetMasks() const { return GetValues() + mWordCount; }
  // The word in bits 0-9, the bit above.
  inline ushort* GetPlaces() { return reinterpret_cast< ushort* >(reinterpret_cast< char* >(this) + mPlacesOffset); }

  ushort mWordCount;
  ushort mPlacesOffset;
};
CHECK_SIZEOF(SBoolValues, 0x4);

// Where a step of a program gets its value: a track's, or one that doesn't change. The names of the fields are guesses.
union STweenAddr {
  struct {
    ushort mValue : 10;
    ushort mTrack : 4;
    ushort mUniform : 1; // a scale with one number for all three
    ushort mChanges : 1;
  };
  struct {
    ushort mConst : 14;
  };
  struct {
    ushort mTranslationConst : 15;
  };
};
CHECK_SIZEOF(STweenAddr, 0x2);

// A part of an animation that plays. The names of the fields are guesses.
struct SStreamInst {
  inline SStreamInst() {}
  SStreamInst(const SStreamInfo* info);
  void SetupNextDataSet(CAnimDecompContext& context, ushort* sets, int count);
  void LoadNextData(CAnimDecompContext& context, const ushort* sets, int count);
  int SetupSteppedDataSet(ushort* sets, bool atEachLoop);
  void InitFrames();
  void DequantFrame();

  inline SMoveInst* Move() { return reinterpret_cast< SMoveInst* >(reinterpret_cast< char* >(this) + mMoveOffset); }
  inline SMoveInst* MoveOrNull() { return mHasMove ? Move() : nullptr; }
  inline SKey* Keys() { return reinterpret_cast< SKey* >(reinterpret_cast< char* >(this) + mKeysOffset); }
  inline const SKey& GetKey(const STrack& track, uint value) const {
    return reinterpret_cast< const SKey* >(reinterpret_cast< const char* >(this) + mKeysOffset)[track.mFirstKey + value];
  }
  template < typename T >
  inline T* Values(const STrack& track) {
    return reinterpret_cast< T* >(reinterpret_cast< char* >(this) + track.mValuesOffset + mValuesOffset);
  }
  template < typename T >
  inline const T* GetValues(const STrack& track) const {
    return reinterpret_cast< const T* >(reinterpret_cast< const char* >(this) + track.mValuesOffset + mValuesOffset);
  }

  const SStreamInfo* mInfo;
  ushort mFrame;
  ushort mPoseOnly : 1; // neither states nor moves
  ushort mHasStates : 1;
  ushort mHasMove : 1;
  ushort mMoveOffset : 13;
  uint mBitPosition;
  float mTime; // -1 at first
  int mLoops;
  uint mKeysOffset;
  uint mValuesOffset;
};
CHECK_SIZEOF(SStreamInst, 0x20);

// What the steps of a program that works out values between two frames get. The names of the fields are guesses.
struct SSolveContext {
  CAnimCompStreamObj* mObj;
  CAnimFragData** mData;
  SStreamInst* mStream;
  float mTime;
  float mFrameTime; // in the stream's frames
  int mLoops;
  uchar mOnlyStart; // where the movement starts, not how far it went
};
CHECK_SIZEOF(SSolveContext, 0x28);

// What the steps of the program that sets the values up get.
struct SInitDequantContext {
  CAnimBitStream* mBits;
  CAnimCompStreamObj* mObj;
  SStreamInst* mStream;
};

// What the same steps get that only look for the states' numbers.
struct SGatherDequantContext {
  CAnimBitStream* mBits;
  const CAnimCompStream* mAnim;
  const SStreamInfo* mStream;
  rstl::vector< ushort >* mStates; // null: not wanted
};

typedef SInitDequantContext* (*FInitDequant)(SInitDequantContext*);
typedef SGatherDequantContext* (*FGatherDequant)(SGatherDequantContext*);

SInitDequantContext* init_stream_inst(SInitDequantContext* context);
SInitDequantContext* init_dequant_done(SInitDequantContext* context);
SInitDequantContext* init_dequant_rot(SInitDequantContext* context);
SInitDequantContext* init_dequant_vec3(SInitDequantContext* context);
SInitDequantContext* init_dequant_real32(SInitDequantContext* context);
SInitDequantContext* init_dequant_int32(SInitDequantContext* context);
SInitDequantContext* init_dequant_bool(SInitDequantContext* context);
SGatherDequantContext* gather_stream_info(SGatherDequantContext* context);
SGatherDequantContext* gather_aid_dequant_rot(SGatherDequantContext* context);
SGatherDequantContext* gather_aid_dequant_vec3(SGatherDequantContext* context);
SGatherDequantContext* gather_aid_dequant_real32(SGatherDequantContext* context);
SGatherDequantContext* gather_aid_dequant_int32(SGatherDequantContext* context);
SGatherDequantContext* gather_aid_dequant_bool(SGatherDequantContext* context);

extern const FInitDequant sInitDequantFuncSet[7];
extern const FGatherDequant sGatherDequantFuncSet[7];

} // namespace NAnimComp

// Reads the next values of a stream that plays. The names of the fields are guesses.
class CAnimDecompContext {
public:
  inline CAnimDecompContext(NAnimComp::SStreamInst* stream)
  : mStream(stream), mBits(stream->mInfo->GetData(), CAnimBitStream::kM_Read, ~0u, stream->mBitPosition) {}
  inline CAnimBitStream& Bits() { return mBits; }
  inline void Finish() { mStream->mBitPosition = mBits.GetBitPosition(); }

private:
  NAnimComp::SStreamInst* mStream;
  CAnimBitStream mBits;
};
CHECK_SIZEOF(CAnimDecompContext, 0x38);

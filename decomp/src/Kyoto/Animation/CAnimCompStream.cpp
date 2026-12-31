#include "Kyoto/Animation/CAnimCompStream.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CActionData.hpp"
#include "Kyoto/Animation/CAnimBitStream.hpp"
#include "Kyoto/Animation/CAnimCompStreamInst.hpp"
#include "Kyoto/Animation/CAnimCompStreamObj.hpp"
#include "Kyoto/Animation/CAnimTrans.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CEventStream.hpp"
#include "Kyoto/Animation/NAnimComp.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/new.hpp"

#include <stddef.h>

static inline void* Allocate(int size) {
  return CMemory::Alloc(size, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8");
}

CAnimCompStream::CAnimCompStream(const SCompConstructInfo& construct, const CAnim::SBaseInfo& info)
: CAnimStream(info, construct.mRate, construct.mStreamCount, construct.mFrameCount)
, mStreams(nullptr)
, mTransition(nullptr)
, mFade(nullptr)
, mEvents(nullptr)
, mFrags(construct.mFrags)
, mDataSize(construct.mDataSize)
, mInitOffset(0)
, mStateOffset(0)
, mBitsOffset(0)
, mBitsSize(construct.mBitsSize) {
  char* at = reinterpret_cast< char* >(this + 1);
  if (construct.mStreamCount != 0) {
    mStreams = reinterpret_cast< NAnimComp::SStreamInfo** >(at);
    at += construct.mStreamCount * sizeof(NAnimComp::SStreamInfo*);
    const char* const from = reinterpret_cast< const char* >(construct.mStreams[0]);
    CBasics::FastMemCopy(at, from, int(reinterpret_cast< const char* >(construct.mStreams[construct.mStreamCount]) - from));
    for (uint i = 0; i < construct.mStreamCount; ++i) {
      mStreams[i] = reinterpret_cast< NAnimComp::SStreamInfo* >(at);
      at += int(reinterpret_cast< long >(construct.mStreams[i + 1])) - int(reinterpret_cast< long >(construct.mStreams[i]));
    }
  }
  mBitsOffset = ((uint(reinterpret_cast< ulong >(at)) + 7) & ~7u) - uint(reinterpret_cast< ulong >(this));
  mInitOffset = construct.mInitOffset + mBitsOffset;
  mStateOffset = construct.mStateOffset + mBitsOffset;
  for (uint i = 0; i < mStreamCount; ++i) {
    NAnimComp::SStreamInfo* const stream = mStreams[i];
    const uint here = uint(reinterpret_cast< ulong >(stream)) - uint(reinterpret_cast< ulong >(this));
    stream->mDataOffset += mBitsOffset - here;
    stream->mOpsOffset += mBitsOffset - here;
  }
  CBasics::FastMemCopy(reinterpret_cast< char* >(this) + mBitsOffset, construct.mBits, construct.mBitsSize);
}

CAnimCompStream::~CAnimCompStream() {}

CAnimCompStream* CAnimCompStream::Load(CDataStream& in, const CAnim::SBaseInfo& info) {
  SCompConstructInfo construct;
  const long start = in.GetPosition();
  construct.mBits = in.GetData() + start;
  construct.mBitsSize = in.ReadUint32();
  construct.mInfosOffset = in.ReadUInt16();
  construct.mInitOffset = in.ReadUInt16();
  construct.mStateOffset = in.ReadUint32();
  construct.mRate = in.ReadReal32();
  construct.mFrameCount = in.ReadUInt16();
  construct.mFrags = in.ReadUint32();
  construct.mDataSize = in.ReadUInt16();
  in.SetPosition(start + construct.mBitsSize);

  CAnimBitStream bits(construct.mBits + construct.mInfosOffset, CAnimBitStream::kM_Read,
                      construct.mBitsSize - construct.mInfosOffset);
  const uint streamCount = uint(bits.ReadBits(4));
  construct.mStreamCount = ushort(streamCount);
  const uint trackCount = uint(bits.ReadBits(10));
  const uint moveCount = uint(bits.ReadBits(4));
  construct.mStreams = static_cast< NAnimComp::SStreamInfo** >(
      __builtin_alloca(streamCount * (sizeof(NAnimComp::SStreamInfo*) + sizeof(NAnimComp::SStreamInfo)) +
                       sizeof(NAnimComp::SStreamInfo*) + trackCount * sizeof(NAnimComp::STrack) +
                       moveCount * sizeof(NAnimComp::SMove)));
  char* at = reinterpret_cast< char* >(construct.mStreams + streamCount + 1);
  for (uint i = 0; i < streamCount; ++i) {
    NAnimComp::SStreamInfo* const stream = reinterpret_cast< NAnimComp::SStreamInfo* >(at);
    construct.mStreams[i] = stream;
    stream->mDataOffset = uint(bits.ReadBits(20));
    stream->mOpsOffset = uint(bits.ReadBits(20));
    stream->mTrackCount = uchar(bits.ReadBits(4));
    stream->mHasMoves = bits.ReadBit();
    stream->mHasStates = bits.ReadBit();
    const uint rate = uint(bits.ReadBits(4));
    stream->mRate = uchar(rate);
    stream->mFrameCount = ushort((construct.mFrameCount - 1) * rate);
    stream->mMovesOffset = 0;
    stream->mCountBits = uchar(bits.ReadBits(4));
    stream->mConstPool = uchar(bits.ReadBits(4));
    stream->mMoveCount = 0;
    if (const CDataStreamContext* const context = in.GetContextById(CDataStreamCharInfoContext::sDataContextId)) {
      const CCharInfo& chr = static_cast< const CDataStreamCharInfoContext* >(context)->GetInfo();
      if (const CCharInfo::SStreamConstData* const consts = chr.GetConstData()) {
        stream->mConsts = consts->mPools[stream->mConstPool]->mData;
      }
    }
    at += sizeof(NAnimComp::SStreamInfo);

    uint keyCount = 0;
    int valuesSize = 0;
    for (uint j = 0; j < stream->mTrackCount; ++j) {
      NAnimComp::STrack& track = *reinterpret_cast< NAnimComp::STrack* >(at);
      track.mCount = ushort(bits.ReadBits(10));
      track.mKind = ushort(bits.ReadBits(3));
      track.mAtEachLoop = bits.ReadBit();
      track.mFirstKey = ushort(keyCount);
      track.mWordCount = 0;
      track.mValuesOffset = ushort(valuesSize);
      if (track.mKind == NAnimComp::kTK_Bool) {
        track.mWordCount = ushort(bits.ReadBits(6));
      }
      keyCount += track.mCount;
      valuesSize += track.GetValuesSize();
      at += sizeof(NAnimComp::STrack);
    }
    if (stream->mHasMoves) {
      stream->mMoveCount = uchar(bits.ReadBits(4));
      stream->mMovesOffset = ushort(at - reinterpret_cast< char* >(stream));
      NAnimComp::SMove* const moves = reinterpret_cast< NAnimComp::SMove* >(at);
      at += stream->mMoveCount * sizeof(NAnimComp::SMove);
      for (uint j = 0; j < stream->mMoveCount; ++j) {
        NAnimComp::SMove& move = moves[j];
        move.mAnchor = ushort(bits.ReadBits(16));
        move.mParts = 0;
        move.mAvgVelocity = bits.ReadReal32();
        move.mWhole = CCoordsNoScale::sIdentity;
        if (bits.ReadBit()) {
          move.mParts |= 1;
          bits.ReadQuaternion(move.mWhole.Rotation());
        }
        if (bits.ReadBit()) {
          move.mParts |= 4;
          bits.ReadVector3f(move.mWhole.Translation());
        }
      }
    }
  }
  if (streamCount != 0) {
    construct.mStreams[streamCount] = reinterpret_cast< NAnimComp::SStreamInfo* >(at);
  }
  return New(construct, info);
}

CAnimCompStream* CAnimCompStream::New(const SCompConstructInfo& construct, const CAnim::SBaseInfo& info) {
  return ::new (Allocate(int(construct.mBitsSize) + int(sizeof(CAnimCompStream)) + construct.GetStreamsSize()))
      CAnimCompStream(construct, info);
}

bool CAnimCompStream::InitConstData(const CCharInfo& info) {
  const CCharInfo::SStreamConstData* const consts = info.GetConstData();
  if (consts == nullptr) {
    return false;
  }
  for (uint i = 0; i < mStreamCount; ++i) {
    const uint pool = mStreams[i]->mConstPool;
    if (pool >= consts->mCount) {
      return false;
    }
    mStreams[i]->mConsts = consts->mPools[pool]->mData;
  }
  return true;
}

CGraphNode* CAnimCompStream::Play(CChar& chr, const CAnimParms& parms) const {
  return CAnimCompStreamParms::CreateInstance(chr, parms, this);
}

CGraphNode* CAnimCompStream::Transition(CChar& chr, const CAnimParms& parms) const {
  return mTransition->Transition(chr, parms);
}

CAnimStreamObj* CAnimCompStream::NewObj(CChar& chr, bool transition) const {
  return CAnimCompStreamObj::New(chr, this, transition);
}

float CAnimCompStream::GetAvgVelocityMag(const CChar& chr) const {
  for (uint i = 0; i < mStreamCount; ++i) {
    if (const NAnimComp::SMove* const move = mStreams[i]->FindMove(chr.GetPose().GetX20())) {
      return move->mAvgVelocity;
    }
  }
  return 0.f;
}

const NAnimComp::SMove* NAnimComp::SStreamInfo::GetActiveMove(ushort anchor) const { return FindMove(anchor); }

uchar CAnimCompStream::GetAvgMovement(CCoordsNoScale* movement, const CChar& chr) const {
  for (uint i = 0; i < mStreamCount; ++i) {
    if (const NAnimComp::SMove* const move = mStreams[i]->FindMove(chr.GetPose().GetX20())) {
      if (movement != nullptr) {
        *movement = move->mWhole;
      }
      return move->mParts;
    }
  }
  return 0;
}

static inline void AddId(rstl::vector< int >& ids, int id) {
  ids.reserve_back(ulong(long(rstl::max_val(ids.size() >> 2, 4))));
  ids.push_back(id);
}

bool CAnimCompStream::GatherActionIds(const CCharInfo& info, rstl::vector< int >& ids) const {
  if (const CEventStream* events = GetEventStream()) {
    for (; events->GetCount() != 0; events = events->GetNext()) {
      for (uint i = 0; i < events->GetCount(); ++i) {
        AddId(ids, int(events->GetEvent(i).GetAction()));
      }
    }
  }
  CAnimBitStream bits(GetInitBits(), CAnimBitStream::kM_Read, ~0u);
  rstl::vector< ushort > states;
  NAnimComp::SGatherDequantContext context = {&bits, this, nullptr, &states};
  NAnimComp::SGatherDequantContext* next = &context;
  do {
    next = NAnimComp::sGatherDequantFuncSet[next->mBits->ReadBits(4)](next);
  } while (next != nullptr);

  const CActionData* const actions = info.GetEvents();
  const CCharInfo::SAnimContext& animContext = info.GetAnimContext();
  const CCharInfo::SAbsContext& absContext = info.GetAbsContext();
  for (rstl::vector< ushort >::const_iterator it = states.begin(); it != states.end(); ++it) {
    const int idx = animContext.mNodes->GetNodeIdxFromPartialId(*it);
    if (idx < 0 || (animContext.mNodes->mNodes[idx] >> 16 & 0x1f) != 5) {
      continue;
    }
    const uint node = absContext.mNodes->GetNodeIdByName(animContext.mNodes->GetNodeNameEntryByIdx(idx)->mName);
    if (node != ~0u) {
      const int state = absContext.GetStateIdxStartFromFragment(int(node & 0x1f)) + int(node >> 5 & 0x7ff);
      const CEventId& event = actions->GetStateEvent(state, 0);
      if (event.HasAction()) {
        AddId(ids, int(event.GetAction()));
      }
    }
  }
  return true;
}

void CAnimCompStream::GatherStateNodeIds(CChar& chr) const {}

namespace NAnimComp {

SConstPool* SConstPool::New(int id, const rstl::vector< uint >& data) {
  const int size = data.size() * int(sizeof(uint));
  SConstPool* const pool = new (Allocate(size + 4)) SConstPool(ushort(data.size()), ushort(id));
  CBasics::FastMemCopy(pool->mData, data.data(), size);
  return pool;
}

SConstPool* SConstPool::Load(CDataStream& in) {
  const ushort id = in.ReadUInt16();
  const ushort count = in.ReadUInt16();
  const uint size = count * uint(sizeof(uint));
  SConstPool* const pool = new (Allocate(int(size + 4))) SConstPool(count, id);
  in.Read(pool->mData, int(size));
  return pool;
}

void SConstPool::PutTo(COutputStream& out) const {
  const long size = mCount * long(sizeof(uint));
  out.WriteUint16(mId);
  out.WriteUint16(mCount);
  out.Put(mData, size);
}

} // namespace NAnimComp

float CAnimCompStream::GetNativeDuration(const CChar& chr) const { return CAnimStream::GetNativeDuration(chr); }

const CAnimTransTarget* CAnimCompStream::GetTransition() const { return mTransition; }

const CAnimTransFade* CAnimCompStream::GetFade() const { return mFade; }

void CAnimCompStream::SetTransition(const CAnimTransTarget* transition) { mTransition = transition; }

void CAnimCompStream::SetFade(const CAnimTransFade* fade) { mFade = fade; }

void CAnimCompStream::SetEventStream(const CEventStream* events) { mEvents = events; }

const CEventStream* CAnimCompStream::GetEventStream() const { return mEvents; }

float CAnimStream::GetNativeDuration(const CChar& chr) const { return static_cast< float >(mFrameCount - 1) / mRate; }

#include "Kyoto/Animation/CAnimCompStreamObj.hpp"

#include "Kyoto/Animation/CAnimCompStream.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimFragData.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "rstl/new.hpp"

CAnimCompStreamObj::CAnimCompStreamObj(CChar& chr, const CAnimCompStream* anim, int size)
: mAnim(anim), mStreamCount(anim->GetStreamCount()), mDataOffset(0), mPose(chr.Pose()) {
  char* move = reinterpret_cast< char* >(mStreams + anim->GetStreamCount());
  int movesSize = 0;
  for (int i = 0; i < anim->GetStreamCount(); ++i) {
    if (anim->GetStream(i)->HasMoves()) {
      movesSize += int(sizeof(NAnimComp::SMoveInst));
    }
  }
  char* const data = move + movesSize;
  mDataOffset = uint(data - reinterpret_cast< char* >(this));
  CBasics::FastZeroMemory(data, uint(anim->GetDataSize()));

  // The fragments it has values for.
  const CCharInfo::SAnimContext& context = chr.GetInfo()->GetAnimContext();
  CAnimFragData** const frags = reinterpret_cast< CAnimFragData** >(data);
  for (uint i = 0; i < context.mFragCount; ++i) {
    frags[i] = nullptr;
  }
  char* at = data + context.mFragCount * sizeof(CAnimFragData*);
  for (uint bits = anim->GetFragBits(); bits != 0;) {
    const uint frag = uint(31 - __builtin_clz(bits));
    CAnimFragData* const to = reinterpret_cast< CAnimFragData* >(at);
    to->Init(context.mFrags[frag]);
    at += context.mFrags[frag].mSize + sizeof(CAnimFragData);
    frags[frag] = to;
    bits &= ~(1u << frag);
  }

  char* values = data + uint(anim->GetDataSize());
  for (int i = 0; i < anim->GetStreamCount(); ++i) {
    const NAnimComp::SStreamInfo* const info = anim->GetStream(i);
    NAnimComp::SStreamInst* const stream = ::new (mStreams + i) NAnimComp::SStreamInst(info);
    char* const base = reinterpret_cast< char* >(stream);
    stream->mKeysOffset = uint(values - base);
    int keyCount;
    int valuesSize;
    info->GetSizes(keyCount, valuesSize);
    if (info->HasMoves()) {
      stream->mMoveOffset = ushort(move - base);
      NAnimComp::SMoveInst* const inst = stream->MoveOrNull();
      move += sizeof(NAnimComp::SMoveInst);
      if (const NAnimComp::SMove* const active = info->GetActiveMove(chr.Pose()->GetX20())) {
        inst->Init(*info, *active);
      } else {
        stream->mHasMove = false;
      }
    }
    values += keyCount * int(sizeof(NAnimComp::SKey));
    stream->mValuesOffset = uint(values - base);
    values += valuesSize;
  }
  InitDequant();
}

void CAnimCompStreamObj::InitDequant() {
  CAnimBitStream bits(mAnim->GetInitBits(), CAnimBitStream::kM_Read, ~0u);
  NAnimComp::SInitDequantContext context = {&bits, this, nullptr};
  NAnimComp::SInitDequantContext* next = &context;
  do {
    next = NAnimComp::sInitDequantFuncSet[next->mBits->ReadBits(4)](next);
  } while (next != nullptr);
  for (int i = 0; i < mStreamCount; ++i) {
    mStreams[i].InitFrames();
  }
}

CAnimCompStreamObj* CAnimCompStreamObj::New(CChar& chr, const CAnimCompStream* anim, bool transition) {
  int size = anim->GetDataSize() + anim->GetStreamCount() * int(sizeof(NAnimComp::SStreamInst)) + 0x20;
  for (int i = 0; i < anim->GetStreamCount(); ++i) {
    const NAnimComp::SStreamInfo* const info = anim->GetStream(i);
    int keyCount;
    int valuesSize;
    info->GetSizes(keyCount, valuesSize);
    if (info->HasMoves()) {
      size += int(sizeof(NAnimComp::SMoveInst));
    }
    size += valuesSize + keyCount * int(sizeof(NAnimComp::SKey));
  }
  return ::new (CMemory::Alloc(size, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8"))
      CAnimCompStreamObj(chr, anim, size);
}

void CAnimCompStreamObj::Advance(CChar& chr, float time, int loops) {
  NAnimComp::SSolveContext context = {this, Data(), nullptr, time, 0.f, loops, 0};
  for (int i = 0; i < mStreamCount; ++i) {
    NAnimComp::SStreamInst& stream = mStreams[i];
    if (!stream.mPoseOnly) {
      RunOps(context, stream);
    } else if (stream.mTime != time) {
      chr.Pose()->SetUpdateFlags(CCharPose::kUF_Apply);
    }
  }
}

void CAnimCompStreamObj::SolveInst(float time, int loops) { SolveAll(time, loops); }

void CAnimCompStreamObj::SolveMovement(float from, float to, int fromLoops, int toLoops) {
  NAnimComp::SSolveContext context = {this, Data(), nullptr, from, 0.f, fromLoops, 0};
  for (int i = 0; i < mStreamCount; ++i) {
    NAnimComp::SStreamInst& stream = mStreams[i];
    if (stream.mHasMove) {
      const float end = stream.mInfo->GetRate() * to;
      if (!(__builtin_fabsf(stream.mTime - end) < 1.f / 1024.f)) {
        context.mTime = to;
        context.mFrameTime = end;
        context.mLoops = toLoops;
        context.mOnlyStart = true;
        RunOps(context, stream);
        context.mFrameTime = stream.mInfo->GetRate() * from;
        context.mTime = from;
        context.mLoops = fromLoops;
        context.mOnlyStart = false;
      }
      RunOps(context, stream);
    }
  }
}

bool CAnimCompStreamObj::SkipMovement(float time, int loops) {
  NAnimComp::SSolveContext context = {this, Data(), nullptr, time, 0.f, loops, 1};
  for (int i = 0; i < mStreamCount; ++i) {
    if (mStreams[i].mHasMove) {
      RunOps(context, mStreams[i]);
    }
  }
  return true;
}

bool CAnimCompStreamObj::SolveState(float time, int loops) {
  NAnimComp::SSolveContext context = {this, Data(), nullptr, time, 0.f, loops, 0};
  for (int i = 0; i < mStreamCount; ++i) {
    if (mStreams[i].mHasStates) {
      RunOps(context, mStreams[i]);
    }
  }
  return true;
}

bool CAnimCompStreamObj::SetActiveAnchor(CChar& chr, uint anchor, float time, int loops) {
  const ushort wanted = chr.Pose()->GetX20();
  for (int i = 0; i < mStreamCount; ++i) {
    NAnimComp::SStreamInst& stream = mStreams[i];
    if (stream.mInfo->HasMoves()) {
      if (stream.mHasMove && stream.Move()->mAnchor == wanted) {
        return true;
      }
      if (const NAnimComp::SMove* const move = stream.mInfo->GetActiveMove(wanted)) {
        stream.mHasMove = true;
        stream.Move()->Init(*stream.mInfo, *move);
        NAnimComp::SSolveContext context = {this, Data(), nullptr, time, 0.f, loops, 1};
        RunOps(context, stream);
        break;
      }
    }
  }
  mPose->SetUpdateFlags(CCharPose::kUF_SetupMove);
  return true;
}

CAnimMovementInst* CAnimCompStreamObj::GetMovementInst() {
  for (int i = 0; i < mStreamCount; ++i) {
    if (mStreams[i].mHasMove) {
      return mStreams[i].Move();
    }
  }
  return nullptr;
}

void CAnimCompStreamObj::Solve(float time, int loops) { SolveAll(time, loops); }

uint CAnimCompStreamObj::GetFragBits() const { return mAnim->GetFragBits(); }

CAnimFragData** CAnimCompStreamObj::ResultData() const { return Data(); }

CAnimStreamObj::~CAnimStreamObj() {}

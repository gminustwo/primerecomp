#include "Kyoto/Animation/SNodeRef.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimGraph.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CFxManager.hpp"
#include "Kyoto/Animation/CTime32.hpp"
#include "Kyoto/Animation/NFxOp.hpp"
#include "rstl/new.hpp"

int SNodeRefTime::ConstructRef_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  SNodeRefTime* const ref = static_cast< SNodeRefTime* >(ctx->mInst->GetRef());
  const float duration = NFxOp::Read< float >(ops);
  ref->mDuration = duration;
  ref->mLeft = duration;
  return NFxOp::RunNext(ops + 4, ctx, data);
}

int SNodeRefTime::AddRef_Func(CFxInst* inst, int anim) {
  SNodeRefTime* const ref = static_cast< SNodeRefTime* >(inst->GetRef());
  ref->mLeft = ref->mDuration;
  return 1;
}

int SNodeRefTime::Update_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  CFxInst* const inst = static_cast< CFxInst* >(data);
  SNodeRefTime* const ref = static_cast< SNodeRefTime* >(inst->GetRef());
  ref->mLeft -= ctx->mDt->GetTime();
  inst->Advance(ctx->mDt->GetTime());
  if (ref->mLeft <= 0.f && NFxOp::sConstructFxSet[ops[0]](nullptr, ctx, inst) == 0) {
    return 0;
  }
  return NFxOp::RunNext(ops + 1, ctx, inst);
}

SNodeRefAnim::~SNodeRefAnim() {
  if (!IsInline()) {
    CMemory::Free(Fallback());
  }
}

int SNodeRefAnim::ConstructRef_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  ::new (ctx->mInst->GetRef()) SNodeRefAnim(ctx->mAnim);
  return NFxOp::RunNext(ops, ctx, data);
}

int SNodeRefAnim::Destruct_Func(CFxManager* manager, const uchar* ops, CFxInst* inst) {
  static_cast< SNodeRefAnim* >(inst->GetRef())->~SNodeRefAnim();
  return NFxOp::sDestructInstOpSet[*ops](manager, ops + 1, inst);
}

int SNodeRefAnim::AddRef_Func(CFxInst* inst, int anim) {
  SNodeRefAnim* const ref = static_cast< SNodeRefAnim* >(inst->GetRef());
  uchar* states = ref->mStates;
  uint max = kInline;
  if (!ref->IsInline()) {
    max = ref->Fallback()->mMax;
    states = ref->Fallback()->GetStates();
  }
  int* const anims = reinterpret_cast< int* >(states + max);
  const uint count = ref->mCount;
  for (uint i = 0; i < count; ++i) {
    if (anims[i] == anim) {
      return 1;
    }
    if (states[i] == 0) {
      anims[i] = anim;
      states[i] = 1;
      return 1;
    }
  }
  if (count < max) {
    states[count] = 1;
    anims[count] = anim;
    ++ref->mCount;
    return 1;
  }
  return ref->ReallocAdd(max, anim);
}

bool SNodeRefAnim::ReallocAdd(int max, int anim) {
  const int size = (max * 2 + 3) & ~3;
  if (size > 0x100) {
    return false;
  }
  const int room = size - 1;
  SFallback* const fallback = SFallback::New(room);
  SFallback* const old = max > kInline ? Fallback() : nullptr;
  const uchar* const from = old != nullptr ? old->GetStates() : mStates;
  uchar* const states = fallback->GetStates();
  CopyInto(states, mCount, from, room, max);
  const uint count = mCount;
  Fallback() = fallback;
  states[count] = 1;
  reinterpret_cast< int* >(states + room)[count] = anim;
  mCount = count + 1;
  if (old != nullptr) {
    CMemory::Free(old);
  }
  return true;
}

void SNodeRefAnim::CopyInto(uchar* to, int count, const uchar* from, int toAnims, int fromAnims) {
  int* const newAnims = reinterpret_cast< int* >(to + toAnims);
  const int* const anims = reinterpret_cast< const int* >(from + fromAnims);
  for (int i = 0; i < count; ++i) {
    to[i] = from[i];
    newAnims[i] = anims[i];
  }
}

int SNodeRefAnim::Update_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  CFxInst* const inst = static_cast< CFxInst* >(data);
  SNodeRefAnim* const ref = static_cast< SNodeRefAnim* >(inst->GetRef());
  inst->Advance(ctx->mDt->GetTime());
  uchar* states = ref->mStates;
  uint max = kInline;
  if (!ref->IsInline()) {
    max = ref->Fallback()->mMax;
    states = ref->Fallback()->GetStates();
  }
  const CChar& chr = *ctx->mChar;
  if (!chr.GetGraph()->UpdateAnimRefs(chr, ref->mCount, reinterpret_cast< const int* >(states + max), states) &&
      NFxOp::sConstructFxSet[ops[0]](nullptr, ctx, inst) == 0) {
    return 0;
  }
  return NFxOp::RunNext(ops + 1, ctx, inst);
}

SNodeRefAnim::SFallback* SNodeRefAnim::SFallback::New(int count) {
  SFallback* const fallback = static_cast< SFallback* >(CMemory::Alloc(
      count * int(sizeof(uchar) + sizeof(int)) + int(sizeof(SFallback)), IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8"));
  fallback->mMax = count;
  return fallback;
}

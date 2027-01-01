#include "Kyoto/Animation/CFxManager.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CEffectSet.hpp"
#include "Kyoto/Animation/CParamSet32.hpp"
#include "Kyoto/Animation/NFxOp.hpp"
#include "Kyoto/CToken.hpp"

static int sNodeId;

int CFxManager::GetResourceStd_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  CFxManager* const manager = static_cast< CFxManager* >(data);
  ctx->mEffectIdx = NFxOp::Read< short >(ops);
  ctx->mEffect = manager->mEffects->GetEffectByIdx(NFxOp::Read< short >(ops));
  if (ctx->mEffect == nullptr || !ctx->mEffect->HasLoaded()) {
    return -1;
  }
  return NFxOp::RunNext(ops + 2, ctx, manager);
}

int CFxManager::GetResourceFromSet_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  CFxManager* const manager = static_cast< CFxManager* >(data);
  const int effect = manager->mEffects->GetParamSetByIdx(NFxOp::Read< short >(ops))->GetResultIdx(*ctx->mChar);
  if (effect < 0) {
    return -1;
  }
  ctx->mEffectIdx = effect;
  ctx->mEffect = manager->mEffects->GetEffectByIdx(effect);
  if (ctx->mEffect == nullptr || !ctx->mEffect->HasLoaded()) {
    return -1;
  }
  return NFxOp::RunNext(ops + 2, ctx, manager);
}

int CFxInst::GetNewNodeId() { return __atomic_add_fetch(&sNodeId, 1, __ATOMIC_SEQ_CST); }

CFxManager::CFxManager(const CCharInfo& info) : mEffects(info.GetEffects()), mEnabled(true), x19_(false), x1a_(0x20) {}

inline void CFxManager::Destruct(CFxInst* inst) {
  const uchar* const ops = inst->GetDestructOps();
  NFxOp::sDestructInstOpSet[*ops](this, ops + 1, inst);
}

CFxManager::~CFxManager() { DestroyEffects(); }

void CFxManager::DestroyEffects() {
  for (int i = 0; i < mInsts.size(); ++i) {
    if (CFxInst* const inst = mInsts[i]) {
      mInsts[i] = nullptr;
      Destruct(inst);
    }
  }
  mInsts.clear();
}

void CFxManager::Update(CChar& chr, const CTime32& dt) {
  if (mInsts.empty()) {
    return;
  }
  NFxOp::SFxContext ctx;
  ctx.mManager = this;
  ctx.mPose = chr.Pose();
  ctx.mChar = &chr;
  ctx.mDt = &dt;
  for (int i = 0; i < mInsts.size();) {
    CFxInst* const inst = mInsts[i];
    ctx.mInst = inst;
    ctx.mData = inst->GetData();
    if (NFxOp::RunNext(inst->GetUpdateOps(), &ctx, inst) != 0) {
      ++i;
    } else {
      mInsts.erase(mInsts.begin() + i);
      Destruct(inst);
    }
  }
}

void CFxManager::DeleteInstances(int group) {
  for (int i = 0; i < mInsts.size();) {
    CFxInst* const inst = mInsts[i];
    if (inst->GetGroup() == group) {
      mInsts.erase(mInsts.begin() + i);
      Destruct(inst);
    } else {
      ++i;
    }
  }
}

void CFxManager::StopInstances(int group) {
  for (int i = 0; i < mInsts.size();) {
    CFxInst* const inst = mInsts[i];
    if (inst->GetGroup() == group && NFxOp::sConstructFxSet[inst->GetStopOp()](nullptr, nullptr, inst) == 0) {
      mInsts.erase(mInsts.begin() + i);
      Destruct(inst);
    } else {
      ++i;
    }
  }
}

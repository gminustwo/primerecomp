#include "Kyoto/Animation/CAudioFxManager.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CTime32.hpp"
#include "Kyoto/Animation/CTimeMath.hpp"
#include "Kyoto/Animation/NFxOp.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"

int CAudioFxInst::Destruct_Func(CFxManager* manager, const uchar* ops, CFxInst* inst) {
  CAudioFxManager* const sounds = static_cast< CAudioFxManager* >(manager);
  CAudioFxInst* const sound = static_cast< CAudioFxInst* >(inst);
  if (sounds != nullptr && sounds->mVocalGroup == sound->mGroup) {
    sounds->ClearVocalState();
  }
  if (sound->mHandle.IsValid() && !sound->mDontStop) {
    sound->mHandle.Stop();
    sound->mHandle.SetNull();
  }
  CMemory::Free(sound);
  return 1;
}

bool CAudioFxInst::IsPlaying() const { return mHandle.IsValid() && mHandle.IsPlaying(); }

bool CAudioFxInst::IsLooped() const { return mHandle.IsValid() && mHandle.IsLooped(); }

int CAudioFxInst::Play2dSound_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  CAudioFxInst* const inst = static_cast< CAudioFxInst* >(ctx->mInst);
  const TLockedToken< CAudioSoundEffect > effect(*ctx->mEffect);
  NAudioManager::SSoundParameters parms;
  parms.mAreaAssetId = ctx->mChar->GetOwnerEntityAreaAssetId();
  inst->mHandle = effect->Play(parms);
  const int id = inst->mId;
  if (*ops != 0) {
    NFxOp::RunNext(ops, ctx, data);
  }
  return id;
}

int CAudioFxInst::Play3dSound_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  CAudioFxInst* const inst = static_cast< CAudioFxInst* >(data);
  const CVector3f& position = *static_cast< const CVector3f* >(inst->GetData());
  const TLockedToken< CAudioSoundEffect > effect(*ctx->mEffect);
  NAudioManager::SSoundParameters parms;
  parms.mRoutingMode = NAudioManager::ERoutingMode(4);
  parms.mAreaAssetId = ctx->mChar->GetOwnerEntityAreaAssetId();
  parms.mOwnerId = ctx->mChar->GetActorInfo()->mOwnerId;
  parms.x40_ = 1.f;
  parms.mTransform.SetTranslation(position);
  inst->mHandle = effect->Play(parms);
  const int id = inst->mId;
  if (*ops != 0) {
    NFxOp::RunNext(ops, ctx, data);
  }
  return id;
}

int CAudioFxInst::UpdatePosition_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  CAudioFxInst* const inst = static_cast< CAudioFxInst* >(ctx->mInst);
  const CTransform4f xf(CMatrix3f::skIdentity, *static_cast< const CVector3f* >(inst->GetData()));
  if (ctx->mDt != nullptr && ctx->mDt->GetType() == kTT_Time && ctx->mDt->GetTime() > 0.f) {
    inst->mHandle.SetTransformWithTimeDelta(xf, ctx->mDt->GetTime() * CTimeMath::skNativeRateInv32);
  } else {
    inst->mHandle.SetTransform(xf);
  }
  return NFxOp::sConstructFxSet[*ops](ops, ctx, data);
}

int CAudioFxInst::UpdateEffect_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  CAudioFxInst* const inst = static_cast< CAudioFxInst* >(ctx->mInst);
  if (ctx->mDt != nullptr) {
    inst->mTime += ctx->mDt->GetTime();
  }
  if (inst->mHandle.IsValid()) {
    if (inst->mHandle.IsPlaying()) {
      return 1;
    }
    inst->mHandle.SetNull();
  }
  return 0;
}

int CAudioFxInst::Stop_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  CAudioFxInst* const inst = static_cast< CAudioFxInst* >(data);
  if (inst->mHandle.IsValid()) {
    inst->mHandle.Stop();
  }
  inst->mActive = false;
  return inst->mGoesOn;
}

int CAudioFxInst::SetMinMax_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  CAudioFxInst* const inst = static_cast< CAudioFxInst* >(ctx->mInst);
  if (inst->mHandle.IsValid()) {
    inst->mHandle.Set3DMinMaxDistance(NFxOp::Read< float >(ops), NFxOp::Read< float >(ops + 4));
  }
  if (ops[8] != 0) {
    NFxOp::RunNext(ops + 8, ctx, data);
  }
  return 1;
}

CAudioFxManager::CAudioFxManager(const CCharInfo& info)
: CFxManager(info), mVocalEffect(-1), mVocalGroup(-1), mVocalPriority(0.f) {}

CAudioFxManager::~CAudioFxManager() { DestroyEffects(); }

void CAudioFxManager::ClearVocalState() {
  mVocalEffect = -1;
  mVocalGroup = -1;
  mVocalPriority = 0.f;
}

CAudioFxInst* CAudioFxManager::PriorVocalPlaying() {
  for (CFxInst* item : mInsts) {
    CAudioFxInst* const inst = static_cast< CAudioFxInst* >(item);
    if (inst->mGroup == mVocalGroup && inst->IsPlaying()) {
      return inst;
    }
  }
  return nullptr;
}

int CAudioFxManager::PreInstanceVocal(const uchar* ops, NFxOp::SFxContext* ctx, CAudioFxManager* manager) {
  const TLockedToken< CAudioSoundEffect > effect(*ctx->mEffect);
  if (!effect->IsVocal()) {
    return 0;
  }
  if (CAudioFxInst* const prior = manager->PriorVocalPlaying()) {
    if (ctx->mEffectIdx == manager->mVocalEffect) {
      const signed char refOp = static_cast< signed char >(ops[5]);
      if (refOp >= 0) {
        NFxOp::sRefInstOpSet[uchar(refOp)](prior, ctx->mAnim);
      }
      return prior->mId;
    }
    if (effect->GetPriority() < manager->mVocalPriority) {
      return -1;
    }
    manager->StopInstances(prior->mGroup);
    manager->ClearVocalState();
  }
  manager->mVocalEffect = ctx->mEffectIdx;
  manager->mVocalGroup = NFxOp::Read< short >(ops + 6);
  manager->mVocalPriority = effect->GetPriority();
  return 0;
}

int CAudioFxManager::NewInstance_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  CAudioFxManager* const manager = static_cast< CAudioFxManager* >(data);
  if (const int id = PreInstanceVocal(ops, ctx, manager)) {
    return id;
  }
  CAudioFxInst* const inst = static_cast< CAudioFxInst* >(
      CMemory::Alloc(ops[0], IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8"));
  const uint dataOffset = ops[1] + sizeof(CAudioFxInst);
  const uint destructOffset = dataOffset + ops[2];
  inst->mId = CFxInst::GetNewNodeId();
  inst->mGroup = NFxOp::Read< short >(ops + 6);
  inst->mActive = true;
  inst->mGoesOn = false;
  const uint dontStop = ops[4];
  inst->mData = dataOffset;
  inst->mDestructOps = destructOffset;
  inst->mDontStop = dontStop;
  inst->mRef = sizeof(CAudioFxInst);
  inst->mStopOp = NFxOp::kCF_AudioStop;
  inst->mTime = 0.f;
  inst->mUpdateOps = ops + NFxOp::Read< ushort >(ops + 8);
  const uchar* from = ops + NFxOp::Read< ushort >(ops + 10);
  uchar* to = reinterpret_cast< uchar* >(inst) + destructOffset;
  for (uint count = ops[3] + 1; count > 0; --count) {
    *to++ = *from++;
  }
  ctx->mInst = inst;
  ctx->mPose = ctx->mChar->Pose();
  ctx->mData = inst->GetData();
  NFxOp::RunNext(ops + 12, ctx, manager);
  manager->mInsts.reserve(manager->mInsts.size() + 1);
  manager->mInsts.push_back(inst);
  return inst->mId;
}

void CAudioFxManager::StopAllLoopedSounds() {
  for (int i = 0; i < mInsts.size();) {
    CAudioFxInst* const inst = GetInst(i);
    if (inst->IsLooped()) {
      mInsts.erase(mInsts.begin() + i);
      const uchar* const ops = inst->GetDestructOps();
      NFxOp::sDestructInstOpSet[*ops](this, ops + 1, inst);
    } else {
      ++i;
    }
  }
}

void CAudioFxManager::PauseLoopedSounds() {
  for (int i = 0; i < mInsts.size(); ++i) {
    CAudioFxInst* const inst = GetInst(i);
    if (inst->IsLooped()) {
      inst->Handle().SetPaused(true);
    }
  }
}

void CAudioFxManager::UnpauseLoopedSounds() {
  for (int i = 0; i < mInsts.size(); ++i) {
    CAudioFxInst* const inst = GetInst(i);
    if (inst->IsLooped()) {
      inst->Handle().SetPaused(false);
    }
  }
}

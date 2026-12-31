#include "Kyoto/Animation/CParticleFxManager.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CCharRender.hpp"
#include "Kyoto/Animation/CTime32.hpp"
#include "Kyoto/Animation/NFxOp.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"

int CParticleFxInst::Destruct_Func(CFxManager* manager, const uchar* ops, CFxInst* inst) {
  CParticleFxInst* const particles = static_cast< CParticleFxInst* >(inst);
  if (CParticleGen* const gen = particles->mGen) {
    particles->mGen = nullptr;
    delete gen;
  }
  CMemory::Free(particles);
  return 1;
}

int CParticleFxInst::UpdateEffect_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  CParticleFxInst* const inst = static_cast< CParticleFxInst* >(ctx->mInst);
  inst->mGen->SetExternalCoords(*static_cast< const CCoords* >(inst->GetData()));
  const NParticle::TUpdateFlags flags(uchar(ctx->mChar->Render()->UpdatesParticles()));
  inst->mGen->Update(ctx->mDt->GetTime() * CTimeMath::skNativeRateInv32, flags);
  return !inst->mGen->mDeletable;
}

int CParticleFxInst::Stop_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  CParticleFxInst* const inst = static_cast< CParticleFxInst* >(data);
  inst->mGen->ShutdownEffect();
  inst->mActive = false;
  return inst->mGoesOn;
}

bool CParticleFxInst::StartPrior(CChar& chr) {
  if (!mActive) {
    const bool resumed = mGen->ResumeEffect();
    mActive = true;
    return resumed;
  }
  return true;
}

int CParticleFxInst::ConstructEffect_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  CParticleFxInst* const inst = static_cast< CParticleFxInst* >(ctx->mInst);
  const TLockedToken< CParticleDescription > description(*ctx->mEffect);
  CParticleFxManager* const manager = static_cast< CParticleFxManager* >(ctx->mManager);
  CParticleSystemParms parms(*static_cast< const CCoords* >(inst->GetData()));
  parms.mExternalData = manager->GetExternalData();
  parms.mSeed = (NFxOp::Read< uint >(ops) ^ ctx->mChar->GetRandom().GetSeed()) * 0x1000193;
  parms.mAreaAssetId = ctx->mChar->GetOwnerEntityAreaAssetId();
  parms.mOwnerId = ctx->mChar->ActorInfo()->mOwnerId;
  CParticleGen* const gen = CParticleGen::ConstructNewParticleSystem(manager->GetScene(), description, parms);
  const int id = inst->mId;
  inst->mGen = gen;
  return id;
}

int CCharParticleIf::GetBoneId(const CStringHashedCase& name, bool mirrored) const {
  return mChar->GetInfo()->GetAbsContext().mNodes->GetNodeIdByName(name);
}

bool CCharParticleIf::GetBool(bool* out, int id) const {
  if (id == -1) {
    return false;
  }
  *out = mChar->GetPose().GetStateBit(id);
  return true;
}

bool CCharParticleIf::GetBoneLocation(CVector3f* out, int id) const {
  *out = mChar->GetOffset(id);
  return true;
}

bool CCharParticleIf::GetBoneRotation(CQuaternion* out, int id) const {
  CTransform4f xf = mChar->GetTransform(id);
  xf.Orthonormalize();
  *out = CQuaternion::FromMatrix(xf);
  return true;
}

int CCharParticleIf::GetBoolId(const CStringHashedCase& name) const { return GetBoneId(name, false); }

CParticleFxManager::CParticleFxManager(const CCharInfo& info, CChar& chr)
: CFxManager(info), mActorInfoProxy(nullptr), mCharIf(NEW CCharParticleIf(chr)) {
  if (const CCharRender* const render = chr.RenderOrNull()) {
    mScene = render->GetScene();
  }
  mActorInfoProxy = chr.ActorInfo()->mProxy;
  mExternalData.assign(new (CMemoryPooled::AllocPooled(0x34, true, (IAllocator::ECategory)15, nullptr))
                           CParticleExternalData());
  mExternalData->mAnimContext = mCharIf.get();
  mExternalData->mActorInfoProxy = mActorInfoProxy;
}

CParticleFxManager::~CParticleFxManager() {}

int CParticleFxManager::NewInstance_Func(const uchar* ops, NFxOp::SFxContext* ctx, void* data) {
  CParticleFxManager* const manager = static_cast< CParticleFxManager* >(data);
  CParticleFxInst* const inst = static_cast< CParticleFxInst* >(
      CMemory::Alloc(ops[0], IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8"));
  const uint dataOffset = ops[1] + sizeof(CParticleFxInst);
  const uint destructOffset = dataOffset + ops[2];
  inst->mGen = nullptr;
  inst->mId = CFxInst::GetNewNodeId();
  inst->mGroup = NFxOp::Read< short >(ops + 6);
  inst->mActive = true;
  const uint goesOn = ops[3];
  inst->mData = dataOffset;
  inst->mDestructOps = destructOffset;
  inst->mGoesOn = goesOn;
  inst->mRef = sizeof(CParticleFxInst);
  inst->mStopOp = NFxOp::kCF_ParticleStop;
  inst->mTime = 0.f;
  inst->mUpdateOps = ops + NFxOp::Read< ushort >(ops + 8);
  const uchar* from = ops + NFxOp::Read< ushort >(ops + 10);
  uchar* to = reinterpret_cast< uchar* >(inst) + destructOffset;
  for (uint count = ops[4] + 1; count > 0; --count) {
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

int CParticleFxManager::ResumePrior_Func(const uchar* ops, NFxOp::SFxContext* ctx, CFxManager* manager) {
  const short group = NFxOp::Read< short >(ops);
  for (int i = manager->GetCount() - 1; i >= 0; --i) {
    CParticleFxInst* const inst = static_cast< CParticleFxInst* >(manager->GetInst(i));
    if (inst->mGroup == group && inst->StartPrior(*ctx->mChar)) {
      const signed char refOp = static_cast< signed char >(ops[3]);
      if (refOp >= 0) {
        NFxOp::sRefInstOpSet[uchar(refOp)](inst, ctx->mAnim);
      }
      return inst->mId;
    }
  }
  return NFxOp::RunNext(ops + 4, ctx, manager);
}

int CParticleFxManager::UsePrior_Func(const uchar* ops, NFxOp::SFxContext* ctx, CFxManager* manager) {
  const short group = NFxOp::Read< short >(ops);
  for (int i = manager->GetCount() - 1; i >= 0; --i) {
    CParticleFxInst* const inst = static_cast< CParticleFxInst* >(manager->GetInst(i));
    if (inst->mGroup == group && inst->mActive) {
      const signed char refOp = static_cast< signed char >(ops[3]);
      if (refOp >= 0) {
        NFxOp::sRefInstOpSet[uchar(refOp)](inst, ctx->mAnim);
      }
      return inst->mId;
    }
  }
  return NFxOp::RunNext(ops + 4, ctx, manager);
}

int CParticleFxManager::StopPrior_Func(const uchar* ops, NFxOp::SFxContext* ctx, CFxManager* manager) {
  if (manager->GetCount() != 0) {
    manager->StopInstances(NFxOp::Read< short >(ops));
  }
  if (ops[2] == 0) {
    return -1;
  }
  return NFxOp::RunNext(ops + 4, ctx, manager);
}

int CParticleFxManager::KillPrior_Func(const uchar* ops, NFxOp::SFxContext* ctx, CFxManager* manager) {
  if (manager->GetCount() != 0) {
    manager->DeleteInstances(NFxOp::Read< short >(ops));
  }
  if (ops[2] == 0) {
    return -1;
  }
  return NFxOp::RunNext(ops + 4, ctx, manager);
}

int CParticleFxManager::IgnorePrior_Func(const uchar* ops, NFxOp::SFxContext* ctx, CFxManager* manager) {
  return NFxOp::RunNext(ops + 4, ctx, manager);
}

void CParticleFxManager::SetActorProxy(CActorInfoProxy* proxy) {
  mActorInfoProxy = proxy;
  mExternalData->mAnimContext = mCharIf.get();
  mExternalData->mActorInfoProxy = mActorInfoProxy;
}

bool CParticleFxManager::SetActive(bool active) {
  for (CFxInst* item : mInsts) {
    CParticleFxInst* const inst = static_cast< CParticleFxInst* >(item);
    if (inst != nullptr && inst->mGen != nullptr) {
      inst->mGen->EnableSystem(active);
    }
  }
  return true;
}

bool CParticleFxManager::KeepOnlyDeathEffects() {
  if (mInsts.empty()) {
    return false;
  }
  for (int i = 0; i < mInsts.size();) {
    CParticleFxInst* const inst = GetInst(i);
    if (inst->mGen->mFogMode) { // the bit's name may be wrong
      inst->mGen->ShutdownEffect();
      ++i;
      inst->mActive = false;
    } else {
      mInsts.erase(mInsts.begin() + i);
      const uchar* const ops = inst->GetDestructOps();
      NFxOp::sDestructInstOpSet[*ops](this, ops + 1, inst);
    }
  }
  return !mInsts.empty();
}

bool CParticleFxManager::SetModulationColorAllActiveEffects(const CColor4f& color) {
  for (CFxInst* item : mInsts) {
    if (CParticleGen* const gen = static_cast< CParticleFxInst* >(item)->mGen) {
      if (!gen->SetModulationColor(CColor4i::FromColor4f(color), true)) {
        return false;
      }
    }
  }
  return true;
}

// As in the game: it asks the first one again and again.
bool CParticleFxManager::IsDeletable() const {
  while (mInsts.size() > 0) {
    if (!GetInst(0)->mGen->IsSystemDeletable()) {
      return false;
    }
  }
  return true;
}

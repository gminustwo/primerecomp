#include "MetroidPrime/CActorModelParticlesMP1.hpp"

#include "Kyoto/Animation/CAnimRenderData.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharRender.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/string.hpp"

namespace {
const char* const skParticleNames[] = {
    "Effect_OnFire",   "Effect_IceBreak", "Effect_Ash",   "Effect_FirePop",
    "Effect_Electric", "Effect_IcePop",   "Effect_Light",
};

const CColor4i skWhite(uchar(255), uchar(255), uchar(255), uchar(255));

inline bool IsMediumOrLarge(const CActorMP1& actor) {
  const CPatternedMP1* patterned = TCastToPtr< CPatternedMP1 >(&const_cast< CActorMP1& >(actor));
  return patterned != nullptr &&
         patterned->GetKnockBackCtrl().GetCreatureSize() != CKnockBackMgrMP1::kCS_Small;
}

inline CSkinnedModelSceneNodeProxyMP1* AnimatedModelProxy(CActorMP1& actor) {
  CModelDataMP1* model = actor.ModelData();
  return model->HasAnimation() ? model->PickAnimatedModelProxy(NModelDataMP1::kWM_Normal) : nullptr;
}
} // namespace

CActorModelParticlesMP1::CSystem::CSystem(const char*) : mRefCount(0), mLoaded(false) {}

void CActorModelParticlesMP1::CSystem::AddRef() {
  ++mRefCount;
  if (mRefCount == 1) {
    Lock();
  }
}

void CActorModelParticlesMP1::CSystem::DelRef() {
  --mRefCount;
  if (mRefCount <= 0) {
    Unlock();
  }
}

void CActorModelParticlesMP1::CSystem::Lock() { mLoaded = true; }

void CActorModelParticlesMP1::CSystem::Unlock() { mLoaded = false; }

void CActorModelParticlesMP1::CSystem::Update() {
  if (mLoaded || mRefCount == 0) {
    return;
  }
  mLoaded = true;
}

CActorModelParticlesMP1::CItem::CItem(const CActorMP1& actor, CActorModelParticlesMP1& parent)
: mActorId(actor.GetUniqueId())
, mAreaId(actor.GetAreaId())
, mFires(8)
, mFireDelayTimer(0.f)
, mOnFire(false)
, mAshPointIterator(0)
, mAshMaxParticles(-1)
, mAshSeed(99)
, mIcePointIterator(-1)
, mIceSeed(99)
, mElectricPointIterator(0)
, mElectricSeed(99)
, mElectricColor(uchar(255), uchar(255), uchar(255), uchar(255))
, mParticleOffsetScale(1.f, 1.f, 1.f)
, mTransform(CTransform4f::skIdentity)
, mParent(&parent)
, mThermalCold(false)
, mThermalHot(false)
, mRemTime(10.f)
, mLockDeps(0) {}

CActorModelParticlesMP1::CItem::~CItem() {
  mSfx.Stop();
  mSfx.SetNull();
  if (mLockDeps != 0) {
    for (int i = 0; i < kST_Count; ++i) {
      if (mLockDeps & (1 << i)) {
        mParent->DelTypeRef(ESystemTypes(i));
      }
    }
  }
}

void CActorModelParticlesMP1::CItem::UseType(ESystemTypes type) {
  const uchar mask = 1 << type;
  if (!(mLockDeps & mask)) {
    mParent->AddTypeRef(type);
    mLockDeps |= mask;
  }
}

void CActorModelParticlesMP1::CItem::DontUseType(ESystemTypes type) {
  const uchar mask = 1 << type;
  if (mLockDeps & mask) {
    mParent->DelTypeRef(type);
    mLockDeps &= ~mask;
  }
}

bool CActorModelParticlesMP1::CItem::Update(float dt, CStateManager& mgr) {
  CActorMP1* actor = static_cast< CActorMP1* >(GameLogicMP1(mgr).ObjectById(mActorId));
  if (actor != nullptr && actor->HasModelData()) {
    mParticleOffsetScale = actor->GetModelData()->GetScale();
    mTransform = actor->GetTransform();
    mAreaId = actor->GetAreaId();
  } else {
    mActorId = kInvalidUniqueId;
    mAshMaxParticles = 0;
    mIcePointIterator = -1;
    if (mElectricGen.get() != nullptr) {
      mElectricGen->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
    mSfx.Stop();
    mSfx.SetNull();
    mRemTime -= dt;
    if (mRemTime <= 0.f) {
      return false;
    }
  }
  bool active = UpdateFire(dt, actor, mgr);
  active |= UpdateAsh(dt, actor, mgr);
  active |= UpdateIce(dt, actor, mgr);
  active |= UpdateFirePop(dt, actor, mgr);
  active |= UpdateElectric(dt, actor, mgr);
  active |= UpdateRainSplash(dt, actor, mgr);
  active |= UpdateLight(dt, actor, mgr);
  active |= UpdateIcePop(dt, actor, mgr);
  return active;
}

bool CActorModelParticlesMP1::CItem::UpdateFire(float dt, CActorMP1* actor, CStateManager& mgr) {
  bool burning = false;
  bool active = false;
  mFireDelayTimer -= dt;
  if (mFireDelayTimer <= 0.f) {
    mFireDelayTimer = 0.f;
  }
  if (mLockDeps & (1 << kST_OnFire)) {
    if (mParent->mLoadedDeps & (1 << kST_OnFire)) {
      if (actor != nullptr && mOnFire && actor->HasAnimation()) {
        const rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT > surface = mParent->SurfaceData(*actor);
        bool create = surface && surface->IsReady();
        if (mAshGen.get() != nullptr) {
          create = false;
        } else if (!IsMediumOrLarge(*actor)) {
          int count = 0;
          for (int i = 0; i < 8; ++i) {
            if (mFires[i].mGen.get() != nullptr) {
              ++count;
            }
          }
          if (count >= 4) {
            create = false;
          }
        }
        if (create) {
          for (int i = 0; i < 8; ++i) {
            SFire& fire = mFires[i];
            if (fire.mGen.get() == nullptr) {
              const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->CurrentArea();
              fire.mSeed = area->Random().Next();
              fire.mGen = rstl::auto_ptr< CElementGen >(mParent->MakeFireGen(mgr, actor));
              const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
              bool placed = false;
              // Where the player who shoots at it sees it.
              if (!mgr.DisplayManager()->GetCameraManager()->IsInCinematicCamera() &&
                  gameLogic.GetPlayer()->GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed &&
                  gameLogic.GetPlayer()->GetPlayerGun()->GetPrimaryWeaponId() == CPlayerStateMP1::kBI_Plasma &&
                  actor->AnimationData()->GetChar() != nullptr &&
                  actor->AnimationData()->GetChar()->GetRender()->GetRenderData().Get() != nullptr) {
                actor->AnimationData()->GetChar()->PreRender(NAnim::kSR_Yes);
                const CAnimRenderDataRef renderData(
                    actor->AnimationData()->GetChar()->GetRender()->GetRenderData());
                const CUnitVector3f dir(gameLogic.GetPlayer()->GetTranslation() - actor->GetTranslation());
                placed = surface->GetNextSurfaceDataTowardDirection(16, dir, 0.125f, renderData,
                                                                    actor->GetTransform(), fire.mPlace);
              }
              if (!placed) {
                surface->GetNextSurfaceData(fire.mPlace);
              }
              mFireDelayTimer = 0.3f;
              break;
            }
          }
        }
        if (!mSfx.IsValid()) {
          const CObjectId& sound = IsMediumOrLarge(*actor) ? NMP1AudioSounds::SFXeff_x_fire_lp_00_looped
                                                           : NMP1AudioSounds::SFXeff_x_fire_lp_01_looped;
          mSfx = NMP1AudioUtils::CSfxManager::AddEmitter(
              sound, *actor->GetOwnerGOC(), actor->GetOwnerGOC()->EntityGOC()->GetTransform(),
              CVector3f::skZeroVector, true, true, 0x7f, 0);
        }
        mOnFire = false;
      }
      for (int i = 0; i < 8; ++i) {
        SFire& fire = mFires[i];
        if (fire.mGen.get() != nullptr) {
          if (fire.mGen->IsSystemDeletable()) {
            fire.mGen = rstl::auto_ptr< CElementGen >();
          } else {
            fire.mGen->Update(dt, NParticle::TUpdateFlags(1));
            burning = true;
            active = true;
          }
        }
      }
    } else {
      active = true;
    }
  }
  if (mSfx.IsValid()) {
    if (burning) {
      mSfx.SetTransform(mTransform);
    } else {
      mSfx.Stop();
      mSfx.SetNull();
    }
  }
  if (!active) {
    DontUseType(kST_OnFire);
  }
  return active;
}

bool CActorModelParticlesMP1::CItem::UpdateAsh(float dt, const CActorMP1* actor, CStateManager& mgr) {
  if (mAshGen.get() != nullptr) {
    if (mAshMaxParticles == 0 && mAshGen->IsSystemDeletable()) {
      mAshGen = rstl::auto_ptr< CElementGen >();
    } else {
      if (actor != nullptr) {
        NParticleUtilsMP1::elementgen_set_global_orientation_and_translation(*mAshGen, actor->GetTransform());
      }
      mAshGen->Update(dt, NParticle::TUpdateFlags(1));
      return true;
    }
  } else if ((mLockDeps & (1 << kST_Ash)) && actor != nullptr) {
    if (mParent->mLoadedDeps & (1 << kST_Ash)) {
      CElementGen* const gen = mParent->MakeAshGen(mgr, actor);
      mAshGen = rstl::auto_ptr< CElementGen >(gen);
      mAshPointIterator = 0;
      NParticleUtilsMP1::elementgen_set_global_orientation_and_translation(*gen, actor->GetTransform());
      const float scale = IsMediumOrLarge(*actor) ? 1.f : 0.3f;
      mAshMaxParticles = uint(scale * float(gen->GetMaxParticles()));
      mAshSeed = mgr.AreaManager()->CurrentArea()->Random().Next();
    }
    return true;
  }
  DontUseType(kST_Ash);
  return false;
}

bool CActorModelParticlesMP1::CItem::UpdateIce(float dt, const CActorMP1* actor, CStateManager& mgr) {
  if (mIcePointIterator != -1) {
    return true;
  }
  if (!mIceGens.empty()) {
    bool active = false;
    for (rstl::auto_ptr< CElementGen >& gen : mIceGens) {
      active |= !gen->IsSystemDeletable();
      gen->Update(dt, NParticle::TUpdateFlags(1));
    }
    if (active) {
      return true;
    }
    mIceGens.clear();
  } else if ((mLockDeps & (1 << kST_Ice)) && actor != nullptr) {
    if (mParent->mLoadedDeps & (1 << kST_Ice)) {
      const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->CurrentArea();
      mIcePointIterator = 0;
      mIceSeed = area->Random().Next();
    }
    return true;
  }
  DontUseType(kST_Ice);
  return false;
}

bool CActorModelParticlesMP1::CItem::UpdateFirePop(float dt, const CActorMP1* actor, CStateManager& mgr) {
  if (mFirePopGen.get() != nullptr) {
    if (mFirePopGen->IsSystemDeletable()) {
      mFirePopGen = rstl::auto_ptr< CElementGen >();
    } else {
      mFirePopGen->Update(dt, NParticle::TUpdateFlags(1));
      return true;
    }
  } else if ((mLockDeps & (1 << kST_FirePop)) && actor != nullptr) {
    if (mParent->mLoadedDeps & (1 << kST_FirePop)) {
      CElementGen* const gen = mParent->MakeFirePopGen(mgr, actor);
      NParticleUtilsMP1::elementgen_set_global_orientation(*gen, actor->GetTransform());
      NParticleUtilsMP1::elementgen_set_global_translation(*gen,
                                                           actor->GetRenderBoundsCached().GetCenterPoint());
      mFirePopGen = rstl::auto_ptr< CElementGen >(gen, true);
    }
    return true;
  }
  DontUseType(kST_FirePop);
  return false;
}

bool CActorModelParticlesMP1::CItem::UpdateElectric(float dt, const CActorMP1* actor, CStateManager& mgr) {
  if (mElectricGen.get() != nullptr) {
    if (mElectricGen->IsSystemDeletable()) {
      mElectricGen = rstl::auto_ptr< CParticleElectric >();
    } else {
      if (actor != nullptr && actor->GetActive()) {
        mElectricGen->SetGlobalOrientation(actor->GetTransform().GetRotation());
        mElectricGen->SetGlobalTranslation(actor->GetTranslation());
      }
      if (actor == nullptr || actor->GetActive()) {
        mElectricGen->SetModulationColor(mElectricColor, true);
        mElectricGen->Update(dt, NParticle::TUpdateFlags(1));
        return true;
      }
    }
  } else if ((mLockDeps & (1 << kST_Electric)) && actor != nullptr) {
    if (mParent->mLoadedDeps & (1 << kST_Electric)) {
      CParticleElectric* const gen = mParent->MakeElectricGen(mgr, actor);
      gen->SetModulationColor(mElectricColor, true);
      mElectricGen = rstl::auto_ptr< CParticleElectric >(gen);
      mElectricPointIterator = 0;
      mElectricSeed = mgr.AreaManager()->CurrentArea()->Random().Next();
    }
    return true;
  }
  DontUseType(kST_Electric);
  return false;
}

bool CActorModelParticlesMP1::CItem::UpdateRainSplash(float dt, const CActorMP1*, CStateManager& mgr) {
  if (mRainSplashGen.get() != nullptr) {
    if (!mRainSplashGen->IsRaining()) {
      mRainSplashGen = rstl::auto_ptr< CRainSplashGenMP1 >();
    } else {
      mRainSplashGen->Update(dt, mgr);
      return true;
    }
  }
  return false;
}

bool CActorModelParticlesMP1::CItem::UpdateLight(float dt, const CActorMP1* actor, CStateManager& mgr) {
  if ((mLockDeps & (1 << kST_OnFire)) && (mLockDeps & (1 << kST_Light))) {
    if (!(mParent->mLoadedDeps & (1 << kST_Light))) {
      return true;
    }
    if (mLightGen.get() == nullptr) {
      mLightGen = rstl::auto_ptr< CElementGen >(mParent->MakeLightGen(mgr, actor));
    }
    if (!mLightGen->IsSystemDeletable()) {
      if (actor != nullptr) {
        CTransform4f xf = actor->GetTransform();
        xf = xf.WithTranslation(actor->GetTouchBounds()->GetCenterPoint());
        NParticleUtilsMP1::elementgen_set_global_orientation_and_translation(*mLightGen, xf);
      }
      mLightGen->Update(dt, NParticle::TUpdateFlags(1));
      return true;
    }
  }
  mLightGen = rstl::auto_ptr< CElementGen >();
  DontUseType(kST_Light);
  return false;
}

bool CActorModelParticlesMP1::CItem::UpdateIcePop(float dt, const CActorMP1* actor, CStateManager& mgr) {
  if (mIcePopGen.get() != nullptr) {
    if (mIcePopGen->IsSystemDeletable()) {
      mIcePopGen = rstl::auto_ptr< CElementGen >();
    } else {
      mIcePopGen->Update(dt, NParticle::TUpdateFlags(1));
      return true;
    }
  } else if ((mLockDeps & (1 << kST_IcePop)) && actor != nullptr) {
    if (mParent->mLoadedDeps & (1 << kST_IcePop)) {
      CElementGen* const gen = mParent->MakeIcePopGen(mgr, actor);
      NParticleUtilsMP1::elementgen_set_global_orientation(*gen, actor->GetTransform());
      NParticleUtilsMP1::elementgen_set_global_translation(*gen,
                                                           actor->GetRenderBoundsCached().GetCenterPoint());
      mIcePopGen = rstl::auto_ptr< CElementGen >(gen, true);
    }
    return true;
  }
  DontUseType(kST_IcePop);
  return false;
}

void CActorModelParticlesMP1::CItem::PreRender(CStateManagerGameLogicMP1& gameLogic) {
  CActorMP1* actor = static_cast< CActorMP1* >(gameLogic.ObjectById(mActorId));
  if (actor != nullptr && actor->HasModelData()) {
    GeneratePoints(*actor);
  }
}

void CActorModelParticlesMP1::CItem::GeneratePoints(CActorMP1& actor) {
  rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT > surface = mParent->SurfaceData(actor);
  if (!surface || !surface->IsReady()) {
    return;
  }
  const CTransform4f& xf = actor.GetTransform();
  CAnimRenderDataRef renderData;
  SModelSurfaceSampleMPT sample;
  if (actor.HasAnimation()) {
    if (CChar* const chr = actor.AnimationData()->GetChar()) {
      chr->PreRender(NAnim::kSR_Yes);
      renderData = chr->GetRender()->GetRenderData();
    }
  }
  if (renderData.Get() == nullptr) {
    return;
  }
  bool used = false;
  for (int i = 0; i < 8; ++i) {
    SFire& fire = mFires[i];
    if (CElementGen* const gen = fire.mGen.get()) {
      CRandom16 random(fire.mSeed);
      surface->GetAnimatedSurfaceSample(fire.mPlace, random, renderData, sample);
      NParticleUtilsMP1::elementgen_set_translation(
          *gen, xf * CVector3f::ByElementMultiply(mParticleOffsetScale, sample.mPosition));
      used = true;
    }
  }
  if (mAshMaxParticles > 0) {
    CRandom16 random(mAshSeed);
    const int count = mAshMaxParticles < 16 ? mAshMaxParticles : 16;
    for (int i = 0; i < count; ++i) {
      surface->GetNextSurfaceSample(random, renderData, CTransform4f::skIdentity, sample);
      NParticleUtilsMP1::elementgen_set_translation(
          *mAshGen, CVector3f::ByElementMultiply(mParticleOffsetScale, sample.mPosition));
      CVector3f normal(sample.mNormal.GetX(), 0.f, sample.mNormal.GetZ());
      if (normal.IsNormalizable()) {
        normal.Normalize();
        const CVector3f right = CVector3f::Cross(CVector3f(0.f, 1.f, 0.f), normal);
        NParticleUtilsMP1::elementgen_set_orientation(
            *mAshGen,
            CTransform4f::FromColumns(right, CVector3f::skUpVector, normal, CVector3f::skZeroVector));
      }
      NParticleUtilsMP1::elementgen_force_particle_creation_after_external_transform_data_was_set(*mAshGen, 1);
      used = true;
    }
    mAshGen->HACK_ForceUpdateRenderState(CParticleGen::kR_No);
    mAshMaxParticles -= count;
    mAshSeed = random.GetSeed();
  }
  if (mIcePointIterator != -1) {
    uint seed = mIceSeed;
    CRandom16 seeds(mIceSeed);
    for (int i = 0; i < mIceGens.size(); ++i) {
      seed = seeds.Next();
    }
    CRandom16 random(mIceSeed);
    CElementGen* const gen = mParent->MakeIceGen(actor, seed);
    if (gen != nullptr) {
      NParticleUtilsMP1::elementgen_set_global_orientation_and_translation(*gen, mTransform);
      surface->GetNextSurfaceSample(random, renderData, CTransform4f::skIdentity, sample);
      NParticleUtilsMP1::elementgen_set_translation(
          *gen, CVector3f::ByElementMultiply(mParticleOffsetScale, sample.mPosition));
      const CUnitVector3f normal(sample.mNormal.AsNormalized());
      NParticleUtilsMP1::elementgen_set_orientation(*gen, CTransform4f::MakeRotationsBasedOnDir(normal));
      mIceGens.push_back(rstl::auto_ptr< CElementGen >(gen));
      if (mIceGens.size() == 4) {
        mIcePointIterator = -1;
      }
      used = true;
    } else {
      mIcePointIterator = -1;
      DontUseType(kST_Ice);
    }
  }
  if (mElectricGen.get() != nullptr && mElectricGen->GetParticleEmission()) {
    CRandom16 random(mElectricSeed);
    mElectricGen->SetStartLocation(CVector3f::ByElementMultiply(
        mParticleOffsetScale, surface->GetNextTriangleCentroidLocalSpace(renderData)));
    mElectricGen->SetEndLocation(CVector3f::ByElementMultiply(
        mParticleOffsetScale, surface->GetNextTriangleCentroidLocalSpace(renderData)));
    mElectricGen->ForceParticleCreation(1, true);
    mElectricSeed = random.GetSeed();
    used = true;
  }
  if (mRainSplashGen.get() != nullptr) {
    mRainSplashGen->GeneratePoints(surface, xf, renderData);
    used = true;
  }
  mParent->RequestSurfaceDataForActor(actor, NModelSurfaceDataMPT::EGenerationState(used));
}

CActorModelParticlesMP1::CActorModelParticlesMP1()
: mFireDesc(NParticleUtilsMP1::build_gen_description_by_name("Effect_OnFire"))
, mAshDesc(NParticleUtilsMP1::build_gen_description_by_name("Effect_Ash"))
, mIceBreakDesc(NParticleUtilsMP1::build_gen_description_by_name("Effect_IceBreak"))
, mFirePopDesc(NParticleUtilsMP1::build_gen_description_by_name("Effect_FirePop"))
, mIcePopDesc(NParticleUtilsMP1::build_gen_description_by_name("Effect_IcePop"))
, mElectricDesc(NParticleUtilsMP1::electric_build_description("Effect_Electric"))
, mLightDesc(NParticleUtilsMP1::build_gen_description_by_name("Effect_Light")) {
  InitializeSystemTypes();
}

CActorModelParticlesMP1::~CActorModelParticlesMP1() {}

void CActorModelParticlesMP1::InitializeSystemTypes() {
  for (int i = 0; i < kST_Count; ++i) {
    const rstl::string name = rstl::string_l(skParticleNames[i]) + rstl::string_l("_DGRP");
    mSystems.push_back(CSystem(name.data()));
  }
}

void CActorModelParticlesMP1::Initialize(CStateManager& mgr) { mExternalData.SetupProxyWithoutGOC(mgr); }

void CActorModelParticlesMP1::AddTypeRef(ESystemTypes type) {
  const uchar mask = 1 << type;
  mSystems[type].AddRef();
  if (!(mLoadedDeps & mask)) {
    mLoadingDeps |= mask;
  }
}

void CActorModelParticlesMP1::DelTypeRef(ESystemTypes type) {
  CSystem& system = mSystems[type];
  system.DelRef();
  if (system.mRefCount == 0) {
    const uchar mask = ~(1 << type);
    mLoadingDeps &= mask;
    mLoadedDeps &= mask;
    mJustLoadedDeps &= mask;
  }
}

void CActorModelParticlesMP1::UpdateSystemTypes() {
  if (mLoadingDeps == 0) {
    return;
  }
  mJustLoadedDeps = 0;
  for (int i = 0; i < kST_Count; ++i) {
    const uchar mask = 1 << i;
    if (mLoadingDeps & mask) {
      CSystem& system = mSystems[i];
      system.Update();
      if (system.mLoaded) {
        mJustLoadedDeps |= mask;
        mLoadingDeps &= ~mask;
      }
    }
  }
  mLoadedDeps |= mJustLoadedDeps;
}

void CActorModelParticlesMP1::Update(float dt, CStateManager& mgr) {
  UpdateSystemTypes();
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  for (TItemIterator it = mItems.begin(); it != mItems.end();) {
    if (!it->Update(dt, mgr)) {
      if (CActorMP1* actor = TCastToPtr< CActorMP1 >(gameLogic.ObjectById(it->mActorId))) {
        actor->SetPointGeneratorParticles(false);
      }
      it = mItems.erase(it);
    } else {
      ++it;
    }
  }
}

void CActorModelParticlesMP1::PreRender(CStateManager& mgr) {
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  for (CItem& item : mItems) {
    item.PreRender(gameLogic);
  }
}

CElementGen* CActorModelParticlesMP1::MakeFireGen(CStateManager& mgr, const CActorMP1* actor) {
  return NParticleUtilsMP1::elementgen_build(
      TLockedToken< CGenDescription >(mFireDesc), actor->GetArea()->GetSceneProxy(),
      NParticleUtilsMP1::build_params(mgr, *mgr.AreaManager()->CurrentArea(), actor, mExternalData.mData));
}

CElementGen* CActorModelParticlesMP1::MakeAshGen(CStateManager& mgr, const CActorMP1* actor) {
  return NParticleUtilsMP1::elementgen_build(
      TLockedToken< CGenDescription >(mAshDesc), actor->GetArea()->GetSceneProxy(),
      NParticleUtilsMP1::build_params(mgr, *mgr.AreaManager()->CurrentArea(), actor, mExternalData.mData));
}

CElementGen* CActorModelParticlesMP1::MakeIceGen(CActorMP1& actor, uint seed) {
  CParticleSystemParms parms = NParticleUtilsMP1::build_params_non_random_seed(nullptr, mExternalData.mData);
  parms.mSeed = seed;
  return NParticleUtilsMP1::elementgen_build(TLockedToken< CGenDescription >(mIceBreakDesc),
                                             actor.GetArea()->GetSceneProxy(), parms);
}

CElementGen* CActorModelParticlesMP1::MakeFirePopGen(CStateManager& mgr, const CActorMP1* actor) {
  return NParticleUtilsMP1::elementgen_build(
      TLockedToken< CGenDescription >(mFirePopDesc), actor->GetArea()->GetSceneProxy(),
      NParticleUtilsMP1::build_params(mgr, *mgr.AreaManager()->CurrentArea(), actor, mExternalData.mData));
}

CElementGen* CActorModelParticlesMP1::MakeIcePopGen(CStateManager& mgr, const CActorMP1* actor) {
  return NParticleUtilsMP1::elementgen_build(
      TLockedToken< CGenDescription >(mIcePopDesc), actor->GetArea()->GetSceneProxy(),
      NParticleUtilsMP1::build_params(mgr, *mgr.AreaManager()->CurrentArea(), actor, mExternalData.mData));
}

CElementGen* CActorModelParticlesMP1::MakeLightGen(CStateManager& mgr, const CActorMP1* actor) {
  return NParticleUtilsMP1::elementgen_build(
      TLockedToken< CGenDescription >(mLightDesc), actor->GetArea()->GetSceneProxy(),
      NParticleUtilsMP1::build_params(mgr, *mgr.AreaManager()->CurrentArea(), actor, mExternalData.mData));
}

CParticleElectric* CActorModelParticlesMP1::MakeElectricGen(CStateManager& mgr, const CActorMP1* actor) {
  return static_cast< CParticleElectric* >(NParticleUtilsMP1::electric_build(
      actor->GetArea()->GetSceneProxy(), TLockedToken< CElectricDescription >(mElectricDesc),
      NParticleUtilsMP1::build_params(mgr, *mgr.AreaManager()->CurrentArea(), actor, mExternalData.mData)));
}

rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT > CActorModelParticlesMP1::SurfaceData(CActorMP1& actor) {
  if (CSkinnedModelSceneNodeProxyMP1* proxy = AnimatedModelProxy(actor)) {
    return proxy->SurfaceData();
  }
  return rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT >();
}

void CActorModelParticlesMP1::RequestSurfaceDataForActor(CActorMP1& actor,
                                                         NModelSurfaceDataMPT::EGenerationState state) {
  if (CSkinnedModelSceneNodeProxyMP1* proxy = AnimatedModelProxy(actor)) {
    proxy->RequestSurfaceData(state);
  }
}

void CActorModelParticlesMP1::StartAsh(CActorMP1& actor) { FindOrCreateSystem(actor)->UseType(kST_Ash); }

void CActorModelParticlesMP1::DoFirePop(CActorMP1& actor) { FindOrCreateSystem(actor)->UseType(kST_FirePop); }

void CActorModelParticlesMP1::DoIcePop(CActorMP1& actor) { FindOrCreateSystem(actor)->UseType(kST_IcePop); }

void CActorModelParticlesMP1::StartIce(CActorMP1& actor) { FindOrCreateSystem(actor)->UseType(kST_Ice); }

void CActorModelParticlesMP1::StartElectric(CActorMP1& actor) {
  const TItemIterator it = FindOrCreateSystem(actor);
  if (it->mElectricGen.get() == nullptr) {
    it->UseType(kST_Electric);
  } else if (!it->mElectricGen->GetParticleEmission()) {
    it->mElectricGen->SetParticleEmission(true, CParticleGen::kR_Yes);
  }
}

void CActorModelParticlesMP1::StopElectric(CActorMP1& actor) {
  if (actor.GetPointGeneratorParticles()) {
    const TItemIterator it = FindSystem(actor.GetUniqueId());
    if (it != mItems.end() && it->mElectricGen.get() != nullptr) {
      it->mElectricGen->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
  }
}

void CActorModelParticlesMP1::LightDudeOnFire(CActorMP1& actor) {
  const TItemIterator it = FindOrCreateSystem(actor);
  it->UseType(kST_OnFire);
  if (it->mFireDelayTimer <= 0.f) {
    it->mOnFire = true;
  }
  it->UseType(kST_Light);
}

void CActorModelParticlesMP1::StopFire(CActorMP1& actor) {
  if (actor.GetPointGeneratorParticles()) {
    const TItemIterator it = FindSystem(actor.GetUniqueId());
    if (it != mItems.end()) {
      for (int i = 0; i < 8; ++i) {
        if (CElementGen* const gen = it->mFires[i].mGen.get()) {
          gen->SetParticleEmission(false, CParticleGen::kR_Yes);
        }
      }
      if (it->mLightGen.get() != nullptr) {
        it->mLightGen->SetParticleEmission(false, CParticleGen::kR_Yes);
        it->mLightGen = rstl::auto_ptr< CElementGen >();
      }
    }
  }
}

bool CActorModelParticlesMP1::IsDudeOnFire(const CActorMP1& actor) const {
  if (actor.GetPointGeneratorParticles()) {
    const TItemIterator it = FindSystem(actor.GetUniqueId());
    if (it != mItems.end() && it->mAshGen.get() == nullptr) {
      for (int i = 0; i < 8; ++i) {
        if (it->mFires[i].mGen.get() != nullptr) {
          return true;
        }
      }
    }
  }
  return false;
}

void CActorModelParticlesMP1::StartRainSplashes(CActorMP1& actor, CStateManager&, int maxSplashes, int genRate,
                                                float minZ) {
  const TItemIterator it = FindOrCreateSystem(actor);
  if (it->mRainSplashGen.get() == nullptr && actor.HasModelData()) {
    it->mRainSplashGen = rstl::auto_ptr< CRainSplashGenMP1 >(
        NEW CRainSplashGenMP1(actor.GetModelData()->GetScale(), maxSplashes, genRate, minZ, 0.1875f));
  }
}

void CActorModelParticlesMP1::StopRainSplashes(CActorMP1& actor) {
  const TItemIterator it = FindOrCreateSystem(actor);
  if (it->mRainSplashGen.get() != nullptr) {
    it->mRainSplashGen = rstl::auto_ptr< CRainSplashGenMP1 >();
  }
}

CActorModelParticlesMP1::TItemIterator CActorModelParticlesMP1::FindOrCreateSystem(CActorMP1& actor) {
  if (actor.GetPointGeneratorParticles()) {
    for (TItemIterator it = mItems.begin(); it != mItems.end(); ++it) {
      if (it->mActorId == actor.GetUniqueId()) {
        return it;
      }
    }
  }
  actor.SetPointGeneratorParticles(true);
  return mItems.insert(mItems.begin(), CItem(actor, *this));
}

CActorModelParticlesMP1::TItemIterator CActorModelParticlesMP1::FindSystem(TUniqueId uid) const {
  for (TItemIterator it = mItems.begin(); it != mItems.end(); ++it) {
    if (it->mActorId == uid) {
      return it;
    }
  }
  return mItems.end();
}

CActorModelParticlesMP1::TItemIterator CActorModelParticlesMP1::FindSystem(TUniqueId uid) {
  for (TItemIterator it = mItems.begin(); it != mItems.end(); ++it) {
    if (it->mActorId == uid) {
      return it;
    }
  }
  return mItems.end();
}

void CActorModelParticlesMP1::AddStragglersToRenderer(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  const bool notCold = gameLogic.GetThermalFlag() != 1;
  const bool notHot = gameLogic.GetThermalFlag() != 0;
  for (const CItem& item : mItems) {
    if (item.mAreaId == kInvalidAreaUniqueId || !gameLogic.IsAreaFullyLoaded(item.mAreaId)) {
      continue;
    }
    const rstl::ncrc_ptr< const CAreaGameLogicMP1 > area = gameLogic.GetAreaGameLogic(item.mAreaId);
    if (!area || area->GetOcclusionState() == NGameAreaMP1::kOS_Occluded) {
      continue;
    }
    if (gameLogic.GetObjectById(item.mActorId) != nullptr &&
        ((notCold && item.mThermalCold) || (notHot && item.mThermalHot))) {
      item.mThermalHot = item.mThermalCold = false;
      continue;
    }
    if (notCold) {
      for (int i = 0; i < 8; ++i) {
        if (item.mFires[i].mGen.get() != nullptr) {
          gameLogic.AddParticleGen(*item.mFires[i].mGen, 0.f);
        }
      }
      if (gameLogic.GetThermalFlag() != 0 && item.mAshGen.get() != nullptr) {
        gameLogic.AddParticleGen(*item.mAshGen, 0.f);
      }
      if (item.mFirePopGen.get() != nullptr) {
        gameLogic.AddParticleGen(*item.mFirePopGen, 0.f);
      }
      if (item.mElectricGen.get() != nullptr) {
        gameLogic.AddParticleGen(*item.mElectricGen, 0.f);
      }
    }
    if (notHot) {
      for (const rstl::auto_ptr< CElementGen >& gen : item.mIceGens) {
        gameLogic.AddParticleGen(*gen, 0.f);
      }
      if (item.mIcePopGen.get() != nullptr) {
        gameLogic.AddParticleGen(*item.mIcePopGen, 0.f);
      }
    }
    if (notCold) {
      item.mThermalHot = item.mThermalCold = false;
    }
  }
}

void CActorModelParticlesMP1::Render(const CStateManager& mgr, const CActorMP1& actor) const {
  const TItemIterator it = FindSystem(actor.GetUniqueId());
  if (it == mItems.end()) {
    return;
  }
  const CItem& item = *it;
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  if (item.mAreaId != kInvalidAreaUniqueId) {
    if (!gameLogic.IsAreaFullyLoaded(item.mAreaId)) {
      return;
    }
    const rstl::ncrc_ptr< const CAreaGameLogicMP1 > area = gameLogic.GetAreaGameLogic(item.mAreaId);
    if (!area || area->GetOcclusionState() == NGameAreaMP1::kOS_Occluded) {
      return;
    }
  }
  const bool notCold = gameLogic.GetThermalFlag() != 1;
  const bool notHot = gameLogic.GetThermalFlag() != 0;
  if (notCold) {
    for (int i = 0; i < 8; ++i) {
      if (item.mFires[i].mGen.get() != nullptr) {
        NParticleUtilsMP1::render_particle(mgr, *gameLogic.RenderCommandState(), *item.mFires[i].mGen, 1.f);
      }
    }
    if (gameLogic.GetThermalFlag() != 0 && item.mAshGen.get() != nullptr) {
      NParticleUtilsMP1::render_particle(mgr, *gameLogic.RenderCommandState(), *item.mAshGen, 1.f);
    }
    if (item.mFirePopGen.get() != nullptr) {
      NParticleUtilsMP1::render_particle(mgr, *gameLogic.RenderCommandState(), *item.mFirePopGen, 1.f);
    }
    if (item.mElectricGen.get() != nullptr) {
      NParticleUtilsMP1::render_particle(mgr, *gameLogic.RenderCommandState(), *item.mElectricGen, 1.f);
    }
    item.mThermalCold = true;
  }
  if (notHot) {
    for (const rstl::auto_ptr< CElementGen >& gen : item.mIceGens) {
      NParticleUtilsMP1::render_particle(mgr, *gameLogic.RenderCommandState(), *gen, 1.f);
    }
    if (item.mRainSplashGen.get() != nullptr && actor.HasModelData()) {
      item.mRainSplashGen->Render(mgr, actor.GetTransform());
    }
    if (item.mIcePopGen.get() != nullptr) {
      NParticleUtilsMP1::render_particle(mgr, *gameLogic.RenderCommandState(), *item.mIcePopGen, 1.f);
    }
    item.mThermalHot = true;
  }
}

void CActorModelParticlesMP1::LockAshy(CActorMP1& actor) {
  const CObjectId& sound = IsMediumOrLarge(actor) ? NMP1AudioSounds::SFXeff_x_ash_00_oneshot
                                                  : NMP1AudioSounds::SFXeff_x_ash_01_oneshot;
  NMP1AudioUtils::CSfxManager::AddEmitter(sound, *actor.GetOwnerGOC(), actor.GetTransform(),
                                          CVector3f::skZeroVector, true, false, 0x7f, 0);
}

void CActorModelParticlesMP1::UnlockAshy(CActorMP1&) {}

void CActorModelParticlesMP1::SetElectricColor(CActorMP1& actor, const CColor4i& color) {
  const TItemIterator it = FindSystem(actor.GetUniqueId());
  if (it != mItems.end()) {
    it->mElectricColor = color;
  }
}

const CColor4i& CActorModelParticlesMP1::GetElectricColor(const CActorMP1& actor) const {
  const TItemIterator it = FindSystem(actor.GetUniqueId());
  return it != mItems.end() ? it->mElectricColor : skWhite;
}

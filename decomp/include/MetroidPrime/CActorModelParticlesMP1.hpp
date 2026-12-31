#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Graphics/ISkinnedModelSurfaceDataMPT.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CParticleElectric.hpp"
#include "MetroidPrime/CRainSplashGenMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/list.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CActorMP1;
class CElectricDescription;
class CGenDescription;
class CStateManager;
class CStateManagerGameLogicMP1;

namespace NModelSurfaceDataMPT {
enum EGenerationState : int;
} // namespace NModelSurfaceDataMPT

// The fire, ice, electricity, ash and rain on actors.
class CActorModelParticlesMP1 {
public:
  enum ESystemTypes {
    kST_OnFire,
    kST_Ice,
    kST_Ash,
    kST_FirePop,
    kST_Electric,
    kST_IcePop,
    kST_Light,

    kST_Count
  };

  // What one kind of effect needs. Remastered always has it.
  struct CSystem {
    explicit CSystem(const char* name);

    void Update();
    void Unlock();
    void Lock();
    void DelRef();
    void AddRef();

    int mRefCount;
    bool mLoaded;
  };
  CHECK_SIZEOF(CSystem, 0x8);

  // One actor's.
  class CItem {
  public:
    CItem(const CActorMP1& actor, CActorModelParticlesMP1& parent);
    ~CItem();

    bool Update(float dt, CStateManager& mgr);
    void PreRender(CStateManagerGameLogicMP1& gameLogic);
    void GeneratePoints(CActorMP1& actor);
    void UseType(ESystemTypes type);
    void DontUseType(ESystemTypes type);
    inline TUniqueId GetActorId() const { return mActorId; } // the name is a guess

  private:
    struct SFire {
      inline SFire() : mSeed(0) {}

      rstl::auto_ptr< CElementGen > mGen;
      uint mSeed;
      SModelSurfaceDataMPT mPlace; // where on the model it burns
    };
    CHECK_SIZEOF(SFire, 0x98);

    bool UpdateFire(float dt, CActorMP1* actor, CStateManager& mgr);
    bool UpdateAsh(float dt, const CActorMP1* actor, CStateManager& mgr);
    bool UpdateIce(float dt, const CActorMP1* actor, CStateManager& mgr);
    bool UpdateFirePop(float dt, const CActorMP1* actor, CStateManager& mgr);
    bool UpdateElectric(float dt, const CActorMP1* actor, CStateManager& mgr);
    bool UpdateRainSplash(float dt, const CActorMP1* actor, CStateManager& mgr);
    bool UpdateLight(float dt, const CActorMP1* actor, CStateManager& mgr);
    bool UpdateIcePop(float dt, const CActorMP1* actor, CStateManager& mgr);

    TUniqueId mActorId;
    TAreaId mAreaId;
    rstl::reserved_vector< SFire, 8 > mFires;
    float mFireDelayTimer;
    bool mOnFire;
    CAudioHandle mSfx;
    rstl::auto_ptr< CElementGen > mAshGen;
    int mAshPointIterator;
    int mAshMaxParticles;
    uint mAshSeed;
    rstl::reserved_vector< rstl::auto_ptr< CElementGen >, 4 > mIceGens;
    int mIcePointIterator; // -1: no more ice
    uint mIceSeed;
    rstl::auto_ptr< CElementGen > mFirePopGen;
    rstl::auto_ptr< CParticleElectric > mElectricGen;
    int mElectricPointIterator;
    uint mElectricSeed;
    CColor4i mElectricColor;
    rstl::auto_ptr< CRainSplashGenMP1 > mRainSplashGen;
    rstl::auto_ptr< CElementGen > mLightGen;
    rstl::auto_ptr< CElementGen > mIcePopGen;
    CVector3f mParticleOffsetScale;
    CTransform4f mTransform;
    CActorModelParticlesMP1* mParent;
    mutable bool mThermalCold : 1;
    mutable bool mThermalHot : 1;
    float mRemTime; // after the actor is gone
    uchar mLockDeps;

    friend class CActorModelParticlesMP1;
    friend struct SActorModelParticlesLayout;
  };
  CHECK_SIZEOF(CItem, 0x608);

  typedef rstl::list< CItem >::iterator TItemIterator;

  CActorModelParticlesMP1();
  ~CActorModelParticlesMP1();

  void Initialize(CStateManager& mgr);
  void Update(float dt, CStateManager& mgr);
  void PreRender(CStateManager& mgr);
  void AddStragglersToRenderer(const CStateManager& mgr) const;
  void Render(const CStateManager& mgr, const CActorMP1& actor) const;
  void StartIce(CActorMP1& actor);
  void StartElectric(CActorMP1& actor);
  void StopElectric(CActorMP1& actor);
  void SetElectricColor(CActorMP1& actor, const CColor4i& color);
  const CColor4i& GetElectricColor(const CActorMP1& actor) const;
  void LightDudeOnFire(CActorMP1& actor);
  void StopFire(CActorMP1& actor);
  void LockAshy(CActorMP1& actor);
  void UnlockAshy(CActorMP1& actor);
  void StartAsh(CActorMP1& actor);
  void DoFirePop(CActorMP1& actor);
  void DoIcePop(CActorMP1& actor);
  void StartRainSplashes(CActorMP1& actor, CStateManager& mgr, int maxSplashes, int genRate, float minZ);
  void StopRainSplashes(CActorMP1& actor);
  bool IsDudeOnFire(const CActorMP1& actor) const;

  inline rstl::list< CItem >& Items() { return mItems; } // the name is a guess

private:
  TItemIterator FindSystem(TUniqueId uid);
  TItemIterator FindSystem(TUniqueId uid) const;
  TItemIterator FindOrCreateSystem(CActorMP1& actor);
  void InitializeSystemTypes();
  void UpdateSystemTypes();
  void AddTypeRef(ESystemTypes type);
  void DelTypeRef(ESystemTypes type);
  CElementGen* MakeFireGen(CStateManager& mgr, const CActorMP1* actor);
  CElementGen* MakeAshGen(CStateManager& mgr, const CActorMP1* actor);
  CElementGen* MakeIceGen(CActorMP1& actor, uint seed);
  CElementGen* MakeFirePopGen(CStateManager& mgr, const CActorMP1* actor);
  CElementGen* MakeIcePopGen(CStateManager& mgr, const CActorMP1* actor);
  CElementGen* MakeLightGen(CStateManager& mgr, const CActorMP1* actor);
  CParticleElectric* MakeElectricGen(CStateManager& mgr, const CActorMP1* actor);
  rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT > SurfaceData(CActorMP1& actor);
  void RequestSurfaceDataForActor(CActorMP1& actor, NModelSurfaceDataMPT::EGenerationState state);

  NEffectUtils::SExternalDataHelper mExternalData;
  rstl::list< CItem > mItems;
  TToken< CGenDescription > mFireDesc;
  TToken< CGenDescription > mAshDesc;
  TToken< CGenDescription > mIceBreakDesc;
  TToken< CGenDescription > mFirePopDesc;
  TToken< CGenDescription > mIcePopDesc;
  TToken< CElectricDescription > mElectricDesc;
  TToken< CGenDescription > mLightDesc;
  rstl::reserved_vector< CSystem, kST_Count > mSystems;
  uchar mLoadingDeps;
  uchar mJustLoadedDeps;
  uchar mLoadedDeps;

  friend struct SActorModelParticlesLayout;
};
CHECK_SIZEOF(CActorModelParticlesMP1, 0x110);

struct SActorModelParticlesLayout {
  CHECK_OFFSETOF(CActorModelParticlesMP1, mItems, 0x38);
  CHECK_OFFSETOF(CActorModelParticlesMP1, mFireDesc, 0x60);
  CHECK_OFFSETOF(CActorModelParticlesMP1, mSystems, 0xd0);
  CHECK_OFFSETOF(CActorModelParticlesMP1::CItem, mSfx, 0x4d8);
  CHECK_OFFSETOF(CActorModelParticlesMP1::CItem, mIceGens, 0x500);
  CHECK_OFFSETOF(CActorModelParticlesMP1::CItem, mRainSplashGen, 0x580);
  CHECK_OFFSETOF(CActorModelParticlesMP1::CItem, mParent, 0x5f0);
};

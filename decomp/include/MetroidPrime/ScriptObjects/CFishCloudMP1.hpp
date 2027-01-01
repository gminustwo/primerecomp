#pragma once
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox;
class CAnimResMPT;
class CChar;
class CModelFlagsMPT;
class CModelSceneNodeProxyMP1;
class CRandom16;
class CSkinnedModelSceneNodeProxyMP1;

class CFishCloudMP1 : public CActorMP1 {
public:
  class CModifierSource {
    TUniqueId mSource;
    float mRadius;
    float mPriority;
    bool mIsRepulsor;
    bool mIsSwirl;

  public:
    CModifierSource(const TUniqueId& source, bool repulsor, bool swirl, float radius,
                    float priority);

    void SetAffectPriority(float priority) { mPriority = priority; }
    void SetAffectRadius(float radius) { mRadius = radius; }
    float GetAffectPriority() const { return mPriority; }
    float GetAffectRadius() const { return mRadius; }
    bool IsRepulsor() const { return mIsRepulsor; }
    bool IsSwirl() const { return mIsSwirl; }
    const TUniqueId& GetSource() const { return mSource; }
    bool operator<(const CModifierSource& other) const;
  };
  class CBoid {
    friend class CFishCloudMP1;
    CVector3f mPos;
    CVector3f mVel;
    CVector3f mFacing; // follows the velocity; these are new, the names are guesses
    float mScale;
    float mMaxSpeed;
    float mBurstSpeed;
    float mSpeed;
    float mBurstTimer;
    float mAnimPhase;
    CBoid* mNext;
    bool mActive;
    bool mVisible; // in the last frame

  public:
    CBoid(const CVector3f& pos, const CVector3f& vel, float scale, float speed);

    CVector3f& Translation() { return mPos; }
    const CVector3f& GetTranslation() const { return mPos; }
  };
  typedef rstl::vector< CModifierSource > TModifierSourceVector;
  typedef rstl::vector< CBoid* > TBoidPtrVector;
  typedef rstl::vector< CBoid > TBoidVector;

  CFishCloudMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CVector3f& scale,
                const CTransform4f& xf, const CActorParametersMP1& actorParams,
                const CModelDataMP1& modelData, const CAnimResMPT& animation, int numBoids,
                float speed, float speedVariation, float separationRadius, float cohesionMagnitude,
                float alignmentWeight, float separationMagnitude, float weaponRepelMagnitude,
                float playerRepelMagnitude, float containmentMagnitude, float scatterVel,
                float maxScatterAngle, float weaponRepelDampingSpeed, float playerRepelDampingSpeed,
                float containmentRadius, int updateShift, const CColor4f& color, bool killable,
                float weaponKillRadius, CObjectId deathParticle, CObjectId deathSfx,
                bool repelFromThreats, bool limitTurns, const SLdrMinMaxDouble& turnSpeed,
                bool slowTurns, float slowTurnSpeed, const SLdrMinMaxDouble& turnAngle, bool bursts,
                float burstDamping, const SLdrMinMaxDouble& burstTime, float burstAngle, bool swim,
                float swimPivot, float swimAngle, float swimDistance);
  ~CFishCloudMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void Render(const CStateManager& mgr) const override;
  void CalculateRenderBounds() override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;

  bool AddRepulsor(TUniqueId source, bool swirl, float radius, float priority);
  bool AddAttractor(TUniqueId source, bool swirl, float radius, float priority);
  void RemoveRepulsor(TUniqueId source);
  void RemoveAttractor(TUniqueId source);
  rstl::ncrc_ptr< CChar > BuildAnimBoid(CStateManager& mgr, IMP1EntityBaseGOC& owner,
                                        const CAnimResMPT& animation);
  CAABox GetBoundingBox() const;
  void ReserveAnimatedBoidRenderProxies(int count);
  void CreateBoidRenderProxyFromCChar(CStateManager& mgr, const CChar& chr, int index);
  CSkinnedModelSceneNodeProxyMP1* CreateAnimatedBoidRenderProxy(const CObjectId& requester,
                                                                const CObjectId& model,
                                                                const CTransform4f& xf,
                                                                const rstl::string& name);
  void ReserveStaticBoidRenderProxies(int count);
  void CreateBoidRenderProxyFromStaticModel(CStateManager& mgr, const CModelDataMP1& modelData,
                                            int index);
  CModelSceneNodeProxyMP1* CreateStaticBoidRenderProxy(const CObjectId& requester,
                                                       const CObjectId& model,
                                                       const CTransform4f& xf,
                                                       const rstl::string& name);
  void InitAnimBoids(const CStateManager& mgr);
  CAABox GetUntransformedBoundingBox() const;
  bool PointInBox(const CAABox& aabb, const CVector3f& point) const;
  CPlane FindClosestPlane(const CAABox& aabb, const CVector3f& point) const;
  CPlane FindFurthestPlane(const CAABox& aabb, const CVector3f& point) const;
  void PlaceBoid(CStateManager& mgr, CBoid& boid, const CAABox& aabb);
  void CreatePartitionList();
  void UpdateParticles(float dt);
  void UpdatePartitionList();
  void OldBuildBoidNearList(const CVector3f& pos, float radius,
                            rstl::reserved_vector< CBoid*, 25 >& nearList);
  void BuildBoidNearList(const CVector3f& pos, float radius,
                         rstl::reserved_vector< CBoid*, 25 >& nearList);
  void ApplySeparation(CBoid& boid, const rstl::reserved_vector< CBoid*, 25 >& nearList);
  void ApplyCohesion(CBoid& boid, const rstl::reserved_vector< CBoid*, 25 >& nearList);
  void ApplyAlignment(CBoid& boid, const rstl::reserved_vector< CBoid*, 25 >& nearList);
  void ApplyWander(CStateManager& mgr, CBoid& boid);
  void ApplyRotation(CBoid& boid, float magnitude, const CVector3f& point, float radius,
                     bool clockwise);
  void ApplyRepulsion(CBoid& boid, const CVector3f& point, float radius, float magnitude);
  void ApplyAttraction(CBoid& boid, const CVector3f& point, float radius, float magnitude);
  void ApplyContainment(CBoid& boid, const CAABox& aabb);
  void UpdateAnimationForAnimBoid(float dt, CRandom16& random, CChar* chr);
  void RenderBoid(const CStateManager& mgr, int idx, const CBoid& boid, bool thermalHot,
                  const CModelFlagsMPT& flags, bool xray) const;
  void RenderParticles(const CStateManager& mgr) const;
  void QueueRenderStaticBoidThermalInstances(const CStateManager& mgr,
                                             const CModelFlagsMPT& flags) const;
  void KillBoid(CBoid& boid);
  void AddParticles(const CVector3f& pos);
  CBoid* GetListAt(const CVector3f& pos);
  void ApplyCohesion(CBoid& boid, const CVector3f& point, float radius, float magnitude);
  void ApplySeparation(CBoid& boid, const CVector3f& point, float radius, float magnitude);

private:
  NEffectUtils::SExternalDataHelper mParticleData;
  TBoidVector mBoids;
  TBoidPtrVector mBoidPartitionLists;
  TModifierSourceVector mModifierSources;
  int mThinkCounter;
  int mUpdateMask;
  CVector3f mScale;
  float mRandomMovementTimer;
  float mSpeed;
  float mOoSpeed;
  float mSpeedVariation; // this and most of what the GameCube game does not have: guesses
  int mNumBoids;
  float mSeparationRadius;
  float mCohesionMagnitude;
  float mAlignmentWeight;
  float mSeparationMagnitude;
  float mWeaponRepelMagnitude;
  float mPlayerRepelMagnitude;
  float mScatterVel;
  float mMaxScatterAngle;
  float mContainmentMagnitude;
  float mPlayerRepelDampingSpeed;
  float mWeaponRepelDampingSpeed;
  float mPlayerRepelDamping;
  float mWeaponRepelDamping;
  CColor4f mColor;
  float mWeaponKillRadius;
  float mContainmentRadius;
  rstl::reserved_vector< rstl::ncrc_ptr< CChar >, 4 > mModels;
  rstl::vector< rstl::ncrc_ptr< CSkinnedModelSceneNodeProxyMP1 > > mAnimatedProxies;
  rstl::vector< rstl::ncrc_ptr< CModelSceneNodeProxyMP1 > > mStaticProxies;
  rstl::optional_object< TLockedToken< CGenDescription > > mParticleDesc;
  rstl::auto_ptr< CElementGen > mParticleGen;
  rstl::optional_object< int > mAnimation; // the default one, for all fish
  CObjectId mDeathSfx;
  CVector3f mPartitionPitch;
  CVector3f mOoPartitionPitch;
  bool mRandomMovement : 1;
  bool mWorldSpace : 1;
  bool mEnableWeaponRepelDamping : 1;
  bool mValidModel : 1;
  bool mKillable : 1;
  bool mRepelFromThreats : 1;
  bool mEnablePlayerRepelDamping : 1;
  bool mUpdateWithoutPartitions : 1;
  bool mParticlesMoved : 1;
  bool mLimitTurns : 1;
  float mMinTurnSpeed;
  float mMaxTurnSpeed;
  bool mSlowTurns;
  float mTurnSpeed;
  float mFullSpeedCos;
  float mSlowTurnCos;
  float mOoTurnCosRange;
  bool mBursts;
  float mBurstDamping;
  float mMinBurstTime;
  float mMaxBurstTime;
  float mBurstAngle;
  bool mSwim; // models without animation: they turn to and fro around a point
  float mSwimPivot;
  float mSwimAngle;
  float mOoSwimDistance;

  friend struct SFishCloudMP1Layout;
};
CHECK_SIZEOF(CFishCloudMP1, 0x400);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SFishCloudMP1Layout {
  CHECK_SIZEOF(CFishCloudMP1::CModifierSource, 0x10);
  CHECK_SIZEOF(CFishCloudMP1::CBoid, 0x50);
  CHECK_OFFSETOF(CFishCloudMP1, mParticleData, 0x1e8);
  CHECK_OFFSETOF(CFishCloudMP1, mBoids, 0x220);
  CHECK_OFFSETOF(CFishCloudMP1, mScale, 0x258);
  CHECK_OFFSETOF(CFishCloudMP1, mSpeedVariation, 0x270);
  CHECK_OFFSETOF(CFishCloudMP1, mColor, 0x2ac);
  CHECK_OFFSETOF(CFishCloudMP1, mAnimatedProxies, 0x310);
  CHECK_OFFSETOF(CFishCloudMP1, mStaticProxies, 0x320);
  CHECK_OFFSETOF(CFishCloudMP1, mParticleGen, 0x350);
  CHECK_OFFSETOF(CFishCloudMP1, mDeathSfx, 0x368);
  CHECK_OFFSETOF(CFishCloudMP1, mMinTurnSpeed, 0x394);
  CHECK_OFFSETOF(CFishCloudMP1, mOoSwimDistance, 0x3d0);
};
#pragma clang diagnostic pop

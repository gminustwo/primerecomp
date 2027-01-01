#pragma once

#include "Collision/CCollisionTriangle.hpp"
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimScriptNotify;
class CMarkerGridMP1;
class CRandom16;
class CWallCrawlerSurfaceIteratorMP1;
struct CAdvancementDeltas;

// Many small creatures at once.
class CWallCrawlerSwarmMP1 : public CActorMP1 {
public:
  enum EWallCrawlerType : int { kWCT_Parasite, kWCT_Scarab, kWCT_Crab };

  class CBoid {
    friend class CWallCrawlerSwarmMP1;

  public:
    CBoid(const CTransform4f& xf, uint index);

    inline bool GetActive() const { return mActive; }
    inline CVector3f GetTranslation() const { return mTransform.GetTranslation(); }
    inline const CTransform4f& GetTransform() const { return mTransform; }

  private:
    CTransform4f mTransform;
    CVector3f mVelocity;
    TUniqueId mTargetWaypoint;
    CColor4f mAmbientLighting;
    CBoid* mNext;
    float mTimeToDie;
    float mTimeToExplode;
    rstl::optional_object< CCollisionTriangle > mSurface;
    float mHealth;
    uint mFramesNotOnSurface : 8;
    uint mIndex : 10;
    uint mRemainingLaunchNotOnSurfaceFrames : 8;
    float mTurnSpeed; // new, the name is a guess
    bool mActive : 1;
    bool mInFrustum : 1;
    bool mLaunched : 1;
    bool mScarabExplodeTimerEnabled : 1;
    bool mNearPlayer : 1;

    friend struct SWallCrawlerSwarmMP1Layout;
  };
  struct SSurfaceInfo { // the fields' names are guesses
    CCollisionTriangle mTriangle;
    CPlane mPlane;
  };
  class CRepulsorMP1 {
    friend class CWallCrawlerSwarmMP1;
    CVector3f mCenter;
    float mMagnitude;

  public:
    CRepulsorMP1(CVector3f center, float magnitude) : mCenter(center), mMagnitude(magnitude) {}
  };
  typedef rstl::vector< rstl::ncrc_ptr< CSkinnedModelSceneNodeProxyMP1 > > TProxies;

  CWallCrawlerSwarmMP1(CStateManager& mgr, const CEntityInfoMP1& info,
                       const CVector3f& boundingBoxExtent, const CTransform4f& xf,
                       EWallCrawlerType type, const CAnimResMPT& animRes,
                       const rstl::string& launchAnim, const rstl::string& attractAnim,
                       const CObjectId& particle, const CDamageInfoMP1& crabDamage,
                       float crabDamageCooldown, const CDamageInfoMP1& scarabExplodeDamage,
                       float boidRadius, float touchRadius, float playerTouchRadius,
                       float animPlaybackSpeed, int numBoids, int maxCreatedBoids,
                       float separationRadius, float cohesionMagnitude, float alignmentWeight,
                       float separationMagnitude, float moveToWaypointWeight,
                       float attractionMagnitude, float attractionRadius, float boidGenRate,
                       int maxLaunches, float scarabBoxMargin, float scarabScatterXYVelocity,
                       float scarabTimeToExplode, const CHealthInfoMP1& healthInfo,
                       const CDamageVulnerabilityMP1& damageVulnerability,
                       const CObjectId& launchSfx, const CObjectId& scatterSfx,
                       const CActorParametersMP1& actorParams, const CObjectId& locomotionSfx1,
                       const CDataEnumValue& locomotionEvent1, const CObjectId& locomotionSfx2,
                       const CDataEnumValue& locomotionEvent2, const CObjectId& locomotionSfx3,
                       const CDataEnumValue& locomotionEvent3);
  ~CWallCrawlerSwarmMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void AddToRenderer(const CFrustumPlanes& p1, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  bool CanRenderUnsorted(const CStateManager& mgr) const override;
  void CalculateRenderBounds() override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;
  CVector3f GetOrbitPosition(const CStateManager& mgr) const override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  float GetScanObjectIndicatorOffset(const CStateManager& mgr) const override;
  CVector3f GetTranslationForScanRange(const CStateManager& mgr) const override;

  rstl::ncrc_ptr< CChar > BuildAnimBoid(CStateManager& mgr, IMP1EntityBaseGOC& owner,
                                        const CAnimResMPT& animRes);
  void InitAnimBoids(const CStateManager& mgr);
  void ReserveBoidRenderProxies(int count);
  void ConnectScriptEventSignals(CStateManager& mgr);
  void AddDoorRepulsors(CStateManager& mgr);
  void CreateBoid(CStateManager& mgr, int index);
  TUniqueId GetWaypointForState(EScriptObjectState state, CStateManager& mgr);
  CCollisionTriangle FindBestCollisionInBox(CStateManager& mgr, const CVector3f& pos);
  CVector3f ProjectPointToPlane(const CVector3f& point, const CVector3f& planePoint,
                                const CVector3f& normal);
  void CreateBoidRenderProxies(CStateManager& mgr, const CChar& chr, int index);
  CSkinnedModelSceneNodeProxyMP1* CreateBoidRenderProxy(const CObjectId& requester,
                                                        const CObjectId& model,
                                                        const CTransform4f& xf,
                                                        const rstl::string& name);
  CAABox GetBoundingBox() const;
  CVector3f ProjectVectorToPlane(const CVector3f& point, const CVector3f& normal);
  bool PointOnSurface(const CCollisionTriangle& surface, const CVector3f& pos, const CPlane& plane);
  bool FindBestSurface(const CStateManager& mgr, CWallCrawlerSurfaceIteratorMP1& iterator,
                       const CVector3f& pos, float radius, CCollisionTriangle& triangle, CPlane& plane);
  bool FindBestSurface(const rstl::reserved_vector< SSurfaceInfo, 100 >& surfaces,
                       const CVector3f& pos, float radius, CCollisionTriangle& triangle, CPlane& plane);
  void UpdateBoid(CStateManager& mgr, CWallCrawlerSurfaceIteratorMP1& iterator,
                  const rstl::reserved_vector< SSurfaceInfo, 100 >& surfaces,
                  float dt, CBoid& boid);
  void Explode(CBoid& boid, CStateManager& mgr);
  void BuildBoidNearList(const CBoid& boid, float radius,
                         rstl::reserved_vector< CBoid*, 50 >& nearList);
  void ApplySeparation(CBoid& boid, const CVector3f& pos, float radius,
                       float magnitude, CVector3f& ahead);
  void ApplySeparation(CBoid& boid,
                       const rstl::reserved_vector< CBoid*, 50 >& nearList,
                       CVector3f& ahead);
  void MoveToWayPoint(CBoid& boid, CStateManager& mgr, CVector3f& ahead);
  void ApplyCohesion(CBoid& boid,
                     const rstl::reserved_vector< CBoid*, 50 >& nearList,
                     CVector3f& ahead);
  void ApplyAlignment(CBoid& boid,
                      const rstl::reserved_vector< CBoid*, 50 >& nearList,
                      CVector3f& ahead);
  void ApplyAttraction(CBoid& boid, const CVector3f& pos, float radius,
                       float magnitude, CVector3f& ahead);
  void UpdateParticles(float dt);
  int GetLockOnIndex(const CStateManager& mgr) const;
  void UpdatePartition(CStateManager& mgr);
  CAABox BoxForPosition(int x, int y, int z, float margin) const;
  CAdvancementDeltas UpdateAnimationForAnimBoid(float dt, bool playSounds, CRandom16& random,
                                                CChar* chr);
  void KillBoid(CBoid& boid, CStateManager& mgr, float deathRattleChance,
                float deadChance, bool effect);
  void MoveBoid(CBoid& boid, CVector3f offset, float dt);
  void LaunchParasiteBoid(CBoid& boid, const CVector3f& target);
  void LaunchScarabBoid(CBoid& boid, CStateManager& mgr);
  CBoid* GetListAt(const CVector3f& pos);
  void RenderBoid(const CStateManager& mgr, CBoid* boid, bool thermalHot,
                  const CModelFlagsMPT& flags,
                  const TProxies* proxies, bool xray) const;
  void RenderParticles(const CStateManager& mgr) const;
  void ApplyCohesion(CBoid& boid, const CVector3f& pos, float radius,
                     float magnitude, CVector3f& ahead);
  void ApplyContainment(CBoid& boid,
                        const rstl::reserved_vector< CBoid*, 50 >& nearList,
                        CVector3f& ahead);
  void ApplyRadiusDamage(CVector3f pos, const CDamageInfoMP1& info, CStateManager& mgr);
  void SetProximityFuses(const CVector3f& pos, float radius, float minTime, float maxTime);
  void AddParticle(const CTransform4f& xf);
  void FreezeCollision(const CMarkerGridMP1& grid, float duration);
  int GetPartitionForPosition(const CVector3f& pos) const;
  CAABox GetBoxForPartition(int partition) const;
  bool IsPartitionPlayingSound(int partition) const;
  CBoid* GetBoidClosestToPartitionCenter(int partition) const;
  int FindPartitionWithClosestHeadBoid(const CVector3f& pos) const;
  void PlayLocomotionSound(CStateManager& mgr, const CObjectId& sfx);
  int FindBestPartitionForLocomotionSound(CStateManager& mgr);
  static void OnScriptEvent(void* data, const CAnimScriptNotify& notify);

  // The names are the GameCube game's.
  inline const CVector3f& GetLastKilledOffset() const { return mLastKilledOffset; }
  inline int GetCurrentLockOnId() const { return mLockOnIdx; }
  inline int GetBoidCount() const { return mBoids.size(); }
  inline bool GetLockOnLocationValid(int id) const {
    return id >= 0 && id < mBoids.size() && mBoids[id].GetActive();
  }
  inline CVector3f GetLockOnLocation(int id) const {
    return mBoids[id].GetTransform().GetTranslation();
  }

private:
  NEffectUtils::SExternalDataHelper mParticleData;
  CAABox mAabox;     // of the creatures, for Touch
  CAABox mPartition; // new: the whole area as the last Think found it, the lists divide it
  int mThinkCounter;
  float mOccludedTimer;
  rstl::vector< CBoid > mBoids;
  CVector3f mBoundingBoxExtent;
  mutable CVector3f mLastOrbitPosition;
  CVector3f mLastKilledOffset;
  float mSeparationRadius;
  float mCohesionMagnitude;
  float mAlignmentWeight;
  float mSeparationMagnitude;
  float mMoveToWaypointWeight;
  float mAttractionMagnitude;
  float mAttractionRadius;
  float mScarabScatterXYVelocity;
  float mScarabTimeToExplode;
  float mAnimPlaybackSpeed;
  float mWaypointGoalRadius;
  rstl::reserved_vector< CBoid*, 1000 > mPartitionedBoidLists; // 10 on each axis, 5 on the GameCube
  CBoid* mOutlierBoidList;
  float mBoidGenRate;
  float mBoidGenCooldownTimer;
  float mCrabDamageCooldownTimer;
  float mCrabDamageCooldown;
  float mBoidRadius;
  float mTouchRadius;
  float mScarabBoxMargin;
  float mPlayerTouchRadius;
  CDamageInfoMP1 mCrabDamage;
  CDamageInfoMP1 mScarabExplodeDamage;
  CHealthInfoMP1 mHealthInfo;
  CDamageVulnerabilityMP1 mDamageVulnerability;
  int mLockOnIdx;
  rstl::vector< CRepulsorMP1 > mDoorRepulsors;
  rstl::optional_object< TLockedToken< CGenDescription > > mParticleDesc;
  rstl::auto_ptr< CElementGen > mParticleGen;
  int mNumBoids;
  int mMaxCreatedBoids;
  int mCreatedBoids;
  int mMaxLaunches;
  EWallCrawlerType mFlavor;
  CObjectId mLaunchSfx;
  CObjectId mScatterSfx;
  // From here on new in Remastered, the names are guesses.
  rstl::optional_object< int > mDefaultAnim;
  rstl::optional_object< int > mLaunchAnim;
  rstl::optional_object< int > mAttractAnim;
  rstl::pair< CObjectId, CObjectId > mInfra;
  rstl::pair< CObjectId, CObjectId > mXRay;
  CAnimResMPT mAnimRes;
  IMP1EntityBaseGOC* mOwnerGOC;
  rstl::vector< rstl::ncrc_ptr< CChar > > mAnimBoids; // 4 crawl, 4 are attracted, then launched and frozen
  TProxies mProxies;                                  // one for each creature
  TProxies mXRayProxies;
  TProxies mInfraProxies;
  bool mEnableLighting : 1;
  bool mUseSoftwareLight : 1;
  bool mModelAssetDirty : 1;
  int mCrawlingBoids;
  bool mUpdateRenderState;
  rstl::reserved_vector< TUniqueId, 1000 > mPartitionEmitters; // for the sounds, one for each list
  bool mPlaySounds; // of the character that is being animated
  CObjectId mLocomotionSfx1;
  CDataEnumValue mLocomotionEvent1;
  CObjectId mLocomotionSfx2;
  CDataEnumValue mLocomotionEvent2;
  CObjectId mLocomotionSfx3;
  CDataEnumValue mLocomotionEvent3;

  friend struct SWallCrawlerSwarmMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SWallCrawlerSwarmMP1Layout {
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1::CBoid, mSurface, 0x60);
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1::CBoid, mTurnSpeed, 0xa4);
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1, mAabox, 0x220);
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1, mBoids, 0x258);
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1, mLastKilledOffset, 0x280);
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1, mOutlierBoidList, 0x2200);
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1, mCrabDamage, 0x2228);
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1, mLockOnIdx, 0x22fc);
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1, mParticleGen, 0x2330);
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1, mFlavor, 0x2350);
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1, mDefaultAnim, 0x2374);
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1, mInfra, 0x238c);
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1, mAnimRes, 0x23d0);
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1, mAnimBoids, 0x2440);
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1, mCrawlingBoids, 0x2484);
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1, mPartitionEmitters, 0x248c);
  CHECK_OFFSETOF(CWallCrawlerSwarmMP1, mLocomotionSfx1, 0x3434);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CWallCrawlerSwarmMP1::CBoid, 0xb0);
CHECK_SIZEOF(CWallCrawlerSwarmMP1::SSurfaceInfo, 0x48);
CHECK_SIZEOF(CWallCrawlerSwarmMP1, 0x3480);

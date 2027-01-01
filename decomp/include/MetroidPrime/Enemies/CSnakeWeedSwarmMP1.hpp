#pragma once

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CActorParametersMP1;
class CAnimResMPT;
class CModelFlagsMPT;
class CRandom16;
class IMP1EntityBaseGOC;

// Snake weed: grows over the ground of its box, and hides from shots and bombs.
class CSnakeWeedSwarmMP1 : public CActorMP1 {
public:
  enum ESnakeWeedBoidState { kSWBS_Raised, kSWBS_Raising, kSWBS_Lowered, kSWBS_Lowering };
  enum EBoidPlacement { kBP_None, kBP_Ready, kBP_Invalid, kBP_Placed };

  class CBoid {
  public:
    CBoid(const CVector3f& pos, float depth, float speed, float scale);
    void SetBoidState(ESnakeWeedBoidState state);
    ESnakeWeedBoidState GetBoidState() const;
    const CVector3f& GetLocation() const;
    float GetTimeOut() const;
    void SetTimeOut(float time);
    float GetDepth() const;
    void SetDepth(float depth);
    float GetSpeed() const;
    void SetSpeed(float speed);
    float GetSize() const;

  private:
    CVector3f mPos;
    ESnakeWeedBoidState mState;
    float mTimeOut;
    float mDepth;
    float mSpeed;
    float x1c_;
    float mScale;
  };
  CHECK_SIZEOF(CBoid, 0x24);

  CSnakeWeedSwarmMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CVector3f& pos, const CVector3f& scale,
                     const CAnimResMPT& animRes, const CActorParametersMP1& actor, float spacing, float height,
                     float variance, float weaponDamageRadius, float maxPlayerDistance, float loweredTime,
                     float loweredTimeVariation, float maxDepth, float speed, float speedVariation, float slopeAngle,
                     float scaleMin, float scaleMax, float distanceBelowGround, const CDamageInfoMP1& damage, float f,
                     CObjectId sound1, CObjectId sound2, CObjectId sound3, CObjectId id1, int i, CObjectId id2,
                     float g);
  ~CSnakeWeedSwarmMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void CalculateRenderBounds() override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;

  rstl::ncrc_ptr< CChar > BuildAnimBoid(CStateManager& mgr, IMP1EntityBaseGOC& owner, const CAnimResMPT& animRes);
  void InitAnimBoids(const CStateManager& mgr);
  void ReserveBoidRenderProxies(int count);
  void CreateBoidRenderProxies(CStateManager& mgr, const CChar& chr, int index);
  CSkinnedModelSceneNodeProxyMP1* CreateBoidRenderProxy(const CObjectId& requester, const CObjectId& model,
                                                        const CTransform4f& xf, const rstl::string& name);
  CAABox GetBoundingBox() const;
  void UpdateTouchBounds();
  void CreateSwarm(CStateManager& mgr);
  void FloodFill(CStateManager& mgr, int count);
  void UpdateAnimationForAnimBoid(float dt, CRandom16& random, CChar* chr);
  void AddContinuousParticles(const CVector3f& pos);
  void AddRetreatParticles(const CVector3f& pos);
  void ScareSnakeWeeds(CStateManager& mgr, const CVector3f& pos, float radius);
  void ApplyRadiusDamage(CVector3f pos, const CDamageInfoMP1& info, CStateManager& mgr);
  void RenderBoid(const CStateManager& mgr, int index, const CBoid& boid) const;
  void QueueRenderBoidThermalInstances(const CStateManager& mgr, const CModelFlagsMPT& flags) const;
  int GetGridWidth();
  int GetGridDepth();
  CVector2i GetGridPosition(CVector3f pos);
  void PushBackPoint(CVector3f pos);
  bool PlaceSnakeWeedAtPoint(const CVector3f& point, CStateManager& mgr);
  float GetXVariance(const CVector3f& pos);
  float GetYVariance(const CVector3f& pos);

  inline float GetWeaponDamageRadius() const { return mWeaponDamageRadius; }

private:
  typedef rstl::vector< rstl::ncrc_ptr< CSkinnedModelSceneNodeProxyMP1 > > TProxies;

  NEffectUtils::SExternalDataHelper mParticleData;
  CVector3f mScale;
  float mBoidSpacing;
  float mHeight;
  float mVariance;
  float mWeaponDamageRadius;
  float mMaxPlayerDistance;
  float mLoweredTime;
  float mLoweredTimeVariation;
  float mMaxDepth;
  float mSpeed;
  float mSpeedVariation;
  float mCosSlopeAngle;
  float mScaleMin;
  float mScaleMax;
  float mDistanceBelowGround;
  uint x264_;
  rstl::vector< CBoid > mBoids;
  bool mHasGround : 1;
  bool mPlayerTouching : 1;
  CAABox mTouchBounds;
  CDamageInfoMP1 mDamageInfo;
  rstl::reserved_vector< rstl::ncrc_ptr< CChar >, 4 > mAnimBoids;
  TProxies mProxies; // one for each boid
  TProxies mXRayProxies;
  rstl::optional_object< int > mDefaultAnim;
  rstl::pair< CObjectId, CObjectId > mInfra;
  rstl::pair< CObjectId, CObjectId > mXRay;
  rstl::single_ptr< rstl::vector< CVector3f > > mBoidPositions; // where it may grow next
  rstl::single_ptr< rstl::vector< EBoidPlacement > > mBoidPlacement;
  CObjectId mSfx1;
  CObjectId mSfx2;
  CObjectId mSfx3;
  CAudioHandle mSfxHandle;
  rstl::auto_ptr< TLockedToken< CGenDescription > > mParticleGenDesc1;
  rstl::auto_ptr< TLockedToken< CGenDescription > > mParticleGenDesc2;
  rstl::auto_ptr< CElementGen > mParticleGen1; // when one goes down or comes up
  rstl::auto_ptr< CElementGen > mParticleGen2; // all the time
  int mParticleCount;
  float x404_;
  float mParticleTimer;
  char x40c_[0x34];

  friend struct SSnakeWeedSwarmMP1Layout;
};
CHECK_SIZEOF(CSnakeWeedSwarmMP1, 0x440);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SSnakeWeedSwarmMP1Layout {
  CHECK_OFFSETOF(CSnakeWeedSwarmMP1, mScale, 0x220);
  CHECK_OFFSETOF(CSnakeWeedSwarmMP1, mTouchBounds, 0x27c);
  CHECK_OFFSETOF(CSnakeWeedSwarmMP1, mAnimBoids, 0x2c8);
  CHECK_OFFSETOF(CSnakeWeedSwarmMP1, mDefaultAnim, 0x330);
  CHECK_OFFSETOF(CSnakeWeedSwarmMP1, mSfxHandle, 0x3b8);
  CHECK_OFFSETOF(CSnakeWeedSwarmMP1, mParticleCount, 0x400);
};
#pragma clang diagnostic pop

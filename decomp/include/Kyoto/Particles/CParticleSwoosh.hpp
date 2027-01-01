#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/CDynamicRenderStatePool.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticlePooledArray.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CParticleDynamicRenderState;
class CSwooshDescription;
class IElement;
struct SSwooshParticleRenderData;

// One place that a swoosh goes through. In elements this is the particle. The names of the members are guesses.
struct SSwooshData {
  bool mActive;
  float mLeftRadius;
  float mRightRadius;
  CVector3f mTranslation;
  CVector3f mOffset;    // all nodes have the same
  CVector3f mUseOffset; // with the node's own
  CQuaternion mOrientation;
  CVector3f mScale;
  int mTime; // since it was made, in ticks
  CColor4f16 mColor;
  int mStartTime; // the next one's is one more
  CVector3f mVelocity;
};
CHECK_SIZEOF(SSwooshData, 0x68);

// The trail of a moving object, or a beam. The names of the members are guesses.
class CParticleSwoosh : public CParticleGen {
public:
  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(15), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  // maxNodes 0: as many as the description says.
  CParticleSwoosh(const rstl::ncrc_ptr< CSceneProxy >& scene, const TLockedToken< CSwooshDescription >& description,
                  const CParticleSystemParms& parms, int maxNodes);
  ~CParticleSwoosh() override;

  bool Update(double dt, NParticle::TUpdateFlags flags) override;
  bool ShouldRender() const override;
  bool HasAnyParticlesRecursive() const override;
  bool SystemHasLight() const override;
  bool GetSystemEnabled() const override;
  bool EnableSystem(bool enable) override;
  bool IsSystemDeletable() const override;
  void MPT_SetOrientation(const CTransform4f& xf) override;
  void MPT_SetTranslation(const CVector3f& translation) override;
  void MPT_SetGlobalOrientation(const CTransform4f& xf) override;
  void MPT_SetGlobalTranslation(const CVector3f& translation) override;
  void MPT_SetGlobalScale(const CVector3f& scale) override;
  void MPT_SetLocalScale(const CVector3f& scale) override;
  CTransform4f MPT_GetOrientation() const override;
  const CVector3f& MPT_GetTranslation() const override;
  CTransform4f MPT_GetGlobalOrientation() const override;
  const CVector3f& MPT_GetGlobalTranslation() const override;
  const CVector3f& MPT_GetGlobalScale() const override;
  void DestroyParticles(ERecursive recursive) override;
  NParticle::EBlendMode GetBlendMode() const override;
  void SetMaxLifetime(int ticks) override;
  double GetEmitterTimeSeconds() const override;
  CAABox GetTransformedSleepBounds() const override;
  void EnableSystemDueToSleepDistance(bool enable) override;

  void InitBounds(const CParticleSystemParms& parms);
  bool IsValid() const;
  float GetMaxSplineNodeOffset() const;
  void CreateNewParticle(NEvaluator::CVarContext& ctx);
  void InitialUpdate(NEvaluator::CVarContext& ctx);
  bool InternalUpdate(double dt, NEvaluator::CVarContext& ctx);
  int GetPredictedAliveCount(int& first) const;
  void UpdateExisting(NEvaluator::CVarContext& ctx);
  CParticleDynamicRenderState* AllocRenderState();
  void UpdateRenderState(NEvaluator::CVarContext& ctx);
  void CopyPerSwooshPointDataToSwooshRenderData(SSwooshParticleRenderData& data, NEvaluator::CVarContext& ctx);
  void SetExternalVelocity(const CVector3f& velocity);
  static int WrapSwooshIndex(int count, int index);
  int GetFirstAliveSegment() const;
  rstl::optional_object< int > GetPrevSwooshPointIndex(int index) const;
  rstl::optional_object< int > GetNextSwooshPointIndex(int index) const;
  void MPT_SetAllowGaps(bool allow);
  void MPT_SetSwooshTranslation(const CVector3f& translation, bool updateNode);
  void MPT_SetSwooshOrientation(const CTransform4f& xf, bool updateNode);

  void HACK_PreGenerate(int count);
  void HACK_EnableAgingForPreGeneratedNodes();
  void HACK_InitForElectric();
  bool HACK_EnableParticleSceneNodeProxyForElectric(bool enable);
  void HACK_ReInitForElectric();
  void HACK_FullUpdateForPreGenerated(double dt);
  void HACK_FullUpdateForElectric(double dt);
  void HACK_PartialUpdateForElectric();

  // The game inlines these; the names are guesses.
  inline SSwooshData& GetNode(int index) const { return mNodes.get()[index]; }
  inline int GetNodeIndex(const SSwooshData& node) const { return int(&node - mNodes.get()); }
  inline int GetNodeCount() const { return mNodes.size(); }
  inline TParticlePooledBuffer< SSwooshData >& Nodes() { return mNodes; }
  inline void ActivateNode(SSwooshData& node) {
    if (!node.mActive) {
      node.mActive = true;
      ++mAliveCount;
    }
  }
  inline void DeactivateNode(SSwooshData& node) {
    node.mActive = false;
    --mAliveCount;
  }
  inline int GetCurrentNode() const { return mCurrentNode; }
  inline void SetForceTick(bool force) { mForceTick = force; }
  inline int GetLastNode() const { return mLastNode; }
  static inline int GetTotalAliveCount() { return sSwooshAliveCount; }
  inline int GetAliveCount() const { return mAliveCount; }
  // Farther away than this it stops. 0: never.
  inline void SetSleepDistance(float distance) {
    const bool could = mCanSleep;
    mSleepDistanceSq = distance * distance;
    mCanSleep = mSleepDistanceSq > 0.f && !mNoGroupNode;
    if (could && !mCanSleep) {
      EnableSystemDueToSleepDistance(true);
    }
  }

private:
  static int sSwooshAliveCount;

  // The names of these are guesses, too.
  inline bool UsesOwnTransforms() const;
  inline bool DoNodesAge() const;
  inline void ApplyVelocityMod(const NEvaluator::CVarContext& ctx, const IElement* modifier, bool isLocal,
                               SSwooshData& node) const;
  inline void GetTextureSpan(const NEvaluator::CVarContext& ctx, int& span) const;
  inline int GetNodeVarCount() const;

  const CSwooshDescription* mSwooshDescription;
  int mLifetime;    // in ticks
  int mCurrentNode; // the newest one's
  TParticlePooledBuffer< SSwooshData > mNodes; // a ring
  TParticlePooledBuffer< float > mNodeVars;
  CVector3f mExternalVelocity;
  int mAliveCount;
  int mLastNode;
  int mTotalNodesCreated;
  int mMaxNodes;
  float mSleepDistanceSq;
  bool mNodesDontAge : 1;
  bool mForceTick : 1;
  bool mAllowGaps : 1;
  bool mCanSleep : 1;
  bool mAwake : 1;
  bool mIsForElectric : 1;
  bool mIsPreGenerating : 1;
  bool x188_7_ : 1;
  CAABoxOptional x190_;
  NParticle::CDynamicRenderStatePool mRenderStates;
};
CHECK_SIZEOF(CParticleSwoosh, 0x1e0);

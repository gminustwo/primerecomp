#pragma once
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "MetroidPrime/CEffectMP1.hpp"
#include "MetroidPrime/CMarkerGridMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CColor4f;
class CElementGen;
class CGenDescription;
class CSceneProxy;
class CTerrainSurfaceIterator;

// The ice that an ice missile combo leaves around where it hits.
class CIceImpactMP1 : public CEffectMP1 {
public:
  // A sphere that grows; where its surface meets something, ice appears.
  struct SImpactSphere {
    inline SImpactSphere(const CVector3f& pos, float maxRadius, float radiusStep, float radius, float previousRadius)
    : mPos(pos)
    , mMaxRadius(maxRadius)
    , mRadiusStep(radiusStep)
    , mRadius(radius)
    , mPreviousRadius(previousRadius) {}

    CVector3f mPos;
    float mMaxRadius;
    float mRadiusStep;
    float mRadius;
    float mPreviousRadius;
  };

  CIceImpactMP1(CStateManager& mgr, const CEntityInfoMP1& info, const TLockedToken< CGenDescription >& ground,
                const TLockedToken< CGenDescription >& wall, const TLockedToken< CGenDescription >& ceiling,
                const rstl::ncrc_ptr< CSceneProxy >& scene, const CTransform4f& xf, uint flags, const CVector3f& scale,
                const CColor4f& color);
  ~CIceImpactMP1() override;

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  void CalculateRenderBounds() override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;

  rstl::optional_object< SImpactSphere > GenerateNewSphere();
  bool GenerateParticlesAgainstActors(CStateManager& mgr, const CAABox& bounds, const CSphere& a, const CSphere& b);
  bool GenerateParticlesAgainstWorld(CStateManager& mgr, CTerrainSurfaceIterator& it, const CSphere& a,
                                     const CSphere& b);
  bool GenerateParticlesAgainstAABox(CStateManager& mgr, const CAABox& bounds, const CSphere& a, const CSphere& b);
  bool SubdivideAndGenerateParticles(CStateManager& mgr, const CVector3f& v1, const CVector3f& v2, const CVector3f& v3,
                                     const CSphere& a, const CSphere& b);

private:
  inline bool AreGeneratorsFull() const;

  NEffectUtils::SExternalDataHelper mWallData;
  NEffectUtils::SExternalDataHelper mCeilingData;
  rstl::single_ptr< CElementGen > mGroundGen;
  rstl::single_ptr< CElementGen > mWallGen;
  rstl::single_ptr< CElementGen > mCeilingGen;
  float mLifeTimer;
  float mLatestDamageTime;
  uint mSearchDirection;
  float mHalfBounds;
  float mParticleRemainder;
  CSphere mSphereGenRange;
  CMarkerGridMP1 mGrid;
  rstl::reserved_vector< SImpactSphere, 3 > mImpactSpheres;
  bool mFollowPlayerArea : 1;
  bool mHasRenderBounds : 1;

  friend struct SIceImpactMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SIceImpactMP1Layout {
  CHECK_OFFSETOF(CIceImpactMP1, mWallData, 0x220);
  CHECK_OFFSETOF(CIceImpactMP1, mGroundGen, 0x290);
  CHECK_OFFSETOF(CIceImpactMP1, mGrid, 0x2cc);
  CHECK_OFFSETOF(CIceImpactMP1, mImpactSpheres, 0x6f4);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CIceImpactMP1, 0x780);

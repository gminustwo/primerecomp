#pragma once

#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"

struct SLdrTargetWhiskersBehaviorData;

class CTargetWhiskersCameraBehavior : public CCameraBehavior {
public:
  CTargetWhiskersCameraBehavior(const SLdrTargetWhiskersBehaviorData& data);
  ~CTargetWhiskersCameraBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

  bool HasIntersection(CStateManager& mgr, const CVector2f& position, CAbsAngle angle,
                       CRelAngle turn, float distance) const;
  rstl::optional_object< CVector3f >
  GetAdjustedPositionForPositionAndTarget(const CStateManager& mgr, const CVector3f& position,
                                          TUniqueId target) const;

private:
  // The names of the fields and of what the game inlines are guesses.
  struct SWhisker {
    SWhisker(const CFixedLengthRay& ray, const NPhysicsCollision::SRayResult& result)
    : mRay(ray), mResult(result) {}

    // As far as nothing is in the way.
    float GetLength() const {
      return mResult.mDistance <= 0.f ? mRay.GetLength() : mResult.mDistance;
    }
    // The same for something this wide.
    CVector3f GetEnd(float radius) const {
      return mRay.GetDirection() *
                 (mResult.x0_ != 0 ? mResult.mDistance - radius : mRay.GetLength()) +
             mRay.GetStart();
    }

    CFixedLengthRay mRay;
    NPhysicsCollision::SRayResult mResult;
  };

  CRelAngle GetStep() const { return CRelAngle::FromDegrees(360.f / float(mWhiskers.size())); }
  void RecalculateWhiskerLength();
  rstl::optional_object< CVector3f > GetPositionForAngle(CAbsAngle angle) const;

  const SLdrTargetWhiskersBehaviorData& mData;
  rstl::vector< rstl::optional_object< SWhisker > > mWhiskers; // all around the target
  rstl::vector< float > mLengths;
  rstl::vector< CVector2f > mEnds; // seen from above
  int mNext;
  bool mComplete; // each whisker has been cast
  CIncludeExcludeCollisionFilter mFilter;
};
CHECK_SIZEOF(CTargetWhiskersCameraBehavior, 0x78);

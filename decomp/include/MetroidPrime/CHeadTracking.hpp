#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimationControllerProxy;
class CEntityGOC;
class CPASAnimParmData;
class CPoiObjectGOC;
class CStateManager;
struct SLdrHeadTrackingSetup;

// Turns a creature's head toward its target or toward something worth looking at. The names of the fields are guesses.
class CHeadTracking {
public:
  typedef TFunctorR< const bool, const CStateManager&, const TUniqueId > TAllowFunctor;

  struct SPoiObject {
    inline SPoiObject(TUniqueId id, float time) : mId(id), mTime(time) {}

    TUniqueId mId;
    float mTime; // how long it is still looked at, or ignored
  };

  CHeadTracking();
  virtual ~CHeadTracking();

  uint Init(const CEntityGOC& entity, CAnimationControllerProxy& animation, const CPASAnimParmData& parms,
            const SLdrHeadTrackingSetup& setup);
  void Reset();
  void Update(CStateManager& mgr, float dt, const CEntityGOC* target);
  void ConnectAllowHeadTracking(const TAllowFunctor& callback); // all of them have to agree

  bool AllowTurnToFaceTarget() const;
  void EnableHeadTracking();
  void DisableHeadTracking();
  void DisableHeadTrackingImmediately();
  void ResetHeadTracking();

  bool FindNewPOI(CStateManager& mgr);
  void IgnoreCurrentPOI(const CPoiObjectGOC* poi);
  rstl::optional_object< CTransform4f > GetHeadTransform() const;

  // The game inlines these; what they are for is not known.
  inline void SetXF5(bool value) { xf5_ = value; } // by an event of the animations
  inline void SetXF6(bool value) { xf6_ = value; } // by a script message

private:
  void UpdateEnableHeadTrackingState(CStateManager& mgr, float dt, const CEntityGOC* target);
  void UpdateHeadTrackingGridValues(CStateManager& mgr, float dt);
  const CEntityGOC* UpdatePoiHeadTracking(CStateManager& mgr, float dt);
  void EnableHeadTracking(bool enable);
  const CPoiObjectGOC* GetPoiGOC(const CStateManager& mgr, TUniqueId id) const;
  const CPoiObjectGOC* GetBestPoiToLookAt(const CStateManager& mgr);
  bool IsPointAcceptable(const CStateManager& mgr, const SPoiObject& poi) const;

  bool IsWithinLimits(const CVector3f& forward, const CVector3f& delta) const;
  bool IsIgnored(TUniqueId id) const;
  void ForgetTargetMotion();

  CAnimationControllerProxy* mAnimation;
  const SLdrHeadTrackingSetup* mSetup;
  rstl::vector< TAllowFunctor > mAllowCallbacks;
  rstl::reserved_vector< SPoiObject, 16 > mIgnoredPois;
  SPoiObject mCurrentPoi;
  float mPoiSearchTime; // until the next search
  TUniqueId mTargetId;
  float mStillTime; // how long the target hasn't moved
  float mLookAwayTime;
  rstl::optional_object< CVector3f > mLastTargetPosition;
  const CEntityGOC* mEntity;
  int mAnim;
  int mNode;
  CVector2f mGridParameters;
  bool mIsAtTarget;
  bool mIsNotPoi; // the point is raised by the setup's offset then
  bool mIsPlaying;
  bool mIsAllowed;
  bool mIsOutOfLimits;
  bool xf5_;
  bool xf6_;
};
CHECK_SIZEOF(CHeadTracking, 0xf8);

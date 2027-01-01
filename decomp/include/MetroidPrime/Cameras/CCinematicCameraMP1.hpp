#pragma once

#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class SConnectionTarget;

// The camera of the cutscenes, which flies from waypoint to waypoint. The names are the GameCube game's.
class CCinematicCameraMP1 : public CGameCameraMP1 {
public:
  // The names are guesses.
  enum EFlags {
    kF_LookAtPlayer = 0x1,
    kF_OutofPlayerEye = 0x2,
    kF_IntoPlayerEye = 0x4,
    kF_FinishSkip = 0x10,
    kF_DisableInput = 0x20,
    kF_BallLight = 0x40,
    kF_StopPlayer = 0x80,
    kF_StopAi = 0x100,
    kF_NoPlayerEye = 0x200
  };

  CCinematicCameraMP1(const CEntityInfoMP1& info, const CTransform4f& xf, float duration, float fovy, float nearz,
                      float farz, float fadeStart, float fadeDistance, float aspect, uint flags,
                      const TFunctorR< void, CStateManager& >& onThink, bool morphballShadow);
  ~CCinematicCameraMP1() override;

  void* TypesMatch(int type) const override;
  void ProcessInput(const CFinalInput& input, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Reset(const CTransform4f& xf, CStateManager& mgr) override;

  CVector3f GetInterpolatedSplinePoint(const rstl::vector< CVector3f >& points, int& index, float time) const;
  void SendArrivedMsg(TUniqueId reached, CStateManager& mgr) const;
  CQuaternion GetInterpolatedOrientation(const rstl::vector< CQuaternion >& orientations, float time) const;
  float GetInterpolatedVerticalFov(const rstl::vector< float >& fovs, float time) const;
  float GetMoveOutofIntoAlpha() const;
  void DeactivateSelf(CStateManager& mgr);
  void CalculateWaypoints(CStateManager& mgr);
  void WasDeactivated(CStateManager& mgr);
  rstl::single_ptr< ISlot > ConnectActivatedSignal(TFunctorR< void, CStateManager& > callback);
  int GetNumFollowWaypoints(CStateManager& mgr);
  void CacheNumFollowWaypoints(CStateManager& mgr);
  void GenerateMoveOutofIntoPoints(bool outof, CStateManager& mgr);
  bool PickRandomActiveConnection(const CActorMP1* actor, SConnectionTarget& target, CStateManager& mgr);
  void UpdateMoveOutofIntoPoints(bool outof, CStateManager& mgr);

  inline uint GetFlags() const { return mFlags; }
  inline float GetDuration() const { return mDuration; }

private:
  rstl::vector< CVector3f > mViewPoints;
  rstl::vector< CQuaternion > mViewOrientations;
  rstl::vector< TUniqueId > mViewPointArrivals;
  rstl::vector< CVector3f > mTargets;
  rstl::vector< TUniqueId > mTargetArrivals;
  rstl::vector< float > mViewFovs;
  float mDuration;
  float mCurTime;
  float mOriginalFov;
  int mPassedViewPoint;
  int mPassedTarget;
  CQuaternion mOriginalOrientation;
  TUniqueId mLookAtId;
  CVector3f mPlayerEye; // the actor below mLookAtId fades with the distance to it
  float mFadeStart;
  float mFadeDistance;
  uint mFlags;
  bool x330_0_ : 1;
  int mNumFollowWaypoints;
  TSignalR< void, CStateManager& > mActivated;
  TFunctorR< void, CStateManager& > mOnThink;

  friend struct SCinematicCameraMP1Layout;
};
CHECK_SIZEOF(CCinematicCameraMP1, 0x380);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SCinematicCameraMP1Layout {
  CHECK_OFFSETOF(CCinematicCameraMP1, mViewPoints, 0x290);
  CHECK_OFFSETOF(CCinematicCameraMP1, mDuration, 0x2f0);
  CHECK_OFFSETOF(CCinematicCameraMP1, mOriginalOrientation, 0x304);
  CHECK_OFFSETOF(CCinematicCameraMP1, mFlags, 0x32c);
  CHECK_OFFSETOF(CCinematicCameraMP1, mActivated, 0x338);
  CHECK_OFFSETOF(CCinematicCameraMP1, mOnThink, 0x360);
};
#pragma clang diagnostic pop

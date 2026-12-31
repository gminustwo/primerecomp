#pragma once

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CCameraColliderMP1.hpp"
#include "MetroidPrime/Cameras/CCameraSplineMP1.hpp"
#include "MetroidPrime/Cameras/CCameraSpringMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCollisionActorMP1;
class CCollisionContact;
class CCollisionInfoList;
class ICollisionFilter;
class CPlayerMP1;

namespace NBallCameraMP1 {
const ICollisionFilter& GetLineOfSightCollisionFilter();
} // namespace NBallCameraMP1

// From behind the ball into the visor. The names are the GameCube game's.
struct SBallToFirstCameraTransitionVarsMP1 {
  SBallToFirstCameraTransitionVarsMP1();

  CTransform4f mPlayerXf;
  CTransform4f mCamXf;
  CVector3f mLookPos;
  CVector3f mBehindPos;
  CVector3f x78_;
  CVector3f mPlayerPos;
  rstl::vector< CVector3f > mSplinePoints;
};
CHECK_SIZEOF(SBallToFirstCameraTransitionVarsMP1, 0xa0);
struct SFirstToBallCameraTransitionVarsMP1 {
  SFirstToBallCameraTransitionVarsMP1();
};

// Follows the morph ball. The names are the GameCube game's where it has the field.
class CBallCameraMP1 : public CGameCameraMP1 {
public:
  // As in the GameCube game.
  enum EBallCameraState {
    kBCS_Default,
    kBCS_One,
    kBCS_Chase,
    kBCS_Boost,
    kBCS_ToBall,
    kBCS_FromBall
  };
  enum EBallCameraBehaviour {
    kBCB_Default,
    kBCB_FreezeLookPosition,
    kBCB_HintBallToCam,
    kBCB_HintInitializePosition,
    kBCB_HintFixedPosition,
    kBCB_HintFixedTransform,
    kBCB_PathCameraDesiredPos,
    kBCB_PathCamera,
    kBCB_SpindleCamera
  };
  enum ESplineState { kBSS_Invalid, kBSS_Nav, kBSS_Arc };
  enum EUpdateUnableToMove { kUU_No, kUU_Yes }; // the values are a guess
  typedef rstl::vector< CCameraColliderMP1 > TColliders;
  typedef rstl::reserved_vector< TUniqueId, 1024 > TNearList;

  CBallCameraMP1(const CEntityInfoMP1& info, TUniqueId watched, const CTransform4f& xf, float fovy,
                 float nearz, float farz, float aspect);
  ~CBallCameraMP1() override;

  void* TypesMatch(int type) const override;
  void ProcessInput(const CFinalInput& input, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  void Reset(const CTransform4f& xf, CStateManager& mgr) override;

  void SetupColliders(TColliders& out, float xMag, float yMag, float radius, int count, float k, float max,
                      float startAngle);
  void TeleportColliders(TColliders& colliders, CVector3f pos);
  void ForceCollidersPosition(const CVector3f& pos, CStateManager& mgr);
  void TeleportLookAtStuff(CStateManager& mgr);
  void TeleportCamera(const CTransform4f& xf, CStateManager& mgr);
  void ResetToTweaks(CStateManager& mgr);
  void SetLookAtOffset(CVector3f offset);
  void SnapLookAtOffset();
  void BlendLookAtOffset(float dt);
  void SnapLookAtPositions(const CVector3f& pos);
  void UpdateCollidersDistances(TColliders& colliders, float xMag, float yMag, float startAngle);
  int CountObscuredColliders(const TColliders& colliders) const;
  CAABox CalculateCollidersBoundingBox(const TColliders& colliders, const CStateManager& mgr) const;
  CVector3f CalculateCollidersCentroid(const TColliders& colliders, int obscured) const;
  CVector3f ApplyColliders();
  void UpdateColliders(const CTransform4f& xf, TColliders& colliders, int& index, int count, float tolerance,
                       TNearList& nearList, float dt, CStateManager& mgr);
  CVector3f AvoidGeometryFull(const CTransform4f& xf, TNearList& nearList, float dt, CStateManager& mgr);
  CVector3f AvoidGeometry(const CTransform4f& xf, TNearList& nearList, float dt, CStateManager& mgr);

  void SetState(EBallCameraState state, CStateManager& mgr);
  // Whether the camera can fly from behind the ball into the visor; otherwise it cuts there.
  bool PrecalculateBallToFirstTransition(CStateManager& mgr);
  void UpdateUsingSpindleCamera(float dt, CStateManager& mgr);
  void UpdateUsingPathCamera(float dt, CStateManager& mgr);
  void UpdateFirstToBallTransition(float dt, CStateManager& mgr);
  bool ValidateBallToFirstTransition(CStateManager& mgr);
  // Whether something is in the way.
  bool UpdateBallToFirstTransition(float dt, CStateManager& mgr);
  bool ValidateAvoidanceSpline(CMaterialListMP1& material, CStateManager& mgr);
  void SetupAvoidPillarsStuff(CStateManager& mgr);
  void SetupAvoidLedgeStuff(CStateManager& mgr);
  CVector3f MoveCollisionActor(const CVector3f& pos, float dt, CStateManager& mgr, EUpdateUnableToMove update);
  void MovePhysicsObjectForCameraCollisionTest(CStateManager& mgr, CCollisionActorMP1& actor, const CVector3f& pos,
                                               float dt, EUpdateUnableToMove update);
  CVector3f TweenVelocity(const CVector3f& current, const CVector3f& wanted, float rate, float dt);
  CVector3f LimitVelocity(CVector3f current, CVector3f delta, float dt);
  void UpdateAngularSpeed(float dt);
  void CheckDoorStartedClosing(TUniqueId id);
  void CheckDoorFinishedClosing(TUniqueId id);
  bool ShouldShortCircuitThink(const CStateManager& mgr) const;
  CVector3f FindDesiredPosition(float distance, float elevation, CVector3f direction, CStateManager& mgr,
                                bool full);
  // Whether a door is close.
  bool ConstrainUpOffsetAndDistance(float& elevation, float& distance, float dt, CStateManager& mgr);
  CTransform4f FindDesiredTransform(CVector3f direction, CStateManager& mgr);
  void UpdateLookAtPosition(float dt, CStateManager& mgr);
  void UpdateObjectTooCloseId(CStateManager& mgr);
  CTransform4f LimitZRotation(const CTransform4f& from, const CTransform4f& to, float dt);
  CVector3f ConstrainYawAngle(const CPlayerMP1& player, float distance, float yawSpeed, float dt, CStateManager& mgr);
  void UpdateTransform(const CVector3f& lookDir, const CVector3f& pos, float dt, CStateManager& mgr);
  bool CheckAvoidanceConditions(CStateManager& mgr) const;
  void TakeDrasticAction(float dt, CStateManager& mgr);
  // How far a sphere gets on the way: false and no change when nothing stops it.
  bool ProjectSphereBetweenPositions(const CVector3f& from, const CVector3f& to, float radius, float& distance,
                                     const CStateManager& mgr) const;
  bool SpecialProjectSphereBetweenPositions(const CVector3f& from, const CVector3f& to, float radius, float& distance,
                                            const CStateManager& mgr);
  void CheckFailSafe(float dt, CStateManager& mgr);
  void UpdateUsingColliders(float dt, CStateManager& mgr);
  void UpdateUsingAvoidance(float dt, CStateManager& mgr);
  void UpdateUsingFixedCamera(float dt, CStateManager& mgr);
  CVector3f ConstrainFixedCamera(const CVector3f& direction, CStateManager& mgr) const;
  void UpdateUsingTransitions(float dt, CStateManager& mgr);
  void OverrideCameraInfo(CStateManager& mgr);
  void UpdatePlayerMovement(float dt, CStateManager& mgr);
  CVector3f AvoidGround(CVector3f pos, float dt);
  CVector3f CheckAgainstWaterPlane(CVector3f pos, CStateManager& mgr) const;
  CVector3f GetContactPoint(const CCollisionInfoList& infos, const CCollisionContact& contact,
                            const CVector3f& pos);
  static CVector3f GetBSplinePoint(const rstl::vector< CVector3f >& points, float time);

  static bool CheckDoorProximity(const CVector3f& pos, CStateManager& mgr);

  inline const CVector3f& GetLookPos() const { return mLookPos; }
  inline const CVector3f& GetLookPosAhead() const { return mLookPosAhead; }
  inline EBallCameraState GetState() const { return mState; }
  inline void SetClampVelTimer(float time) { mClampVelTimer = time; }
  inline void SetClampVelRange(float range) { mClampVelRange = range; }
  inline const CVector3f& GetFixedLookPos() const { return mFixedLookPos; }
  inline TUniqueId GetTooCloseActorId() const { return mTooCloseActorId; }
  inline float GetTooCloseActorDistance() const { return mTooCloseActorDistance; }
  inline EBallCameraBehaviour GetBehavior() const { return mBehavior; }
  inline bool IsFixedCameraConstrained() const { return x290_21_; } // guess

private:
  EBallCameraBehaviour mBehavior;
  bool x290_0_ : 1;
  bool mChaseAllowed : 1;
  bool mBoostAllowed : 1;
  bool mObscureAvoidance : 1;
  bool mVolumeCollider : 1;
  bool mClampAttitude : 1;
  bool mClampAzimuth : 1;
  bool mClearLOS : 1;
  bool mPrevClearLOS : 1;
  bool mAvoidGeometryFull : 1;
  bool mLookAtBall : 1;
  bool mForceProcessing : 1;
  bool mObtuseDirection : 1;
  bool mNoElevationInterp : 1;
  bool mDirectElevation : 1;
  bool mOverrideLookDir : 1;
  bool mNoElevationVelClamp : 1;
  bool mNoSpline : 1;
  bool x290_18_ : 1;
  bool mNearbyDoorClosed : 1;
  bool mNearbyDoorClosing : 1;
  bool x290_21_ : 1;
  float mCurMinDistance;
  float mTargetMinDistance;
  float mMaxDistance;
  float mBackwardsDistance;
  float mElevation;
  float mCurAnglePerSecond;
  float mTargetAnglePerSecond;
  float mAttitudeRange;
  float mAzimuthRange;
  CVector3f mLookAtOffset;
  CVector3f mLookPosAhead;
  CVector3f mFixedLookPos;
  CVector3f mLookPos;
  CTransform4f mNextLookXf;
  CCameraSpringMP1 mSpring;
  CCameraSpringMP1 mCentroidSpring;
  CCameraSpringMP1 mLookAtSpring;
  CCameraSpringMP1 mCentroidDistanceSpring;
  TColliders mSmallColliders;
  TColliders mMediumColliders;
  TColliders mLargeColliders;
  CVector3f mDampedPos;
  CVector3f mSmallCentroid;
  CVector3f mMediumCentroid;
  CVector3f mLargeCentroid;
  int mSmallObscuredCount;
  int mMediumObscuredCount;
  int mLargeObscuredCount;
  int mSmallColliderIndex;
  int mMediumColliderIndex;
  int mLargeColliderIndex;
  CVector3f mPrevBallPos;
  float mBallVelFlat;
  float mMaxBallVel;
  CVector3f mBallDelta;
  CVector3f mBallDeltaFlat;
  float mSpeedFactor;
  float mSpeedingTime;
  CVector3f mIdealLookVec;
  CVector3f mPredictedLookPos;
  int mAvoidGeomCycle;
  float mColliderMag;
  float mClearColliderThreshold;
  CAABox mCollidersBox;
  float mObscuredTime;
  CMaterialListMP1 mObscuringMaterial;
  float mUnobscureMag;
  CVector3f mSplineIntermediatePos;
  TUniqueId mObscuringObjectId;
  ESplineState mSplineState;
  bool mReevalSplineEnd : 1;
  float mSplineCtrl;
  float mSplineCtrlRange;
  CCameraSplineMP1 mSpline;
  CMaterialListMP1 mCollisionExcludeList;
  bool mBehindFloorOrWall : 1;
  float mElevInterpTimer;
  float mElevInterpStart;
  TUniqueId mTooCloseActorId;
  float mTooCloseActorDistance;
  bool mPendingFailsafe;
  float x4f8_;
  float x4fc_;
  float x500_;
  float x504_;
  float x508_;
  float x50c_;
  EBallCameraState mState;
  float mChaseElevation;
  float mChaseDistance;
  float mChaseAnglePerSecond;
  CVector3f mChaseLookAtOffset;
  CCameraSpringMP1 mChaseSpring;
  float mBoostElevation;
  float mBoostDistance;
  float mBoostAnglePerSecond;
  CVector3f mBoostLookAtOffset;
  CCameraSpringMP1 mBoostSpring;
  CVector3f mOverrideBallToCam;
  float mConservativeDoorCamDistance;
  TUniqueId mCollisionActorId;
  float mClampVelTimer;
  float mClampVelRange;
  int mShortMoveCount;
  rstl::single_ptr< SBallToFirstCameraTransitionVarsMP1 > mBallToFirst;
  rstl::single_ptr< SFirstToBallCameraTransitionVarsMP1 > mFirstToBall;
  // The offset to look at changes over some time.
  CVector3f mLookAtOffsetStart;
  CVector3f mLookAtOffsetEnd;
  float mLookAtOffsetTime;
  float x5bc_;
  uint x5c0_; // the camera manager's count at the last look-at update
  float x5c4_;

  friend struct SBallCameraMP1Layout;
};
CHECK_SIZEOF(CBallCameraMP1, 0x600);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SBallCameraMP1Layout {
  CHECK_OFFSETOF(CBallCameraMP1, mBehavior, 0x28c);
  CHECK_OFFSETOF(CBallCameraMP1, mCurMinDistance, 0x294);
  CHECK_OFFSETOF(CBallCameraMP1, mSmallColliders, 0x368);
  CHECK_OFFSETOF(CBallCameraMP1, mCollidersBox, 0x438);
  CHECK_OFFSETOF(CBallCameraMP1, mSpline, 0x488);
  CHECK_OFFSETOF(CBallCameraMP1, mTooCloseActorId, 0x4ec);
  CHECK_OFFSETOF(CBallCameraMP1, mState, 0x510);
  CHECK_OFFSETOF(CBallCameraMP1, mOverrideBallToCam, 0x56c);
  CHECK_OFFSETOF(CBallCameraMP1, mLookAtOffsetTime, 0x5b8);
};
#pragma clang diagnostic pop

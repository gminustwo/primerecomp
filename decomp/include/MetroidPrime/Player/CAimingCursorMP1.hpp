#pragma once

#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Player/CSharedAimingCursor.hpp"
#include "types.h"

class CFinalInput;
class CStateManager;

// Where the free aim points: on the screen, on a plane in front of the camera, and in the world.
class CAimingCursorMP1 {
public:
  CAimingCursorMP1(bool b, uint controller);

  CVector3f GetCursorOrbitPosition(const CStateManager& mgr) const;
  float GetCursorLockTimer() const;
  void SetCursorLockTimer(float time);
  void UpdateAlpha(const CFinalInput& input, float dt, const CStateManager& mgr);
  void UpdateValidity(const CFinalInput& input, float dt, const CStateManager& mgr);
  bool CheckZeroCursorPosition(const CStateManager& mgr) const;
  void Update(const CFinalInput& input, float dt, CStateManager& mgr);
  const CVector2f& GetCursor2D() const;
  const CVector2f& GetCursor2DInternalPosNormalizedOffset() const;
  const CVector3f& GetCursorOnPlane() const;
  const CVector3f& GetCursorOnPlaneScreenBounded() const;
  const CVector3f& GetCursorInWorld() const;
  const CVector3f& GetCursorInWorldForGun() const;
  TUniqueId GetCursorObjectId() const;
  int GetCursorObjectCount() const;
  bool GetCursorValid() const;
  float GetCursorAlpha() const;
  CVector3f GetCursorVelocity() const;
  float GetCursorVelocityMagnitude() const;
  CVector2f GetCursorVelocity2D() const;
  float GetCursorVelocity2DMagnitude() const;
  const CRayCastResultMP1& GetRaycastResult() const;
  // CSI is the game's word for the cinematics' text screens, it seems.
  void ShowCursorAfterCSI();
  void HideCursorForCSI();
  bool IsHiddenForCSI() const;
  static float GetCursorPlaneDistance();
  bool ShowOffScreen(const CStateManager& mgr) const;
  inline const CSharedAimingCursor& GetShared() const { return mShared; }

private:
  CVector2f mCursor2D;
  CVector2f mInternalPosNormalizedOffset;
  CVector3f mCursorOnPlane;
  CVector3f mCursorOnPlaneScreenBounded;
  CRayCastResultMP1 mRaycastResult;
  float mDistance;
  float mGunDistance;
  CVector3f mPlanePoint; // in the camera's space
  CVector3f mOrbitPosition;
  CVector3f mVelocity;
  float mVelocityMagnitude;
  CVector2f mVelocity2D;
  float mVelocity2DMagnitude;
  CVector3f mCursorInWorld;
  CVector3f mCursorInWorldForGun;
  float mGunAngle;
  TUniqueId mObjectId;
  uint mObjectCount;
  float mLockTimer;
  float mAlpha;
  bool mValid : 1;
  bool xc0_1_ : 1;
  float xc4_;
  float mHiddenFraction;
  int mHideCount;
  uint mController;
  CSharedAimingCursor mShared;
};
CHECK_SIZEOF(CAimingCursorMP1, 0x128);

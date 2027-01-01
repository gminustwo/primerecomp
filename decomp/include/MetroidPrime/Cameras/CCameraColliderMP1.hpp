#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CCameraSpringMP1.hpp"
#include "types.h"

// One of the points around the ball camera that feel for walls. The names are the GameCube game's.
class CCameraColliderMP1 {
public:
  CCameraColliderMP1(float radius, CVector3f position, const CCameraSpringMP1& spring, float scale);
  virtual ~CCameraColliderMP1();

  CVector3f Move(CVector3f position, float dt);

  inline float GetRadius() const { return mRadius; }
  inline const CVector3f& GetPosition() const { return mLastLocalPosition; }
  inline const CVector3f& GetDesiredPosition() const { return mLocalPosition; }
  inline const CVector3f& GetLookAtPosition() const { return mScaledWorldPosition; }
  inline const CVector3f& GetRealPosition() const { return mLastWorldPosition; }
  inline int GetOcclusionCount() const { return mOcclusionCount; }
  inline float GetScale() const { return mScale; }
  inline CCameraSpringMP1& Spring() { return mSpring; }
  inline void SetPosition(const CVector3f& position) { mLastLocalPosition = position; }
  inline void SetDesiredPosition(const CVector3f& position) { mLocalPosition = position; }
  inline void SetLookAtPosition(const CVector3f& position) { mScaledWorldPosition = position; }
  inline void SetRealPosition(const CVector3f& position) { mLastWorldPosition = position; }
  inline void SetOcclusionCount(int count) { mOcclusionCount = count; }
  inline void SetScale(float scale) { mScale = scale; }

private:
  float mRadius;
  CVector3f mLastLocalPosition;
  CVector3f mLocalPosition;
  CVector3f mScaledWorldPosition;
  CVector3f mLastWorldPosition;
  CCameraSpringMP1 mSpring;
  int mOcclusionCount;
  float mScale;
};
CHECK_SIZEOF(CCameraColliderMP1, 0x58);

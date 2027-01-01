#pragma once

#include "types.h"

#include "Kyoto/Math/CRelAngle.hpp"

class CAxisAngle;
class CMatrix3d;
class CMatrix3f;
class CQuaternion;
class CTransform4d;
class CTransform4f;
class CVector3d;
class CVector3f;

// Pitch turns around X, yaw around Y (up) and roll around Z (forward).
class CEulerAngles {
public:
  // Names are guesses. Pitch always comes first; what follows is roll last or yaw last.
  enum ERotationOrder { kRO_PitchYawRoll, kRO_PitchRollYaw };
  // Names are guesses. Yes: mirrors the angles where that keeps the pitch within a quarter turn.
  enum ENormalize { kN_No, kN_Yes };

  constexpr CEulerAngles(CRelAngle pitch, CRelAngle roll, CRelAngle yaw, ERotationOrder order)
  : mPitch(pitch), mRoll(roll), mYaw(yaw), mOrder(order) {}

  static CEulerAngles FromXYZ(CRelAngle x, CRelAngle y, CRelAngle z, ERotationOrder order);
  static CEulerAngles FromPitchRollYaw(CRelAngle pitch, CRelAngle roll, CRelAngle yaw,
                                       ERotationOrder order);
  static CEulerAngles FromAxisAngle(const CAxisAngle& axisAngle, ENormalize normalize);
  static CEulerAngles FromQuaternion(const CQuaternion& quat, ENormalize normalize);
  static CEulerAngles FromTransform4f(const CTransform4f& xf, ENormalize normalize);
  static CEulerAngles FromMatrix3f(const CMatrix3f& matrix, ENormalize normalize);
  static CRelAngle GetRoll_FromTransform4f(const CTransform4f& xf, ENormalize normalize);
  static CRelAngle GetPitch_FromTransform4f(const CTransform4f& xf, ENormalize normalize);
  static CRelAngle GetYaw_FromTransform4f(const CTransform4f& xf, ENormalize normalize);
  static CMatrix3f ToMatrix3f(const CEulerAngles& angles);
  static CMatrix3d ToMatrix3d(const CEulerAngles& angles);
  static CTransform4f ToTransform4f(const CEulerAngles& angles, const CVector3f& translation);
  static CTransform4d ToTransform4d(const CEulerAngles& angles, const CVector3d& translation);
  static CQuaternion ToQuaternion(const CEulerAngles& angles);
  static CAxisAngle ToAxisAngle(const CEulerAngles& angles);
  static CEulerAngles Lerp(const CEulerAngles& a, const CEulerAngles& b, float t);

  CEulerAngles& Normalize();
  CEulerAngles AsNormalized() const;
  void Clamp();
  void ClampToRange(float min, float max);
  CEulerAngles& operator+=(const CEulerAngles& other);
  CEulerAngles& operator-=(const CEulerAngles& other);

  CRelAngle GetPitch() const { return mPitch; }
  CRelAngle GetRoll() const { return mRoll; }
  CRelAngle GetYaw() const { return mYaw; }
  ERotationOrder GetOrder() const { return mOrder; }
  void SetPitch(CRelAngle pitch) { mPitch = pitch; }
  void SetYaw(CRelAngle yaw) { mYaw = yaw; }

  static const CEulerAngles skIdentity;
  static const float skEpsilon;

private:
  CRelAngle mPitch;
  CRelAngle mRoll;
  CRelAngle mYaw;
  ERotationOrder mOrder;
};
CHECK_SIZEOF(CEulerAngles, 0x10);

bool small_enough(const CEulerAngles& v, float epsilon);
bool close_enough(const CEulerAngles& a, const CEulerAngles& b, float epsilon);

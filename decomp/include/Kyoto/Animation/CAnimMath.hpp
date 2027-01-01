#pragma once

#include "types.h"

class CCoords;
class CMatrix3d;
class CQuaternion;
class CQuaternionD;
class CTransform4f;
class CVector3d;
class CVector3f;

// Errors of compressed animations, and turning a place in the world into one relative to another.
class CAnimMath {
public:
  // How far apart two values are; for a rotation, the distances of its axes added up, less a factor.
  static double CalcVecErrorD(const CVector3d& a, const CVector3d& b);
  static float CalcVecError(const CVector3f& a, const CVector3f& b);
  static double CalcRotErrorD_Vec(const CMatrix3d& a, const CMatrix3d& b);
  static double CalcRotErrorD_Vec(const CQuaternionD& a, const CQuaternionD& b);
  static float CalcRotError_Vec(const CQuaternion& a, const CQuaternion& b);
  static float CalcTransformError_Vec(const CTransform4f& a, const CTransform4f& b); // without the translation

  // What takes the parent to abs; the parent's own scale isn't handed on. False when the parent can't be inverted.
  static bool BuildRelTransformNoScalePropagation(CCoords& out, const CTransform4f& parent,
                                                  const CVector3f& parentScale, const CTransform4f& abs);
  // The shortest rotation from one direction to the other, both of length 1; false when there is none.
  static bool ShortestArc_SafePreNorm(CQuaternion& out, const CVector3f& from, const CVector3f& to);
};

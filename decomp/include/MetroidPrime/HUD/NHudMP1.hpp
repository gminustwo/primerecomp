#pragma once

#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"

namespace NHudMP1 {
// The values' names are those of the old game's EHudType.
enum EHud { kHT_Combat, kHT_Scan, kHT_XRay, kHT_Thermal, kHT_Ball };

inline CQuaternion InvertHudRotation(const CQuaternion& rotation) {
  return CQuaternion(rotation.GetScalar(), -rotation.GetVector());
}

// Turned around a point in front of the camera. The old game has it in CSamusHud.
inline CTransform4f BuildFinalCameraTransform(const CQuaternion& rotation, const CVector3f& pivot,
                                              const CVector3f& cameraPos) {
  CVector3f position = cameraPos - pivot;
  position = InvertHudRotation(rotation).Transform(position);
  position = pivot + position;
  return CTransform4f(InvertHudRotation(rotation).BuildTransform(), position);
}
} // namespace NHudMP1

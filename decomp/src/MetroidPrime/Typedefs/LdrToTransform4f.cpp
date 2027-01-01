#include "MetroidPrime/Typedefs/LdrToTransform4f.hpp"

#include "Kyoto/Math/CRelAngle.hpp"

namespace NScriptLoader {

CTransform4f LdrToTransform4f(const SLdrTransform& transform) {
  return CTransform4f::RotateZYXTranslate(
      CRelAngle::FromRadians(transform.mRotation.GetZ() * 0.017453292f),
      CRelAngle::FromRadians(transform.mRotation.GetY() * 0.017453292f),
      CRelAngle::FromRadians(transform.mRotation.GetX() * 0.017453292f), transform.mPosition);
}

CTransform4f ConvertEditorEulerToTransform4f(const CVector3f& degrees, const CVector3f& position) {
  return CTransform4f::RotateZYXTranslate(CRelAngle::FromRadians(degrees.GetZ() * 0.017453292f),
                                          CRelAngle::FromRadians(degrees.GetY() * 0.017453292f),
                                          CRelAngle::FromRadians(degrees.GetX() * 0.017453292f), position);
}

}

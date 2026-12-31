#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// An object's place in the level; the angles are in degrees.
struct SLdrTransform {
  CVector3f mPosition;
  CVector3f mRotation;
  CVector3f mScale;
};
CHECK_SIZEOF(SLdrTransform, 0x24);

namespace NScriptLoader {

CTransform4f LdrToTransform4f(const SLdrTransform& transform); // without the scale
CTransform4f ConvertEditorEulerToTransform4f(const CVector3f& degrees, const CVector3f& position);

}

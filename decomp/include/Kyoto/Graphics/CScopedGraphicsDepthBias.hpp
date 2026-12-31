#pragma once

#include "Kyoto/Math/CMatrix4f.hpp"
#include "types.h"

class CAABox;
class CGraphicsDeviceContext;
class CTransform4f;
class CVector2f;
class CVector3f;

// Draws things a bit nearer or farther than they are, for as long as it lives. The names of the fields are guesses.
class CScopedGraphicsDepthBias {
public:
  CScopedGraphicsDepthBias(CGraphicsDeviceContext& context, float bias);
  CScopedGraphicsDepthBias(CGraphicsDeviceContext& context, const CAABox& bounds, float bias);
  CScopedGraphicsDepthBias(CGraphicsDeviceContext& context, const CVector3f& position, float bias);
  ~CScopedGraphicsDepthBias();

  static float CalculateProjMatrixDepthBias(const CVector3f& position, float bias, const CTransform4f& view,
                                            const CMatrix4f& projection, const CVector2f& range);

private:
  void BindDepthBias(float bias);

  CGraphicsDeviceContext* mContext;
  CMatrix4f mProjection; // what was bound before
};
CHECK_SIZEOF(CScopedGraphicsDepthBias, 0x48);

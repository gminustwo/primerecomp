#include "Kyoto/Graphics/CScopedGraphicsDepthBias.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"

static const float skEpsilon = 1.1920929e-07f;

static inline CVector3f GetViewAxis(const CTransform4f& view) {
  return CVector3f(view.Get(0, 2), view.Get(1, 2), view.Get(2, 2));
}

static inline float GetViewDepth(const CTransform4f& view, const CVector3f& axis, const CVector3f& position) {
  const CVector3f offset(position.GetX() - view.Get(0, 3), position.GetY() - view.Get(1, 3),
                         position.GetZ() - view.Get(2, 3));
  return CMath::FastMax(CVector3f::Dot(axis, offset), skEpsilon);
}

static inline float GetNdcBias(const CMatrix4f& projection, float depth, float bias, const CVector2f& range) {
  const float from = CGraphicsMath::ComputeNdcDepthFromRetroDepth(projection, depth);
  const float to = CGraphicsMath::ComputeNdcDepthFromRetroDepth(projection, depth + bias);
  return (to - from) * (range.GetY() - range.GetX());
}

static inline float GetVisibleNdcBias(CGraphicsDeviceContext& context, float depth, float bias) {
  const CMatrix4f& projection = context.TransformCache().GetViewToClip();
  const CVector2f& range = *context.GetDepthRanges();
  return GetNdcBias(projection, CMath::FastMax(depth, CGraphicsMath::ExtractRetroViewNearDepth(projection)), bias,
                    range);
}

CScopedGraphicsDepthBias::CScopedGraphicsDepthBias(CGraphicsDeviceContext& context, float bias)
: mContext(&context), mProjection(context.TransformCache().GetViewToClip()) {
  BindDepthBias(bias);
}

void CScopedGraphicsDepthBias::BindDepthBias(float bias) {
  const CMatrix4f& m = mProjection;
  float scale = m.Get(2, 2) - bias;
  if (__builtin_fabsf(scale) < 1e-5f) {
    scale = scale < 0.f ? -skEpsilon : skEpsilon;
  }
  mContext->TransformCache().BindProjection(
      CMatrix4f(m.Get(0, 0), m.Get(0, 1), m.Get(0, 2), m.Get(0, 3), m.Get(1, 0), m.Get(1, 1), m.Get(1, 2), m.Get(1, 3),
                m.Get(2, 0), m.Get(2, 1), scale, m.Get(2, 3), m.Get(3, 0), m.Get(3, 1), m.Get(3, 2), m.Get(3, 3)));
}

CScopedGraphicsDepthBias::CScopedGraphicsDepthBias(CGraphicsDeviceContext& context, const CAABox& bounds, float bias)
: mContext(&context), mProjection(context.TransformCache().GetViewToClip()) {
  const CTransform4f& view = context.TransformCache().GetRetroViewToWorld();
  const CVector3f axis = GetViewAxis(view);
  BindDepthBias(GetVisibleNdcBias(context, GetViewDepth(view, axis, bounds.ClosestPointAlongVector(axis)), bias));
}

CScopedGraphicsDepthBias::CScopedGraphicsDepthBias(CGraphicsDeviceContext& context, const CVector3f& position,
                                                   float bias)
: mContext(&context), mProjection(context.TransformCache().GetViewToClip()) {
  const CTransform4f& view = context.TransformCache().GetRetroViewToWorld();
  BindDepthBias(GetVisibleNdcBias(context, GetViewDepth(view, GetViewAxis(view), position), bias));
}

CScopedGraphicsDepthBias::~CScopedGraphicsDepthBias() { mContext->TransformCache().BindProjection(mProjection); }

float CScopedGraphicsDepthBias::CalculateProjMatrixDepthBias(const CVector3f& position, float bias,
                                                             const CTransform4f& view, const CMatrix4f& projection,
                                                             const CVector2f& range) {
  return GetNdcBias(projection, GetViewDepth(view, GetViewAxis(view), position), bias, range);
}

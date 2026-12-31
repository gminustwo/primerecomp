#pragma once

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// Another camera, for as long as it lives. The name is a guess.
class CScopedCamera {
public:
  inline CScopedCamera(CGraphicsTransformCache& cache, const CMatrix4f& projection, const CVector3f& position,
                       const CVector3f& target)
  : mCache(cache), mProjection(cache.GetViewToClip()), mView(cache.GetRetroViewToWorld()) {
    cache.BindProjection(projection);
    cache.BindRetroViewToWorld(CTransform4f::LookAt(position, target, CVector3f::skUpVector, 1.9073486e-06f));
  }
  inline ~CScopedCamera() {
    mCache.BindProjection(mProjection);
    mCache.BindRetroViewToWorld(mView);
  }

private:
  CGraphicsTransformCache& mCache;
  CMatrix4f mProjection;
  CTransform4f mView;
};

// Which side of a triangle is the front, for as long as it lives. The names of both classes are guesses.
class CScopedFrontFace {
public:
  inline CScopedFrontFace(CGraphicsDeviceContext& context, EFrontFace face)
  : mContext(context), mPrevious(context.GetBoundState().GetFrontFace()) {
    Bind(face);
  }
  inline ~CScopedFrontFace() { Bind(mPrevious); }

private:
  inline void Bind(EFrontFace face) {
    CGraphicsState state;
    state.SetFrontFace(face);
    mContext.BindState(state);
  }

  CGraphicsDeviceContext& mContext;
  EFrontFace mPrevious;
};

class CScopedCullMode {
public:
  inline CScopedCullMode(CGraphicsDeviceContext& context, ECullMode mode)
  : mContext(context), mPrevious(context.GetBoundState().GetCullMode()) {
    Bind(mode);
  }
  inline ~CScopedCullMode() { Bind(mPrevious); }

private:
  inline void Bind(ECullMode mode) {
    CGraphicsState state;
    state.SetCullMode(mode);
    mContext.BindState(state);
  }

  CGraphicsDeviceContext& mContext;
  ECullMode mPrevious;
};

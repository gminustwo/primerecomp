#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"

#include "Kyoto/Graphics/CGraphicsMath.hpp"

SGraphicsTransformCache_POD::SGraphicsTransformCache_POD()
: mModelToClip(CMatrix4f::skIdentity)
, mModelToViewInverseTranspose(CTransform4f::skIdentity)
, mModelToView(CTransform4f::skIdentity)
, mModelToWorld(CTransform4f::skIdentity)
, mWorldToModel(CTransform4f::skIdentity)
, mWorldToView(CTransform4f::skIdentity)
, mBakedToView(CTransform4f::skIdentity)
, mViewToClip(CMatrix4f::skIdentity)
, mClipToView(CMatrix4f::skIdentity)
, mCustom0(CMatrix4f::skIdentity) {}

CGraphicsTransformCache::CGraphicsTransformCache()
: mRetroViewToWorld(CTransform4f::skIdentity)
, mViewToWorld(CTransform4f::skIdentity)
, mWorldToBaked(CTransform4f::skIdentity)
, mChanged(true) {}

CGraphicsTransformCache::~CGraphicsTransformCache() {}

CGraphicsTransformCache& CGraphicsTransformCache::operator=(const CGraphicsTransformCache& other) {
  mTransforms = other.mTransforms;
  mRetroViewToWorld = other.mRetroViewToWorld;
  mViewToWorld = other.mViewToWorld;
  mWorldToBaked = other.mWorldToBaked;
  mChanged = true;
  return *this;
}

void CGraphicsTransformCache::Reset() {
  mTransforms = SGraphicsTransformCache_POD();
  mChanged = true;
}

void CGraphicsTransformCache::BindRetroViewToWorld(const CTransform4f& viewToWorld) {
  mRetroViewToWorld = viewToWorld;
  CGraphicsMath::CreateNativeWorldToView(viewToWorld, mTransforms.mWorldToView);
  mViewToWorld = mTransforms.mWorldToView.GetInverse();
  UpdateModelViewTransforms();
  UpdateBakedToViewTransforms();
  mChanged = true;
}

void CGraphicsTransformCache::UpdateModelViewTransforms() {
  mTransforms.mModelToView = mTransforms.mWorldToView * mTransforms.mModelToWorld;
  mTransforms.mModelToViewInverseTranspose = mTransforms.mModelToView.GetInverseTranspose();
  UpdateSharedTransforms();
}

void CGraphicsTransformCache::UpdateBakedToViewTransforms() {
  mTransforms.mBakedToView = mTransforms.mWorldToView * mWorldToBaked;
}

void CGraphicsTransformCache::BindModelToWorld(const CTransform4f& modelToWorld) {
  if (mTransforms.mModelToWorld == modelToWorld) {
    return;
  }
  mTransforms.mModelToWorld = modelToWorld;
  mTransforms.mWorldToModel = modelToWorld.GetInverse();
  UpdateModelViewTransforms();
  mChanged = true;
}

void CGraphicsTransformCache::BindProjectionState(const SProjectionState& projection) {
  BindProjection(CGraphicsMath::BuildProjectionMatrix(projection));
}

void CGraphicsTransformCache::BindProjection(const CMatrix4f& viewToClip) {
  mTransforms.mViewToClip = viewToClip;
  mTransforms.mClipToView = viewToClip.Inverted();
  UpdateSharedTransforms();
  mChanged = true;
}

void CGraphicsTransformCache::BindWorldToBaked(const CTransform4f& worldToBaked) {
  if (mWorldToBaked == worldToBaked) {
    return;
  }
  mWorldToBaked = worldToBaked;
  UpdateBakedToViewTransforms();
  mChanged = true;
}

void CGraphicsTransformCache::UpdateSharedTransforms() {
  mTransforms.mModelToClip = mTransforms.mViewToClip * mTransforms.mModelToView;
}

void CGraphicsTransformCache::BindCustom0(const CMatrix4f& custom) {
  mTransforms.mCustom0 = custom;
  mChanged = true;
}

void CGraphicsTransformCache::CopyTransform(ECachedGraphicsTransform from, ECopyTransformDst) {
  switch (from) {
  case kCGT_ModelToWorld:
    mTransforms.mCustom0 = mTransforms.mModelToWorld;
    break;
  case kCGT_WorldToModel:
    mTransforms.mCustom0 = mTransforms.mWorldToModel;
    break;
  case kCGT_WorldToView:
    mTransforms.mCustom0 = mTransforms.mWorldToView;
    break;
  case kCGT_ViewToClip:
    mTransforms.mCustom0 = mTransforms.mViewToClip;
    break;
  case kCGT_ModelToView:
    mTransforms.mCustom0 = mTransforms.mModelToView;
    break;
  case kCGT_ModelToClip:
    mTransforms.mCustom0 = mTransforms.mModelToClip;
    break;
  case kCGT_ClipToView:
    mTransforms.mCustom0 = mTransforms.mClipToView;
    break;
  case kCGT_ModelToViewInverseTranspose:
    mTransforms.mCustom0 = mTransforms.mModelToViewInverseTranspose;
    break;
  case kCGT_Custom0:
    break;
  }
  mChanged = true;
}

CMatrix4f
CGraphicsTransformCache::GetCachedTransformAsMatrix(ECachedGraphicsTransform transform) const {
  switch (transform) {
  case kCGT_ModelToWorld:
    return mTransforms.mModelToWorld;
  case kCGT_WorldToModel:
    return mTransforms.mWorldToModel;
  case kCGT_WorldToView:
    return mTransforms.mWorldToView;
  case kCGT_ViewToClip:
    return mTransforms.mViewToClip;
  case kCGT_ModelToView:
    return mTransforms.mModelToView;
  case kCGT_ModelToClip:
    return mTransforms.mModelToClip;
  case kCGT_ClipToView:
    return mTransforms.mClipToView;
  case kCGT_ModelToViewInverseTranspose:
    return mTransforms.mModelToViewInverseTranspose;
  case kCGT_Custom0:
    return mTransforms.mCustom0;
  }
  return CMatrix4f::skIdentity;
}

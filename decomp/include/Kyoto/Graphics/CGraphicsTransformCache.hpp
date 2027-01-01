#pragma once

#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "types.h"

struct SProjectionState;

enum ECachedGraphicsTransform : int {
  kCGT_ModelToWorld,
  kCGT_WorldToModel,
  kCGT_WorldToView,
  kCGT_ViewToClip,
  kCGT_ModelToView,
  kCGT_ModelToClip,
  kCGT_ClipToView,
  kCGT_ModelToViewInverseTranspose,
  kCGT_Custom0
};
enum ECopyTransformDst : int { kCTD_Custom0 };

// What the shaders get.
struct SGraphicsTransformCache_POD {
  SGraphicsTransformCache_POD();

  CMatrix4f mModelToClip;
  CTransform4f mModelToViewInverseTranspose;
  CTransform4f mModelToView;
  CTransform4f mModelToWorld;
  CTransform4f mWorldToModel;
  CTransform4f mWorldToView;
  CTransform4f mBakedToView;
  CMatrix4f mViewToClip;
  CMatrix4f mClipToView;
  CMatrix4f mCustom0;
};
CHECK_SIZEOF(SGraphicsTransformCache_POD, 0x220);

// The transforms that shaders use, kept up to date as models, cameras and projections are bound.
class CGraphicsTransformCache {
public:
  CGraphicsTransformCache();
  ~CGraphicsTransformCache();

  CGraphicsTransformCache& operator=(const CGraphicsTransformCache& other);

  void Reset();

  // Retro's own view space, as opposed to the graphics hardware's.
  void BindRetroViewToWorld(const CTransform4f& viewToWorld);
  void BindModelToWorld(const CTransform4f& modelToWorld);
  void BindProjectionState(const SProjectionState& projection);
  void BindProjection(const CMatrix4f& viewToClip);
  void BindWorldToBaked(const CTransform4f& worldToBaked);
  void BindCustom0(const CMatrix4f& custom);
  void CopyTransform(ECachedGraphicsTransform from, ECopyTransformDst to);

  CMatrix4f GetCachedTransformAsMatrix(ECachedGraphicsTransform transform) const;

  inline const CTransform4f& GetWorldToView() const { return mTransforms.mWorldToView; } // the name is a guess
  inline const CMatrix4f& GetViewToClip() const { return mTransforms.mViewToClip; } // the name is a guess
  inline const CTransform4f& GetRetroViewToWorld() const { return mRetroViewToWorld; } // the name is a guess
  inline const CTransform4f& GetViewToWorld() const { return mViewToWorld; } // the name is a guess
  inline const CMatrix4f& GetClipToView() const { return mTransforms.mClipToView; } // the name is a guess

  // Has the shaders get them again.
  inline void MarkChanged() { mChanged = true; }

private:
  void UpdateModelViewTransforms();
  void UpdateBakedToViewTransforms();
  void UpdateSharedTransforms();


  SGraphicsTransformCache_POD mTransforms;
  CTransform4f mRetroViewToWorld;
  CTransform4f mViewToWorld;
  CTransform4f mWorldToBaked;
  bool mChanged;

  friend class CGraphicsDeviceContext_NVN;
};
CHECK_SIZEOF(CGraphicsTransformCache, 0x2b4);

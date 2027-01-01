#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Materials/SHeightfieldMaterialCreateData.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "types.h"

class CHeightfieldSceneNodeData;

class CHeightfieldSceneNodeCreateData : public CRenderSceneNodeCreateData {
public:
  CHeightfieldSceneNodeCreateData(const CRenderSceneNodeCreateData& data,
                                  const SHeightfieldMaterialCreateData& material);

  SHeightfieldMaterialCreateData mMaterial;
};
CHECK_SIZEOF(CHeightfieldSceneNodeCreateData, 0x70);

// Ground whose heights come from a texture. The names of the fields are those of its functions, or guesses.
class CHeightfieldSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  static CHeightfieldSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                           const CHeightfieldSceneNodeCreateData& data, bool active);
  CHeightfieldSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                             const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                             const rstl::ncrc_ptr< CHeightfieldSceneNodeData >& data, const CTransform4f& xf,
                             const SHeightfieldMaterialCreateData& material, bool active);
  ~CHeightfieldSceneNodeProxy() override;
  void PushTransferData() override;

  void SetMetersPerSample(float meters);
  void SetElevationMin(float elevation);
  void SetElevationRange(float range);
  void SetCameraFrustum(const CFrustumPlanes& frustum);
  void SetTransform(const CTransform4f& xf);
  CTransform4f GetTransform() const; // not the one that was set
  const CObjectId& GetResourceId() const;
  const CObjectId& GetRequesterId() const;
  void SetShouldDraw(bool draw);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

private:
  CFrustumPlanes mCameraFrustum;
  CTransform4f mHeightfieldTransform;
  float mMetersPerSample;
  float mElevationMin;
  float mElevationRange;
  CObjectId mResourceId;
  CObjectId mRequesterId;
  bool mShouldDraw;
};
CHECK_SIZEOF(CHeightfieldSceneNodeProxy, 0x1c8);

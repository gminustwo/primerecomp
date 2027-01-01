#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CFogVolumeSceneNodeData;
class CSceneProxy;
class CTransform4f;
class IObjectStore;

// What a volume of fog is built from. Only what others use so far; the names of the fields and values are guesses.
class CFogVolumeSceneNodeCreateData {
public:
  enum EVolumeFlags {
    kVF_TileX,
    kVF_TileY,
    kVF_TileZ,
    kVF_Unknown3,
    kVF_Unknown4,
    kVF_Fresnel,
    kVF_Last
  };
  typedef rstl::enum_bit_field< EVolumeFlags, uchar, kVF_Last > TVolumeFlags;

  CFogVolumeSceneNodeCreateData(const CRenderSceneNodeCreateData& base, IObjectStore* store, const CObjectId& model,
                                const CObjectId& area, const CColor4f& color, float colorIntensity,
                                const CMayaSpline& density, const CObjectId& texture, const CVector3f& textureScale,
                                const CVector3f& textureVelocity, float fresnelStart, float fresnelEnd,
                                TVolumeFlags flags);

  CRenderSceneNodeCreateData mBase;
  IObjectStore* mStore;
  CObjectId mModel;
  CObjectId mArea;
  CColor4f mColor;
  float mColorIntensity;
  CMayaSpline mDensity;
  CObjectId mTexture;
  CVector3f mTextureScale;
  CVector3f mTextureVelocity;
  float mFresnelStart; // cosines
  float mFresnelEnd;
  TVolumeFlags mFlags;
};
CHECK_SIZEOF(CFogVolumeSceneNodeCreateData, 0xb8);

// From one density curve to another.
struct SFogDensitySplineBlendParams {
  SFogDensitySplineBlendParams(const CMayaSpline& from, const CMayaSpline& to, float blend);

  CMayaSpline mFrom;
  CMayaSpline mTo;
  float mBlend;
};
CHECK_SIZEOF(SFogDensitySplineBlendParams, 0x78);

class CFogVolumeSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  CFogVolumeSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                           const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                           const rstl::ncrc_ptr< CFogVolumeSceneNodeData >& data, const CTransform4f& xf, bool active);
  ~CFogVolumeSceneNodeProxy() override;
  void PushTransferData() override;

  static CFogVolumeSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                         const CFogVolumeSceneNodeCreateData& data, const CTransform4f& xf,
                                         bool active);

  void SetFogColor(const CColor4f& color);
  void SetFogColorIntensity(float intensity);
  void DoDensitySplineBlend(const SFogDensitySplineBlendParams& params);
  inline const CColor4f& GetFogColor() const { return mFogColor; } // the name is a guess

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  CColor4f mFogColor;
  float mFogColorIntensity;
};

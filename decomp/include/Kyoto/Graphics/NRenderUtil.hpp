#pragma once

#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceData_ReservedUnsorted.hpp"
#include "Kyoto/Materials/CMaterialInstanceData_Single.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/initializer_list.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CMaterialInstanceData;
class CSceneRenderContext;
class CGraphicsDeviceContext;
class CGraphicsFrameBufferToken;
class CGraphicsTextureToken;
class CMatrix4f;
class CScalableRenderTargetTexture;
class CTransform4f;
class CVector2f;
class CVector2i;
enum ETextureFormat : int;

namespace NLightBuffer {
struct STextures;
}

namespace NVariableRateShading {
struct SData;
}

namespace NRenderUtil {

// Has everything drawn with other data as well, for as long as it lives. The names of the fields and values are guesses.
class CScopedContextOverride {
public:
  enum EOverrideMode {
    kOM_After,   // the data only counts where the context has none
    kOM_Before,  // the data comes first
    kOM_Replace, // only the data
  };

  CScopedContextOverride(CSceneRenderContext& context, const CMaterialInstanceData* data, EOverrideMode mode);
  CScopedContextOverride(CSceneRenderContext& context, std::initializer_list< const CMaterialInstanceData* > data,
                         EOverrideMode mode);
  CScopedContextOverride(CSceneRenderContext& context, const rstl::auto_ptr< CMaterialInstanceData >& data,
                         EOverrideMode mode); // keeps the data
  CScopedContextOverride(CSceneRenderContext& context, const CMaterialInstance* instance, EOverrideMode mode);
  ~CScopedContextOverride();

  const CMaterialInstance* GetInstance() const;

private:
  CSceneRenderContext& mContext;
  const CMaterialInstance* mPrevious;
  rstl::auto_ptr< CMaterialInstanceData > mOwned;
  CMaterialInstance mInstance;
};
CHECK_SIZEOF(CScopedContextOverride, 0x220);

// What is drawn when the materials have nothing for the context's data.
class CScopedContextFallback {
public:
  CScopedContextFallback(CSceneRenderContext& context, const CMaterialInstance* instance);
  ~CScopedContextFallback();

private:
  CSceneRenderContext& mContext;
  const CMaterialInstance* mPrevious;
};
CHECK_SIZEOF(CScopedContextFallback, 0x10);

// Has what is drawn read the light that the passes before gathered. The names of the fields are guesses.
class CScopedLightBufferContextOverride {
public:
  CScopedLightBufferContextOverride(CSceneRenderContext& context, const NLightBuffer::STextures& textures);
  ~CScopedLightBufferContextOverride();

  static rstl::single_ptr< CMaterialInstanceData > BuildMtrlInstance(const NLightBuffer::STextures& textures);

private:
  rstl::single_ptr< CMaterialInstanceData > mData;
  CScopedContextOverride mOverride;
};
CHECK_SIZEOF(CScopedLightBufferContextOverride, 0x228);

// A material's data together with one more piece, which this owns.
class CScopedMaterialInstanceOverride {
public:
  CScopedMaterialInstanceOverride(const CMaterialInstanceData* material, CMaterialData* data);
  ~CScopedMaterialInstanceOverride();

  CMaterialInstance& MergedMtrlInst();
  const CMaterialInstance& GetMergedMtrlInst() const;

private:
  CMaterialInstanceData_Single mData;
  CMaterialInstance mMerged;
};
CHECK_SIZEOF(CScopedMaterialInstanceOverride, 0x230);

// Has the shaders read copies of the picture so far and of its depth.
class CScopedFrameBufferCopyOverride {
public:
  CScopedFrameBufferCopyOverride(CSceneRenderContext& context, float unknown);
  ~CScopedFrameBufferCopyOverride();

  // One that isn't there leaves the last.
  void ChangeData(const CVector2i& size, const rstl::ncrc_ptr< CGraphicsTextureToken >& color,
                  const rstl::ncrc_ptr< CGraphicsTextureToken >& depth);

private:
  CMaterialTextureRawData mColor;
  CMaterialTextureRawData mDepth;
  CMaterialColorData mSize; // with the color's number of mipmaps
  CMaterialInstanceData_ReservedUnsorted mData;
  rstl::optional_object< CScopedContextOverride > mOverride;
};
CHECK_SIZEOF(CScopedFrameBufferCopyOverride, 0x360);

class CScopedFrameBufferBinding {
public:
  CScopedFrameBufferBinding(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& frameBuffer);
  ~CScopedFrameBufferBinding();

private:
  CGraphicsDeviceContext& mContext;
  CGraphicsFrameBufferToken* mPrevious;
};
CHECK_SIZEOF(CScopedFrameBufferBinding, 0x10);

class CScopedGraphicsStateOverride {
public:
  enum EBindMode { kBM_State, kBM_ExplicitState }; // the names are guesses

  CScopedGraphicsStateOverride(CGraphicsDeviceContext& context, const CGraphicsState& state, EBindMode mode);
  ~CScopedGraphicsStateOverride();

private:
  CGraphicsDeviceContext& mContext;
  CGraphicsState mPrevious;
};
CHECK_SIZEOF(CScopedGraphicsStateOverride, 0x120);

void SetBackCullState(CGraphicsDeviceContext& context);

// Copies of what isn't transparent, for the shaders of what is. The color's is made the first time it is needed.
class IOpaqueColorCopy {
public:
  virtual ~IOpaqueColorCopy() {}
};
// The names are guesses.
enum EOpaqueColorBufferCopyFlag { kOCF_Half, kOCF_Mips, kOCF_Count = 8 };
typedef rstl::enum_bit_field< EOpaqueColorBufferCopyFlag, uchar, kOCF_Count > TOpaqueColorBufferCopyFlags;

void copy_opaque_depth_buffer_for_context(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                          const CGraphicsFrameBufferToken& frameBuffer,
                                          NVariableRateShading::SData* shading, CScalableRenderTargetTexture& copy,
                                          CScopedFrameBufferCopyOverride* override);
void copy_opaque_color_buffer_for_context(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                          const CGraphicsFrameBufferToken& frameBuffer,
                                          rstl::single_ptr< IOpaqueColorCopy >& copy,
                                          NVariableRateShading::SData* shading, TOpaqueColorBufferCopyFlags flags,
                                          CScopedFrameBufferCopyOverride* override);
CGraphicsTextureToken* get_smallest_color_copy_mip(const IOpaqueColorCopy& copy);

ETextureFormat convert_hdr_content_format_to_texture_format(NRenderDebugDefaults::EHdrContentFormat format);

// Has the graphics processor clear a buffer of that size again and again.
void stall_gpu_for_time(CGraphicsDeviceContext& context, const CVector2i& size, uint milliseconds);

// From the depth buffer's values, which may use only a part of the range, back to the camera's space.
CMatrix4f BuildDepthAdjustedInverseProjectionMatrix(CGraphicsDeviceContext& context);

// What a shader needs to get the distance from the depth buffer.
CVector2f BuildZReconstructionParams(const CMatrix4f& inverseProjection);

float GetMaxAxisScale(const CTransform4f& xf);

} // namespace NRenderUtil

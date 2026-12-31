#pragma once

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CColorGradeData;
class CGraphicsDeviceContext;
class CGraphicsFrameBufferToken;
struct STonemapParams;

// Brings the picture's brightness to the screen's and grades its colors. The names of the fields are guesses.
class CRenderPass_Tonemap {
public:
  CRenderPass_Tonemap();
  ~CRenderPass_Tonemap();

  void Render(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
              const rstl::ncrc_ptr< CGraphicsTextureToken >& source, const STonemapParams& params,
              const CColorGradeData& colorGrade);
  void DisplayHeatmap(CGraphicsDeviceContext& context);

private:
  void BindMaterialData(CGraphicsDeviceContext& context, const STonemapParams& params,
                        const rstl::ncrc_ptr< CGraphicsTextureToken >& source);
  // False when there was no memory for it.
  bool BuildBlendedColorLut(CGraphicsDeviceContext& context, const CColorGradeData& colorGrade);

  rstl::single_ptr< CMaterialInstanceData > mMaterial;
  rstl::single_ptr< CMaterialInstanceData > mHeatmapMaterial;
  int* mFlags; // these are in the materials
  CColor4f* mExposureParams;
  CColor4f* mToeCurveParams;
  CColor4f* mMidLineParams;
  CColor4f* mShoulderCurveParams;
  CColor4f* mHeatmapParams0;
  CColor4f* mHeatmapParams1;
  CMaterialTextureRawData* mSource;
  rstl::single_ptr< CMaterialInstanceData > mBlendMaterial;
  rstl::ncrc_ptr< CGraphicsTextureToken > mBlendedLut;
};
CHECK_SIZEOF(CRenderPass_Tonemap, 0x68);

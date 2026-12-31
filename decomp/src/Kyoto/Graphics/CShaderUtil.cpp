#include "Kyoto/Graphics/CShaderUtil.hpp"

#include "Kyoto/Graphics/SBuildShaderParams.hpp"

template < typename T >
struct SShaderName {
  T mValue;
  rstl::string mName;
};

static const rstl::string skMultiTexCoordDefine = rstl::string_l("USE_MULTI_UV_STREAMS");
static const rstl::string sk1BitAlphaTestDefine = rstl::string_l("USE_1BIT_ALPHA");

static const SShaderName< ECachedGraphicsTransform > skTransformNames[] = {
    {kCGT_ModelToWorld, rstl::string_l("uc_modelToWorldMatrix")},
    {kCGT_WorldToModel, rstl::string_l("uc_worldToModelMatrix")},
    {kCGT_WorldToView, rstl::string_l("uc_worldToViewMatrix")},
    {kCGT_ViewToClip, rstl::string_l("uc_projectionMatrix")},
    {kCGT_ModelToView, rstl::string_l("uc_modelViewMatrix")},
    {kCGT_ModelToClip, rstl::string_l("uc_modelViewProjectionMatrix")},
    {kCGT_ClipToView, rstl::string_l("uc_projectionInverseMatrix")},
    {kCGT_ModelToViewInverseTranspose, rstl::string_l("uc_normalMatrix")},
    {kCGT_Custom0, rstl::string_l("uc_customMatrix0")},
};

static const SShaderName< EVertexComponent > skComponentNames[] = {
    {kVC_Position, rstl::string_l("in_position")},
    {kVC_Normal, rstl::string_l("in_normal")},
    {kVC_Tangent, rstl::string_l("in_tangent[0]")},
    {kVC_3, rstl::string_l("in_tangent[1]")},
    {kVC_4, rstl::string_l("in_tangent[2]")},
    {kVC_TexCoord0, rstl::string_l("in_texCoord[0]")},
    {kVC_TexCoord1, rstl::string_l("in_texCoord[1]")},
    {kVC_TexCoord2, rstl::string_l("in_texCoord[2]")},
    {kVC_TexCoord3, rstl::string_l("in_texCoord[3]")},
    {kVC_Color0, rstl::string_l("in_color")},
    {kVC_10, rstl::string_l("in_boneIndices")},
    {kVC_11, rstl::string_l("in_boneWeights")},
    {kVC_12, rstl::string_l("in_bakedLightingCoord")},
    {kVC_13, rstl::string_l("in_bakedLightingTangent")},
    {kVC_14, rstl::string_l("in_vertInstanceParams")},
    {kVC_Color1, rstl::string_l("in_vertInstanceColor")},
    {kVC_16, rstl::string_l("in_vertTransform[0]")},
    {kVC_17, rstl::string_l("in_vertTransform[1]")},
    {kVC_18, rstl::string_l("in_vertTransform[2]")},
    {kVC_19, rstl::string_l("in_currentPosition")},
    {kVC_20, rstl::string_l("in_vertInstanceOpacityParams")},
    {kVC_21, rstl::string_l("in_vertInstanceColorIndexingParams")},
    {kVC_22, rstl::string_l("in_vertInstanceOpacityIndexingParams")},
    {kVC_23, rstl::string_l("in_vertInstancePaintParams")},
    {kVC_24, rstl::string_l("in_bakedLightingLookup")},
    {kVC_25, rstl::string_l("in_materialChoice[0]")},
    {kVC_26, rstl::string_l("in_materialChoice[1]")},
    {kVC_27, rstl::string_l("in_materialChoice[2]")},
    {kVC_28, rstl::string_l("in_materialChoice[3]")},
};

template < typename T, int N >
static inline T FindName(const SShaderName< T > (&names)[N], const rstl::string& name) {
  for (const SShaderName< T >& entry : names) {
    if (entry.mName == name) {
      return entry.mValue;
    }
  }
  return T(-1);
}

const rstl::string& CShaderUtil::GetGLSLNameForVertexComponent(EVertexComponent component) {
  return skComponentNames[component].mName;
}

EVertexComponent CShaderUtil::GetVertexComponentForGLSLName(const rstl::string& name) {
  return FindName(skComponentNames, name);
}

const rstl::string& CShaderUtil::GetCachedTransformName(ECachedGraphicsTransform transform) {
  return skTransformNames[transform].mName;
}

ECachedGraphicsTransform CShaderUtil::GetCachedTransformForName(const rstl::string& name) {
  return FindName(skTransformNames, name);
}

const rstl::string& CShaderUtil::GetMultiTexCoordDefine() { return skMultiTexCoordDefine; }

const rstl::string& CShaderUtil::Get1BitAlphaTestDefine() { return sk1BitAlphaTestDefine; }

const CShaderPart* CShaderUtil::GetRepresentativePart(const SBuildShaderParams& params) {
  return params.mVertexPart != nullptr ? params.mVertexPart : params.mComputePart;
}

#include "Kyoto/Graphics/CRenderPass_Deferred_LightPrePass.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CLightGatherLightingData.hpp"
#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/NGBuffer.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Graphics/SScissorTestState.hpp"
#include "Kyoto/Materials/CLightMaterialData.hpp"
#include "Kyoto/Materials/NMaterialLightPrePass.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/optional_object.hpp"

CRenderPass_Deferred_LightPrePass::CRenderPass_Deferred_LightPrePass() {}

CRenderPass_Deferred_LightPrePass::~CRenderPass_Deferred_LightPrePass() {}

void CRenderPass_Deferred_LightPrePass::Render(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                               CScene& scene, CSceneRenderContext& renderContext,
                                               const CCameraSceneNode& camera, const NGBuffer::STextures& textures,
                                               CLightGatherLightingData& lighting, const SSSAOData* obscurance) const {
  const CLightGatherLightingData& constLighting = lighting;
  if (constLighting.GetAmbientLightingMtrlDataPtr() != nullptr) {
    RenderAmbient(context, target, scene, camera, textures, *lighting.AmbientLightingMtrlDataPtr());
  } else {
    context.BindFrameBuffer(target);
    context.ClearTarget(CClearTargets(uchar(1 << kCT_Color)));
    context.UnBindFrameBuffer();
  }
  if (constLighting.GetClusteredLightingMtrlDataPtr() != nullptr ||
      constLighting.GetDirectionalLightingMtrlDataPtr() != nullptr) {
    RenderClusteredLights(context, target, camera, textures, lighting);
  }
  if (constLighting.GetLightPrePassLightingDataPtr() != nullptr) {
    RenderRemainderLights(context, target, camera, textures, *constLighting.GetLightPrePassLightingDataPtr());
  }
  if (obscurance != nullptr) {
    mAmbientObscurance.Render(context, target, *obscurance, camera, textures);
  }
}

void CRenderPass_Deferred_LightPrePass::RenderAmbient(CGraphicsDeviceContext& context,
                                                      CGraphicsFrameBufferToken& target, CScene& scene,
                                                      const CCameraSceneNode& camera,
                                                      const NGBuffer::STextures& textures,
                                                      CAmbientSourceMaterialData& ambient) const {
  mAmbient.RenderBasePass(context, target, textures, camera, ambient);
}

void CRenderPass_Deferred_LightPrePass::RenderClusteredLights(CGraphicsDeviceContext& context,
                                                              CGraphicsFrameBufferToken& target,
                                                              const CCameraSceneNode& camera,
                                                              const NGBuffer::STextures& textures,
                                                              CMaterialInstanceData& lighting) const {
  CRenderPass_ClusteredLightGather::ApplyToLightBuffers(context, camera, target, textures, lighting);
}

void CRenderPass_Deferred_LightPrePass::RenderRemainderLights(CGraphicsDeviceContext& context,
                                                              CGraphicsFrameBufferToken& target,
                                                              const CCameraSceneNode& camera,
                                                              const NGBuffer::STextures& textures,
                                                              const CLightPrePassLightingData& lighting) const {
  if (!lighting.GetLightTiles().empty()) {
    mTiledLightGather.ApplyToLightBuffers(context, target, textures, camera, lighting.GetLightTileCount(),
                                          lighting.GetLightTiles());
  }
  const rstl::single_ptr< CMaterialInstanceData > material =
      NMaterialLightPrePass::build_light_pre_pass_instance(textures.mMaterial, textures.mDepth);
  CLightMaterialData& lightData =
      *static_cast< CLightMaterialData* >(material->ComplexData(NMaterialLightPrePass::get_light_data_id()));
  context.TransformCache().BindProjectionState(camera.GetProjectionState());
  context.TransformCache().BindCustom0(NRenderUtil::BuildDepthAdjustedInverseProjectionMatrix(context));
  const CMaterialInstanceData& base = *material;

  if (!lighting.GetSimpleLightNodePtrs().empty()) {
    const CLightPrePassLightingData::TLightNodes& nodes = lighting.GetSimpleLightNodePtrs();
    if (!nodes.empty()) {
      CTransform4f worldToView;
      CGraphicsMath::CreateNativeWorldToView(camera.GetCameraToWorld(), worldToView);
      CRender2D::SetupTransforms(context.TransformCache());
      // Up to eight lights at a time.
      const auto drawLights = [&](bool luma2Attenuation) {
        rstl::vector< const CLightSceneNode* > lights;
        lights.reserve(nodes.size());
        for (const CLightSceneNode* light : nodes) {
          if (light->HasLuma2Attenuation() == luma2Attenuation) {
            lights.push_back(light);
          }
        }
        int left = lights.size();
        while (left > 0) {
          const int batch = left >= 8 ? 8 : left >= 4 ? 4 : left >= 2 ? 2 : 1;
          lightData.Reset();
          for (int j = 0; j < batch; ++j) {
            const CLightSceneNode* const light = lights[left - 1 - j];
            lightData.AddLight(light, light->GetLight(), worldToView);
          }
          CMaterialInstance instance;
          instance.Append(&base);
          rstl::optional_object< CMaterialInstanceData_Query > query;
          if (luma2Attenuation) {
            query.emplace(skUnknownMaterialId, TMaterialFlags());
            query->AddDataId(NMaterialLightPrePass::get_enable_luma2_attn_data_id());
            instance.Append(&*query);
          }
          CRender2D::BindState(context, EBlendMode(1));
          CRender2D::DrawFullTarget_Untransformed(context, target, instance);
          left -= batch;
        }
      };
      drawLights(false);
      drawLights(true);
    }
  }

  if (!lighting.GetShadowedLightNodePtrs().empty()) {
    const CLightPrePassLightingData::TLightNodes& nodes = lighting.GetShadowedLightNodePtrs();
    const CLightPrePassLightingData::TShadowData& shadows = lighting.GetShadowedLightsShadowMtrlDataPtrs();
    if (!nodes.empty()) {
      CTransform4f worldToView;
      CGraphicsMath::CreateNativeWorldToView(camera.GetCameraToWorld(), worldToView);
      CRender2D::SetupTransforms(context.TransformCache());
      const uint count = nodes.size();
      for (uint i = 0; i < count; ++i) {
        const CLightSceneNode* const node = nodes[i];
        const rstl::auto_ptr< CShadowMaterialData >& shadow = shadows[i];
        lightData.Reset();
        lightData.AddLight(node, node->GetLight(), worldToView);
        const CMaterialInstanceData_Single shadowMaterial(rstl::auto_ptr< CMaterialData >(shadow.get(), false));
        CMaterialInstance instance;
        instance.Append(&base);
        instance.Append(&shadowMaterial);
        rstl::optional_object< CMaterialInstanceData_Query > query;
        if (node->HasLuma2Attenuation()) {
          query.emplace(skUnknownMaterialId, TMaterialFlags());
          query->AddDataId(NMaterialLightPrePass::get_enable_luma2_attn_data_id());
          instance.Append(&*query);
        }
        CRender2D::BindStateWithScissor(context, EBlendMode(1), shadow->GetScissorState());
        CRender2D::DrawFullTarget_Untransformed(context, target, instance);
      }
    }
  }
}

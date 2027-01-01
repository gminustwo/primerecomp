#include "Kyoto/Graphics/CRenderPass_TiledLightGather.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsStreamBuilder.hpp"
#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/NGBuffer.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Materials/CLightMaterialData.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/NMaterialLightPrePass.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/optional_object.hpp"

CRenderPass_TiledLightGather::CRenderPass_TiledLightGather() : mTileCount(0, 0) {}

CRenderPass_TiledLightGather::~CRenderPass_TiledLightGather() {}

CRenderPass_TiledLightGather::TLightTiles
CRenderPass_TiledLightGather::BuildTiledData(const CVector2i& tileCount, const CCameraSceneNode& camera,
                                             const rstl::vector< const CLightSceneNode* >& lights) {
  TLightTiles tiles;
  tiles.reserve(tileCount.GetX() * tileCount.GetY());
  const CFrustumPlanes::TCorners& corners = camera.GetFrustum().GetCorners();
  const float tileWidth = FastReciprocalF(float(tileCount.GetX()));
  const float tileHeight = FastReciprocalF(float(tileCount.GetY()));
  const CVector3f nearRight = (corners[1] - corners[2]) * tileWidth;
  const CVector3f nearDown = (corners[3] - corners[2]) * tileHeight;
  const CVector3f farRight = (corners[5] - corners[6]) * tileWidth;
  const CVector3f farDown = (corners[7] - corners[6]) * tileHeight;
  for (int y = 0; y < tileCount.GetY(); ++y) {
    CVector3f nearStart = corners[2] + nearDown * float(y);
    CVector3f farStart = corners[6] + farDown * float(y);
    CVector3f nearBelow = nearStart + nearDown;
    CVector3f farBelow = farStart + farDown;
    for (int x = 0; x < tileCount.GetX(); ++x) {
      const CVector3f nearEnd = nearStart + nearRight;
      const CVector3f nearBelowEnd = nearBelow + nearRight;
      const CVector3f farEnd = farStart + farRight;
      const CVector3f farBelowEnd = farBelow + farRight;
      CFrustumPlanes::TCorners tileCorners;
      tileCorners.push_back(nearBelowEnd);
      tileCorners.push_back(nearEnd);
      tileCorners.push_back(nearStart);
      tileCorners.push_back(nearBelow);
      tileCorners.push_back(farBelowEnd);
      tileCorners.push_back(farEnd);
      tileCorners.push_back(farStart);
      tileCorners.push_back(farBelow);

      tiles.push_back(SRenderPass_Deferred_LightTile());
      SRenderPass_Deferred_LightTile& tile = tiles.back();
      tile.mFrustum = CFrustumPlanes::BuildFromWorldCorners(tileCorners, CFrustumPlanes::TPlaneMask(uchar(0xff)));
      tile.mLights.clear();
      tile.mLights.reserve(lights.size());
      for (const CLightSceneNode* light : lights) {
        const ELightType type = light->GetLight().GetType();
        if (type == kLT_Point) {
          if (tile.mFrustum.SphereInFrustumPlanes(light->GetLight().GetInfluenceSphere())) {
            tile.mLights.push_back(light);
          }
        } else if (type == kLT_Directional ||
                   (type == kLT_Spot && tile.mFrustum.BoxInFrustumPlanes(light->GetLight().GetInfluenceBounds()))) {
          tile.mLights.push_back(light);
        }
      }
      nearStart = nearEnd;
      farStart = farEnd;
      nearBelow = nearBelowEnd;
      farBelow = farBelowEnd;
    }
  }
  return tiles;
}

void CRenderPass_TiledLightGather::ApplyToLightBuffers(CGraphicsDeviceContext& context,
                                                       CGraphicsFrameBufferToken& target,
                                                       const NGBuffer::STextures& textures,
                                                       const CCameraSceneNode& camera, const CVector2i& tileCount,
                                                       const TLightTiles& tiles) const {
  if (tileCount != mTileCount) {
    mTileCount = tileCount;
    CGraphicsStreamBuilder builder;
    const float tileWidth = FastReciprocalF(float(mTileCount.GetX()));
    const float tileHeight = FastReciprocalF(float(mTileCount.GetY()));
    uint tile = 0;
    for (int y = 0; y < mTileCount.GetY(); ++y) {
      const float top = tileHeight * float(y);
      const float bottom = tileHeight * float(y + 1);
      for (int x = 0; x < mTileCount.GetX(); ++x) {
        const float left = tileWidth * float(x);
        const float right = tileWidth * float(x + 1);
        const CColor4f color = (tile & 1) == 0 ? CColor4f(1.0f, 0.0f, 0.0f, 1.0f) : CColor4f(0.0f, 1.0f, 0.0f, 1.0f);
        builder.StreamPosition(CVector3f(left + left - 1.0f, bottom + bottom - 1.0f, 0.0f));
        builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(left, bottom));
        builder.StreamColor(color);
        builder.StreamPosition(CVector3f(left + left - 1.0f, top + top - 1.0f, 0.0f));
        builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(left, top));
        builder.StreamColor(color);
        builder.StreamPosition(CVector3f(right + right - 1.0f, bottom + bottom - 1.0f, 0.0f));
        builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(right, bottom));
        builder.StreamColor(color);
        builder.StreamPosition(CVector3f(right + right - 1.0f, top + top - 1.0f, 0.0f));
        builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(right, top));
        builder.StreamColor(color);
        const uint first = tile * 4;
        builder.StreamIndex(first);
        builder.StreamIndex(first + 1);
        builder.StreamIndex(first + 2);
        builder.StreamIndex(first + 3);
        ++tile;
      }
    }
    mVertexBuffer = builder.BuildVertexBuffer(EBufferType(0));
    mIndexBuffer = builder.BuildIndexBuffer(EBufferType(0));
  }

  const rstl::single_ptr< CMaterialInstanceData > material =
      NMaterialLightPrePass::build_light_pre_pass_instance(textures.mMaterial, textures.mDepth);
  CLightMaterialData& lightData =
      *static_cast< CLightMaterialData* >(material->ComplexData(NMaterialLightPrePass::get_light_data_id()));
  context.TransformCache().BindProjectionState(camera.GetProjectionState());
  context.TransformCache().BindCustom0(NRenderUtil::BuildDepthAdjustedInverseProjectionMatrix(context));
  if (tiles.empty()) {
    return;
  }
  CTransform4f worldToView;
  CGraphicsMath::CreateNativeWorldToView(camera.GetCameraToWorld(), worldToView);
  CRender2D::SetupTransforms(context.TransformCache());
  context.BindFrameBuffer(target);
  CRender2D::BindState(context, EBlendMode(1));
  // Up to eight lights at a time.
  const CMaterialInstanceData& base = *material;
  const auto& vertexBuffer = mVertexBuffer;
  const auto& indexBuffer = mIndexBuffer;
  const auto drawTiles = [&](bool luma2Attenuation) {
    rstl::vector< const CLightSceneNode* > lights;
    const int count = tiles.size();
    for (int i = 0; i < count; ++i) {
      const SRenderPass_Deferred_LightTile& tile = tiles[i];
      lights.clear();
      lights.reserve(tile.mLights.size());
      for (const CLightSceneNode* light : tile.mLights) {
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
        CMaterialExec::DrawIndexedMesh(context, *vertexBuffer, *indexBuffer, instance, EPrimitive(4), i * 4, 4,
                                       EMaterialTechnique(-1));
        left -= batch;
      }
    }
  };
  drawTiles(false);
  drawTiles(true);
  context.UnBindFrameBuffer();
}

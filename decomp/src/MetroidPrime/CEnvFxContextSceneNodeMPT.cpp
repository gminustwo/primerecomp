#include "MetroidPrime/CEnvFxContextSceneNodeMPT.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneTonemapParams.hpp"
#include "Kyoto/Graphics/NDepthFx.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/TPODMaterialData.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "MetroidPrime/Materials/NMaterialEnvFX.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnvFxLooseData.hpp"

namespace {

// What the shader gets. The names are guesses.
struct SEnvFxParams {
  inline SEnvFxParams()
  : mOpacity(0.f), mColorIntensity(0.f), x8_(0.f), xc_(0.f), mAxisX(0.f, 0.f, 0.f, 0.f), mAxisY(0.f, 0.f, 0.f, 0.f) {}

  float mOpacity;
  float mColorIntensity;
  float x8_;
  float xc_;
  CVector4f mAxisX;
  CVector4f mAxisY;
};
CHECK_SIZEOF(SEnvFxParams, 0x30);
typedef TPODMaterialData< SEnvFxParams > TEnvFxParamsData;

// Where each column is.
class CGridCellMaterialData : public CPODMaterialData {
public:
  inline CGridCellMaterialData(EMaterialDataId id) : CPODMaterialData(id) {}
  ~CGridCellMaterialData() override {}
  const void* GetData() const override { return mCells.data(); }
  uint GetDataLength() const override { return uint(mCells.size() * sizeof(CVector4f)); }

  inline rstl::vector< CVector4f >& Cells() { return mCells; }

private:
  rstl::vector< CVector4f > mCells;
};
CHECK_SIZEOF(CGridCellMaterialData, 0x20);

// What is drawn once for each particle.
struct SEnvFxInstance {
  short mX;
  short mY;
  short mZ;
  ushort mCellAndVariant;
};
CHECK_SIZEOF(SEnvFxInstance, 8);

} // namespace

static inline CVector4f ToAxis(const CVector3f& v) { return CVector4f(v.GetX(), v.GetY(), v.GetZ(), 0.f); }

static const uint skMinInstances = 11000;
static const uint skMaxCells = 64;

static inline void load_texture(rstl::optional_object< CToken >& texture, IObjectStore* store, const CObjectId& id) {
  if (id != CObjectId::Invalid()) {
    texture.assign(store->GetObj(NTextureFormat::build_texture_tag(id, CObjectId::Invalid())));
    texture->Lock();
  }
}

CEnvFxContextSceneNodeMPT::CEnvFxContextSceneNodeMPT(CScene&, TNodeId id,
                                                     const CEnvFxContextSceneNodeMPTCreateData& createData,
                                                     const rstl::ncrc_ptr< CEnvFxContextSceneNodeMPTData >& data)
: CContextSceneNode(id, createData.mBase, rstl::ncrc_ptr< CContextSceneNodeData >(data))
, mCreateData(createData)
, mInstancesSize(0)
, mLooseData(createData.mData) {
  load_texture(mGradientTexture, createData.mStore, mLooseData->mEnvFxCommonData.x0_);
  load_texture(mRainTexture, createData.mStore, mLooseData->mEnvFxRainLooseData.x0_);
  load_texture(mSnowTexture, createData.mStore, mLooseData->mEnvFxSnowLooseData.x0_);
  load_texture(mUnderwaterTexture, createData.mStore, mLooseData->mEnvFxUnderwaterLooseData.x0_);
}

CEnvFxContextSceneNodeMPT::~CEnvFxContextSceneNodeMPT() {}

void CEnvFxContextSceneNodeMPT::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  mRenderData = static_cast< const CEnvFxContextSceneNodeMPTData* >(mData.get())->mRenderData;
}

void CEnvFxContextSceneNodeMPT::Render(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                       const CCameraSceneNode& camera, const CSceneTonemapParams& tonemapParams) {
  if (mInstances.get() == nullptr) {
    CGraphicsVertexComponentCollector components(1);
    components.Add(0, kVC_Position, EVertexDataFormat(0x21));
    components.MarkInstanced(1);
    components.Finalize();
    mInstances = CGraphicsUtil::BuildEmptyVertexBuffer(components.Components());
  }
  uint count = 0;
  for (int i = 0; i < mRenderData.mGrids.size(); ++i) {
    if (mRenderData.mVisibility.mVisible[i]) {
      count += mRenderData.mGrids[i].mParticles.size();
    }
  }
  if (count == 0) {
    return;
  }
  const CSceneRenderContext::CScopedMaterialPass materialPass(renderContext, kMT_None, EMaterialPass(2));
  switch (mRenderData.mType) {
  case NGameAreaMP1::kEFX_Snow:
    RenderSnow(context, renderContext, camera, tonemapParams, count);
    break;
  case NGameAreaMP1::kEFX_Rain:
    RenderRain(context, renderContext, camera, tonemapParams, count);
    break;
  case NGameAreaMP1::kEFX_UnderwaterFlake:
    RenderUnderwater(context, renderContext, camera, tonemapParams, count);
    break;
  default:
    break;
  }
}

// Made when it is needed first. False until the textures are there.
inline bool CEnvFxContextSceneNodeMPT::PrepareMaterial(TMaterial& material, const TTexture& flakes, int mode) {
  if (material.get() == nullptr) {
    if (!mGradientTexture.valid() || !flakes.valid()) {
      return false;
    }
    const TCachedToken< CGraphicsTextureToken > gradientTexture(*mGradientTexture);
    const TCachedToken< CGraphicsTextureToken > flakeTexture(*flakes);
    CMaterialInstanceDataBuilder builder;
    builder.AddInt(NMaterialEnvFX::get_fx_mode_id(), mode)
        .AddTextureToken(NMaterialEnvFX::get_gradient_texture_id(), gradientTexture, STextureUsageInfo())
        .AddTextureToken(NMaterialEnvFX::get_flake_texture_id(), flakeTexture, STextureUsageInfo())
        .EmplaceComplexData< TEnvFxParamsData >(NMaterialEnvFX::get_params_id(), SEnvFxParams())
        .EmplaceComplexData< CGridCellMaterialData >(NMaterialEnvFX::get_grid_cell_data_id());
    material = builder.Finalize(NMaterialEnvFX::get_function_desc().mTypeId, TMaterialFlags());
  }
  return material->IsReady();
}

inline void CEnvFxContextSceneNodeMPT::SetParams(CMaterialInstanceData& material,
                                                 const CSceneTonemapParams& tonemapParams, float opacity) {
  TEnvFxParamsData* const params =
      static_cast< TEnvFxParamsData* >(material.ComplexData(NMaterialEnvFX::get_params_id()));
  if (params != nullptr) {
    params->Get().mOpacity = CMath::Clamp(0.f, opacity, 1.f);
    params->Get().mColorIntensity = mRenderData.mColorIntensity * tonemapParams.GetInverseExposure(EExposureUsage(1));
  }
}

void CEnvFxContextSceneNodeMPT::RenderRain(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                           const CCameraSceneNode& camera, const CSceneTonemapParams& tonemapParams,
                                           uint count) {
  if (!PrepareMaterial(mRainMaterial, mRainTexture, 0)) {
    return;
  }
  SetParams(*mRainMaterial, tonemapParams, mLooseData->mEnvFxRainLooseData.x30_ * mRenderData.mOpacity);
  CMaterialInstance instance;
  instance.Append(mRainMaterial.get());
  NDepthFx::inject_analytic_depth_fx_data_additive(renderContext, instance);
  // Longer the more one looks up or down.
  const SLdrEnvFxRainLooseData& data = mLooseData->mEnvFxRainLooseData;
  const float tilt = 1.f - __builtin_fabsf(CVector3f::Dot(camera.GetCameraToWorld().GetColumn(1), CVector3f::skUpVector));
  RenderScreenFacingQuads(context, camera, count, data.x24_ + tilt * (data.x28_ - data.x24_), data.x20_, instance,
                          EBlendMode(6), kQO_Down);
}

void CEnvFxContextSceneNodeMPT::RenderSnow(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                           const CCameraSceneNode& camera, const CSceneTonemapParams& tonemapParams,
                                           uint count) {
  if (!PrepareMaterial(mSnowMaterial, mSnowTexture, 1)) {
    return;
  }
  SetParams(*mSnowMaterial, tonemapParams, mRenderData.mOpacity);
  CMaterialInstance instance;
  instance.Append(mSnowMaterial.get());
  NDepthFx::inject_analytic_depth_fx_data_additive(renderContext, instance);
  const float size = mLooseData->mEnvFxSnowLooseData.x18_;
  RenderScreenFacingQuads(context, camera, count, size, size, instance, EBlendMode(1), kQO_Camera);
}

void CEnvFxContextSceneNodeMPT::RenderUnderwater(CGraphicsDeviceContext& context,
                                                 const CSceneRenderContext& renderContext,
                                                 const CCameraSceneNode& camera,
                                                 const CSceneTonemapParams& tonemapParams, uint count) {
  if (!PrepareMaterial(mUnderwaterMaterial, mUnderwaterTexture, 2)) {
    return;
  }
  SetParams(*mUnderwaterMaterial, tonemapParams, mRenderData.mOpacity);
  CMaterialInstance instance;
  instance.Append(mUnderwaterMaterial.get());
  NDepthFx::inject_analytic_depth_fx_data(renderContext, instance);
  const float size = mLooseData->mEnvFxUnderwaterLooseData.x10_;
  RenderScreenFacingQuads(context, camera, count, size, size, instance, EBlendMode(2), kQO_Camera);
}

void CEnvFxContextSceneNodeMPT::RenderScreenFacingQuads(CGraphicsDeviceContext& context,
                                                        const CCameraSceneNode& camera, uint count, float height,
                                                        float width, CMaterialInstance& instance,
                                                        EBlendMode blendMode, EQuadOrient orient) {
  const CTransform4f worldToModel = mRenderData.mModelToWorld.GetInverse();
  CGraphicsUtil::ExpandVertexBufferIfRequired(*mInstances, 0, mInstancesSize,
                                              uint(rstl::max_val(count, skMinInstances) * sizeof(SEnvFxInstance)));
  {
    const CScopedGraphicsVertexBufferLocker lock(context, *mInstances, 0, CGraphicsVertexBufferToken::kLT_WriteDiscard);
    SEnvFxInstance* to = static_cast< SEnvFxInstance* >(lock.GetData());
    if (to == nullptr) {
      return;
    }
    rstl::vector< CVector4f >& cells =
        static_cast< CGridCellMaterialData* >(instance.ComplexData(NMaterialEnvFX::get_grid_cell_data_id()))->Cells();
    cells.resize_uninitialized(skMaxCells);
    CVector4f* const cellItems = cells.data();
    if (TEnvFxParamsData* const params =
            static_cast< TEnvFxParamsData* >(instance.ComplexData(NMaterialEnvFX::get_params_id()))) {
      const CTransform4f& view = camera.GetCameraToWorld();
      if (orient == kQO_Down) {
        const CVector3f forward = view.GetColumn(2);
        const float facing = CMath::Clamp(-1.f, CVector3f::Dot(-forward, CVector3f::skDownVector), 1.f);
        const CVector3f right = __builtin_fabsf(__builtin_fabsf(facing) - 1.f) < 1.e-5f
                                    ? CVector3f::skRightVector
                                    : CVector3f::Cross(forward, CVector3f::skDownVector).AsNormalized();
        params->Get().mAxisY = ToAxis(CVector3f::skDownVector * height);
        params->Get().mAxisX = ToAxis(right * width);
      } else if (orient == kQO_Camera) {
        params->Get().mAxisY = ToAxis(view.GetColumn(1) * height);
        params->Get().mAxisX = ToAxis(-view.GetColumn(0) * width);
      }
    }
    short cellCount = 0;
    for (int i = 0; i < mRenderData.mGrids.size(); ++i) {
      if (!mRenderData.mVisibility.mVisible[i]) {
        continue;
      }
      const CVector2_Fixed8_8 position = mRenderData.mGrids[i].mPosition;
      CVector4f& cell = cellItems[cellCount];
      const float floor = mRenderData.mVisibility.mHeights[i];
      const float x = float(position.mX) * 0.00390625f;
      const float z = float(position.mY) * 0.00390625f;
      const CVector3f localFloor = worldToModel * (floor * CVector3f::skUpVector);
      cell = CVector4f(x, z, 10.f, localFloor.GetY() * -10.f - 0.5f); // 10 for each unit of height
      const int particleCount = mRenderData.mGrids[i].mParticles.size();
      for (int j = 0; j < particleCount; ++j) {
        const CVector3_Fixed8_8& particle = mRenderData.mGrids[i].mParticles[j];
        const uchar variant = mRenderData.mGrids[i].mVariants[j];
        to->mX = particle.mX;
        to->mY = particle.mY;
        to->mZ = particle.mZ;
        to->mCellAndVariant = ushort((cellCount & 0x3f) | (variant & 0x3f) << 6);
        ++to;
      }
      ++cellCount;
    }
    cells.resize_uninitialized(cellCount);
  }
  const ECullMode cullMode = context.GetBoundState().GetCullMode();
  {
    CGraphicsState state;
    state.SetCullMode(kCM_None);
    context.BindState(state);
  }
  {
    CGraphicsState state;
    state.SetDepthMode(SDepthModeState(kDM_Test));
    state.SetBlendMode(SBlendModeState(blendMode));
    context.BindState(state);
  }
  context.TransformCache().BindModelToWorld(mRenderData.mModelToWorld);
  context.TransformCache().BindRetroViewToWorld(camera.GetCameraToWorld());
  context.TransformCache().BindProjectionState(camera.GetProjectionState());
  const SParticleBufferInfo& quad = CGraphicsUtilCache::Get()->GetParticleBuffers(0);
  CMaterialExec::DrawIndexedInstancedMesh(context, *quad.mVertexBuffer, *quad.mIndexBuffer, *mInstances, instance,
                                          quad.mPrimitive, 0, quad.mIndexCount, 0, count, kMT_ForwardRender);
  CGraphicsState state;
  state.SetCullMode(cullMode);
  context.BindState(state);
}

#include "Kyoto/Graphics/CLavaSurfaceSceneNode.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelRenderUtil.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/CMaterialInstanceData_PassThrough.hpp"
#include "Kyoto/Materials/NMaterialLavaSurface.hpp"
#include "Kyoto/Materials/TPODMaterialData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

namespace {

// The shader's. The names are guesses.
struct SLavaSurfaceParams {
  inline SLavaSurfaceParams()
  : x0_(1.f)
  , x4_(1.f)
  , mTexelSize(CVector2f::skZeroVector)
  , mHighlightPosition(CVector3f::skZeroVector)
  , x1c_(0.f)
  , mHighlightScale(1.f)
  , mHighlightBias(0.f)
  , x28_(0.f)
  , x2c_(0.f) {}

  float x0_;
  float x4_;
  CVector2f mTexelSize;
  CVector3f mHighlightPosition;
  float x1c_;
  float mHighlightScale;
  float mHighlightBias;
  float x28_;
  float x2c_;
};
CHECK_SIZEOF(SLavaSurfaceParams, 0x30);

typedef TPODMaterialData< SLavaSurfaceParams > CLavaSurfaceParamsMaterialData;

inline const CMaterialInstanceData* GetOnlyMaterial(const CRenderModel& model) {
  return model.GetMaterialCache().GetMaterials().size() == 1 ? model.GetMaterialCache().GetMaterials()[0].GetData() : nullptr;
}

// Has the textures of the model's only material too.
class CLavaSurfaceMaterialInstanceData : public CMaterialInstanceData_PassThrough {
public:
  inline CLavaSurfaceMaterialInstanceData(const rstl::ncrc_ptr< CMaterialInstanceData >& data,
                                          const CModelRenderable& model)
  : CMaterialInstanceData_PassThrough(NMaterialLavaSurface::get_mtrl_typeId(), TMaterialFlags(), data)
  , mModel(model) {
    AddData(NMaterialLavaSurface::get_source_flow_map_id());
    AddData(NMaterialLavaSurface::get_color_map_id());
    AddData(NMaterialLavaSurface::get_noise_map_id());
    AddData(NMaterialLavaSurface::get_height_map_id());
  }
  bool IsReady() const override;
  const CMaterialTextureData* GetTextureData(EMaterialDataId id) const override;

private:
  inline void AddData(EMaterialDataId id) {
    TMaterialDataMask mask;
    mask.Set(id);
    mDataMask.Add(mask);
  }

  const CModelRenderable& mModel;
};
CHECK_SIZEOF(CLavaSurfaceMaterialInstanceData, 0x38);

bool CLavaSurfaceMaterialInstanceData::IsReady() const {
  if (CMaterialInstanceData_PassThrough::IsReady()) {
    const auto& materials = mModel.GetRenderModel()->GetMaterialCache().GetMaterials();
    if (materials.size() == 1) {
      return materials[0].GetData()->IsReady();
    }
  }
  return false;
}

const CMaterialTextureData* CLavaSurfaceMaterialInstanceData::GetTextureData(EMaterialDataId id) const {
  const auto& materials = mModel.GetRenderModel()->GetMaterialCache().GetMaterials();
  if (materials.size() != 1) {
    return nullptr;
  }
  const CMaterialInstanceData* const material = materials[0].GetData();
  if (NMaterialLavaSurface::get_source_flow_map_id() == id) {
    return material->GetTextureData(NMaterialLavaSurface::get_flow_map_id());
  }
  if (NMaterialLavaSurface::get_color_map_id() == id || NMaterialLavaSurface::get_height_map_id() == id ||
      NMaterialLavaSurface::get_noise_map_id() == id) {
    return material->GetTextureData(id);
  }
  return CMaterialInstanceData_PassThrough::GetTextureData(id);
}

} // namespace

CLavaSurfaceSceneNode::CLavaSurfaceSceneNode(CScene& scene, TNodeId id,
                                             const CLavaSurfaceSceneNodeCreateData& createData,
                                             const rstl::ncrc_ptr< CLavaSurfaceSceneNodeData >& data)
: CRenderSceneNode(id, createData.mBase, data)
, mModel(CTransform4f::skIdentity, *createData.mStore, createData.mModel, createData.mAreaId)
, mBounds(CAABox::skInvertedBox)
, mTime(0.f)
, mMaterialReady(false)
, mCreateData(createData) {
  UpdateModelReadiness(scene);
  UpdateMaterialReadiness();
  SetupMaterialData();
}

void CLavaSurfaceSceneNode::UpdateModelReadiness(CScene& scene) { mModel.UpdateModelReadiness(scene, nullptr); }

void CLavaSurfaceSceneNode::UpdateMaterialReadiness() {
  if (mMaterial.get() != nullptr && !mMaterialReady) {
    mMaterialReady = mMaterial->IsReady();
  }
}

void CLavaSurfaceSceneNode::SetupMaterialData() {
  if (mMaterial.get() != nullptr || !mModel.IsReady()) {
    return;
  }
  const CMaterialInstanceData* const modelMaterial = GetOnlyMaterial(*mModel.GetRenderModel());
  if (modelMaterial == nullptr) {
    return;
  }
  const CMaterialTextureData* const flowMap =
      modelMaterial->GetTextureData(NMaterialLavaSurface::get_flow_map_id());
  const CColor4f params0(mCreateData.x3c_, mCreateData.x48_, mCreateData.x4c_, 0.f);
  const CColor4f params1(mCreateData.x50_, mCreateData.x58_, mCreateData.x54_, 0.f);
  mSimulation.BuildDynamicsMaterial(flowMap, mCreateData.x34_, mCreateData.x30_, mCreateData.mStepsPerSecond, false);
  mSimulation.SetSimulationRects(mCreateData.mSimulationRects, flowMap->GetTexture()->GetDimensions2D());

  rstl::single_ptr< CLavaSurfaceParamsMaterialData > surfaceParams(new ("NA", nullptr) CLavaSurfaceParamsMaterialData(
      NMaterialLavaSurface::get_surface_params_id(), SLavaSurfaceParams()));
  SLavaSurfaceParams& params = surfaceParams->Get();
  params.x4_ = mCreateData.x40_;
  params.x0_ = mCreateData.x44_;
  const uint width = mSimulation.GetWidth();
  const uint height = mSimulation.GetHeight();
  params.mTexelSize = CVector2f(width != 0 ? FastReciprocalF(float(width)) : 1.f,
                                height != 0 ? FastReciprocalF(float(height)) : 1.f);

  CMaterialInstanceDataBuilder builder;
  builder.AddColor(NMaterialLavaSurface::get_params0_id(), params0)
      .AddColor(NMaterialLavaSurface::get_params1_id(), params1)
      .AddTextureRaw(NMaterialLavaSurface::get_flow_map_id(), rstl::ncrc_ptr< CGraphicsTextureToken >())
      .AddComplexData(rstl::single_ptr< CMaterialData >(surfaceParams.release()));
  rstl::single_ptr< CMaterialInstanceData > material =
      builder.Finalize(NMaterialLavaSurface::get_mtrl_typeId(), TMaterialFlags());
  mMaterial.reset(new ("NA", nullptr) CLavaSurfaceMaterialInstanceData(
      rstl::ncrc_ptr< CMaterialInstanceData >(material.release()), mModel));
}

CLavaSurfaceSceneNode::~CLavaSurfaceSceneNode() {}

void CLavaSurfaceSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (!mActive) {
    return;
  }
  if (mMaterial.get() == nullptr) {
    SetupMaterialData();
  }
  const CLavaSurfaceSceneNodeData& data = static_cast< const CLavaSurfaceSceneNodeData& >(*mData);
  mModel.SetTransform(data.mTransform);
  mTime = data.mSurface.mTime;
  mSimulation.SetTime(data.mSurface.mTime);
  for (const SLavaSurfaceDynamicData::SCollider& collider : data.mSurface.mColliders) {
    if (collider.mPosition.GetW() > 0.f) {
      const CVector4f impulse(collider.mImpulse.GetX(), collider.mImpulse.GetY(), collider.mImpulse.GetZ(),
                              ColliderFlowImpulse(collider.mPosition));
      mSimulation.StoreCollision(PlaceColliderInFlowSpace(collider.mPosition), impulse);
    }
  }
  if (mMaterial.get() != nullptr) {
    UpdateSurfaceMaterial(*mMaterial, data.mSurface);
  }
}

void CLavaSurfaceSceneNode::SetTime(float time) {
  mTime = time;
  mSimulation.SetTime(time);
}

float CLavaSurfaceSceneNode::ColliderFlowImpulse(const CVector4f& collider) { return collider.GetW() * 0.8f + 0.f; }

CVector4f CLavaSurfaceSceneNode::PlaceColliderInFlowSpace(const CVector4f& collider) {
  if (collider.GetW() <= 0.f) {
    return CVector4f(0.f, 0.f, 0.f, 0.f);
  }
  const CVector3f position(collider.GetX(), collider.GetY(), collider.GetZ());
  const float width = mModel.GetLocalBounds().GetMaxPoint().GetX() - mModel.GetLocalBounds().GetMinPoint().GetX();
  float radius = (collider.GetW() + 2.5f) / width;
  const float texel = 1.f / float(mSimulation.GetWidth());
  if (radius < texel && radius > 0.f) {
    radius = texel;
  }
  const CVector3f local = GetTransform().GetInverse() * position;
  const CVector3f offset = local - mModel.GetLocalBounds().GetMinPoint();
  const float u =
      offset.GetX() / (mModel.GetLocalBounds().GetMaxPoint().GetX() - mModel.GetLocalBounds().GetMinPoint().GetX());
  const float v =
      offset.GetZ() / (mModel.GetLocalBounds().GetMaxPoint().GetZ() - mModel.GetLocalBounds().GetMinPoint().GetZ());
  return CVector4f(u, 0.f, 1.f - v, radius);
}

void CLavaSurfaceSceneNode::UpdateSurfaceMaterial(CMaterialInstanceData& material,
                                                  const SLavaSurfaceDynamicData& surface) const {
  if (CColor4f* const params = material.Color(NMaterialLavaSurface::get_params0_id())) {
    params->SetAlpha(mTime);
  }
  if (CMaterialData* const data = material.ComplexData(NMaterialLavaSurface::get_surface_params_id())) {
    SLavaSurfaceParams& params = static_cast< CLavaSurfaceParamsMaterialData* >(data)->Get();
    const float strength = surface.mHighlightStrength;
    const float falloff = surface.mHighlightFalloff;
    params.mHighlightScale = strength * (1.f - falloff) / surface.mHighlightRadius;
    params.mHighlightBias = (1.f - strength) + strength * falloff;
    params.mHighlightPosition = surface.mHighlightPosition;
  }
}

void CLavaSurfaceSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  UpdateModelReadiness(scene);
  UpdateMaterialReadiness();
  if (mModel.IsReady()) {
    mBounds = mModel.GetBounds();
  }
}

void CLavaSurfaceSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                          const CSceneRenderContext& renderContext,
                                                          CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  if (!mMaterialReady) {
    return;
  }
  UpdateSurfaceDynamics(context, renderContext);
  x31_2_ = CheckNodePassesQuery(*renderContext.mQuery, mBounds);
  if (x31_2_) {
    bins.Sort(kSRS_UnsortedConcurrent).AddSortEntry(SSceneRenderSortEntry(this, 0, 0.f, mBounds));
  }
}

void CLavaSurfaceSceneNode::UpdateSurfaceDynamics(CGraphicsDeviceContext& context,
                                                  const CSceneRenderContext& renderContext) {
  const rstl::ncrc_ptr< CGraphicsTextureToken > flowMap = mSimulation.Update(context, renderContext, false);
  if (flowMap.get() != nullptr && mMaterial.get() != nullptr) {
    mMaterial->BindTextureData(NMaterialLavaSurface::get_flow_map_id(), flowMap);
  }
}

void CLavaSurfaceSceneNode::RenderUnsortedEntryConcurrent(const CScene&, CGraphicsDeviceContext& context,
                                                          const CSceneRenderContext& renderContext,
                                                          const SSceneRenderSortEntry&) const {
  if (!mModel.IsReady() || !mMaterialReady) {
    return;
  }
  CModelRenderUtil::BindOpaqueMeshState(context, kCF_Greater, kDWE_Enabled);
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  RenderAllNoState(context, renderContext, instance, renderContext.mFallbackMaterialInstance);
}

void CLavaSurfaceSceneNode::RenderAllNoState(CGraphicsDeviceContext& context,
                                             const CSceneRenderContext& renderContext, CMaterialInstance& instance,
                                             const CMaterialInstance* fallback) const {
  if (!mModel.IsReady() || !mMaterialReady) {
    return;
  }
  instance.Append(mMaterial.get());
  const CModelRenderState state;
  const CModelRenderableDrawContext drawContext(&renderContext, &instance, fallback, &state, nullptr, nullptr, 1, 0);
  mModel.RenderAllNoState(context, drawContext, 0);
}

const CAABox& CLavaSurfaceSceneNode::GetBounds() const { return mBounds; }

const CTransform4f& CLavaSurfaceSceneNode::GetTransform() const { return mModel.GetTransform(); }

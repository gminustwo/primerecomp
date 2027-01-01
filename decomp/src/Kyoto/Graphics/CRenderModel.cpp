#include "Kyoto/Graphics/CRenderModel.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/NModelLod.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "rstl/algorithm.hpp"

SRenderModelLODRule::SRenderModelLODRule() : mType(kT_None) {}

SMeshLoadInformation::SMeshLoadInformation() {}

CRenderModel::CRenderModel() : mBounds(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f)) {}

CRenderModel::~CRenderModel() {}

void CRenderModel::TakeOwnership(SMeshLoadInformation&& meshes, CMaterialCache&& materials,
                                 TVertexBuffers&& vertexBuffers, TIndexBuffers&& indexBuffers,
                                 TDataSources&& dataSources, rstl::single_ptr< IModelCustomData >&& customData,
                                 const CAABox& bounds) {
  mMeshes = rstl::move(meshes.mMeshes);
  mMaterials = rstl::move(materials);
  mVertexBuffers = rstl::move(vertexBuffers);
  mIndexBuffers = rstl::move(indexBuffers);
  mDataSources = rstl::move(dataSources);
  mLods = rstl::move(meshes.mLods);
  mMeshNumbers = rstl::move(meshes.mMeshNumbers);
  mMeshClasses = rstl::move(meshes.mMeshClasses);
  mTwoSidedMeshes = rstl::move(meshes.mTwoSidedMeshes);
  mLodRule = rstl::move(meshes.mLodRule);
  mCustomData = rstl::move(customData);
  mBounds = bounds;
}

uint CRenderModel::PickLodLevel(const NModelLod::CPickParams& params, const CVector3f& center, float radiusSquared,
                                float scale) const {
  if (mLodRule.get() != nullptr) {
    switch (mLodRule->mType) {
    case SRenderModelLODRule::kT_CameraDistance:
      return PickLodLevelByCameraDistance(*mLodRule, params, center, scale);
    case SRenderModelLODRule::kT_ScreenSize:
      return PickLodLevelByScreenSize(params, center, radiusSquared);
    default:
      break;
    }
  }
  return 0;
}

uint CRenderModel::PickLodLevelByCameraDistance(const SRenderModelLODRule& rule, const NModelLod::CPickParams& params,
                                                const CVector3f& center, float scale) const {
  const float distance = ((params.GetCameraPosition() - center) * params.mDistanceScale).MagSquared() * scale;
  uint level = 0;
  while (level + 1 < mLods.size() && distance >= rule.mDistances[level + 1]) {
    ++level;
  }
  return GetBiasedLodLevel(params, level);
}

uint CRenderModel::PickLodLevelByScreenSize(const NModelLod::CPickParams& params, const CVector3f& center,
                                            float radiusSquared) const {
  uint level = 0;
  if (!params.mDistances.empty()) {
    const float distance = (params.GetCameraPosition() - center).MagSquared();
    while (level < 3 && distance >= params.mDistances[level] * radiusSquared) {
      ++level;
    }
  }
  return GetBiasedLodLevel(params, level);
}

void CRenderModel::PickLodLevels(const NModelLod::CPickParams& params, const CVector3f* centers,
                                 const float* radiiSquared, const float* scales, uchar* levels, uint count) const {
  if (mLodRule.get() == nullptr) {
    __builtin_memset(levels, 0, count);
    return;
  }
  switch (mLodRule->mType) {
  case SRenderModelLODRule::kT_CameraDistance:
    for (uint i = 0; i < count; ++i) {
      levels[i] = PickLodLevelByCameraDistance(*mLodRule, params, centers[i], scales[i]);
    }
    break;
  case SRenderModelLODRule::kT_ScreenSize:
    for (uint i = 0; i < count; ++i) {
      levels[i] = PickLodLevelByScreenSize(params, centers[i], radiiSquared[i]);
    }
    break;
  default:
    break;
  }
}

const CMaterial* CRenderModel::SetupMaterialForRenderMesh(CGraphicsDeviceContext& context, const CRenderMesh& mesh,
                                                          const CMaterialInstance& instance,
                                                          const CMaterialInstance* fallback,
                                                          EMaterialTechnique fallbackTechnique,
                                                          SMaterialDrawInfo& info) const {
  const NMaterialInstance::CMaterialInstanceResource& resource = mMaterials.GetMaterials()[mesh.GetMaterialIndex()];
  if (!resource.IsLoadedAndReady()) {
    return nullptr;
  }
  const NMaterialFormat::CMaterialResourceToken& token = resource.GetMaterialResource();
  CMaterialInstance all(instance);
  all.Append(resource.GetData());
  for (const rstl::single_ptr< CMaterialInstanceData >& data : mMaterials.GetSharedData()) {
    all.Append(data.get());
  }
  if (const CMaterial* material = CMaterialExec::ApplyMaterialWithResource(context, all, token, info)) {
    return material;
  }
  if (fallback != nullptr && fallback->HasParts() && fallback->IsReady()) {
    CMaterialInstance withFallback;
    withFallback.Append(fallback);
    withFallback.Append(&all);
    if (const CMaterial* material = CMaterialExec::ApplyMaterialWithResource(context, withFallback, token, info)) {
      return material;
    }
  }
  if (fallbackTechnique != kMT_Invalid) {
    SMaterialDrawInfo other(info);
    other.mTechnique = fallbackTechnique;
    if (const CMaterial* material = CMaterialExec::ApplyMaterialWithResource(context, all, token, other)) {
      return material;
    }
  }
  return nullptr;
}

bool CRenderModel::SetupMaterialAndRenderMesh(CGraphicsDeviceContext& context, const CRenderMesh& mesh,
                                              const CMaterialInstance& instance, const CMaterialInstance* fallback,
                                              EMaterialTechnique fallbackTechnique, SMaterialDrawInfo& info) const {
  const CMaterial* material = SetupMaterialForRenderMesh(context, mesh, instance, fallback, fallbackTechnique, info);
  if (material == nullptr) {
    return false;
  }
  if (info.IsInstanced()) {
    RenderMeshInstancedNoMaterial(context, mesh, info);
  } else {
    RenderMeshNoMaterial(context, mesh);
  }
  return material->DetachMaterial(context, info);
}

void CRenderModel::RenderMeshInstancedNoMaterial(CGraphicsDeviceContext& context, const CRenderMesh& mesh,
                                                 SMaterialDrawInfo& info) const {
  const CGraphicsVertexBufferToken& vertexBuffer = GetVertexBuffer(mesh);
  const CGraphicsIndexBufferToken& indexBuffer = GetIndexBuffer(mesh);
  bool bound = true;
  if (info.HasInstanceBuffer()) {
    if (info.mInstances.mBuffer != nullptr) {
      SVertexBufferBindLayout layout;
      layout.mBuffers[0] = SVertexBufferBindDesc(&vertexBuffer);
      layout.mBuffers[1] = info.mInstances;
      bound = context.BindVertexBuffer(layout, info.mFirstInstance);
    } else if (info.mInstances.mVertexBuffer != nullptr) {
      bound = context.BindVertexBuffer(vertexBuffer, *info.mInstances.mVertexBuffer, info.mFirstInstance);
    }
  } else {
    bound = context.BindVertexBuffer(vertexBuffer);
  }
  if (bound && context.BindIndexBuffer(indexBuffer)) {
    context.DrawInstancedIndexedPrimitives(kPrim_Triangles, mesh.GetFirstIndex(), mesh.GetIndexCount(),
                                           info.mInstanceCount);
  }
}

void CRenderModel::RenderMeshNoMaterial(CGraphicsDeviceContext& context, const CRenderMesh& mesh) const {
  const CGraphicsVertexBufferToken& vertexBuffer = GetVertexBuffer(mesh);
  const CGraphicsIndexBufferToken& indexBuffer = GetIndexBuffer(mesh);
  if (context.BindVertexBuffer(vertexBuffer) && context.BindIndexBuffer(indexBuffer)) {
    context.DrawIndexedPrimitives(kPrim_Triangles, mesh.GetFirstIndex(), mesh.GetIndexCount());
  }
}

bool CRenderModel::AnyMeshesHaveAllFlags(TMeshFlags flags) const {
  for (const CRenderMesh& mesh : mMeshes) {
    if ((flags.GetBits() & ~mesh.GetFlags().GetBits()) == 0) {
      return true;
    }
  }
  return false;
}

bool CRenderModel::ModelAllowsVertexBlend() const {
  for (const CRenderMesh& mesh : mMeshes) {
    if (mesh.GetFlags().Has(kMF_AllowsVertexBlend)) {
      return true;
    }
  }
  return false;
}

bool CRenderModel::ModelAllowsAnyLighting() const {
  for (uint i = 0; i < mMaterials.GetMaterials().size(); ++i) {
    if (mMaterials.GetMaterials()[i].GetTraits().Has(NMaterialInstance::kT_AllowsLighting)) {
      return true;
    }
  }
  return false;
}

bool CRenderModel::ModelAllowsBakedLightingProbes() const {
  for (const NMaterialInstance::CMaterialInstanceResource& material : mMaterials.GetMaterials()) {
    if (material.GetTraits().Has(NMaterialInstance::kT_AllowsLighting)) {
      return true;
    }
  }
  return false;
}

uint CRenderModel::GetBiasedLodLevel(const NModelLod::CPickParams& params, uint level) const {
  level = rstl::max_val(level + params.mBias, params.mMinLevel);
  return rstl::min_val(level, uint(mLods.size()) - 1);
}

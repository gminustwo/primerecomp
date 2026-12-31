#include "Kyoto/Graphics/CBakedLightingManager.hpp"

#include "Kyoto/Graphics/CBakedLightingContextSceneNode.hpp"
#include "Kyoto/Graphics/CBakedLightingProbeTexture.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/NBakedLighting.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Materials/CLightProbeMaterialData.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialStorageBufferData.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_more.hpp"
#include "rstl/reserved_vector.hpp"

#define NEW_LIGHTING new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(7))

static const CColor4f skDefaultModulationColor(1.f, 1.f, 1.f, 1.f);
static const float skTexelsPerUnit = 0.5f;
enum { kMaxProbes = 1024 };

// The nameless one: makes the box large enough for a node's light, and takes its transform.
static void accumulate_node(CAABox& bounds, CTransform4f& worldToProbes, const CBakedLightingContextSceneNode* node) {
  if (node == nullptr) {
    return;
  }
  if (const CBakedLightingDataStorage* const storage = node->GetStorage()) {
    if (const IBakedLightingProbeStorage* const probes = storage->GetBakedLightingProbeStorage()) {
      worldToProbes = probes->GetWorldToStorageTransform();
    }
  }
  if (!node->GetLightProbeZoneBounds().Invalid()) {
    const CAABox& zone = node->GetLightProbeZoneBounds();
    bounds.AccumulateBounds(zone.GetMinPoint());
    bounds.AccumulateBounds(zone.GetMaxPoint());
  }
  if (!node->GetLightProbeStorageBounds().Invalid()) {
    const CAABox& storage = node->GetLightProbeStorageBounds();
    bounds.AccumulateBounds(storage.GetMinPoint());
    bounds.AccumulateBounds(storage.GetMaxPoint());
  }
}

CBakedLightingManager::CBakedLightingManager()
: mPrimaryNode(nullptr)
, mProbeMaterialData(NEW_LIGHTING TMaterialInstanceData_TypedSingle< CLightProbeMaterialData >(
      skUnknownMaterialId, TMaterialFlags(), kMDI_BLPD))
, mProbeTexture(NEW_LIGHTING CBakedLightingProbeTexture())
, mModulationColor(NEW_LIGHTING TMaterialInstanceData_TypedSingle< CMaterialColorData >(
      skUnknownMaterialId, TMaterialFlags(), kMDI_BLCM, skDefaultModulationColor))
, mStoredNodesRegistered(false) {}

CBakedLightingManager::~CBakedLightingManager() {}

bool CBakedLightingManager::HasAnyData() const { return !mNodes.empty(); }

TBakedLightingContextSceneNodeHandle CBakedLightingManager::RegisterContextNode(CBakedLightingContextSceneNode& node) {
  if (mPrimaryNode == nullptr && node.IsWholeZone()) {
    mPrimaryNode = &node;
  }
  if (mProbeTexture->IsInitialized()) {
    mProbeTexture->OnRegisterContextNode(node);
  }
  const auto place = rstl::find(mNodes.begin(), mNodes.end(), static_cast< CBakedLightingContextSceneNode* >(nullptr));
  if (place != mNodes.end()) {
    *place = &node;
    return TBakedLightingContextSceneNodeHandle(place - mNodes.begin());
  }
  const int index = mNodes.size();
  rstl::reserve_more(mNodes, 1);
  mNodes.push_back(&node);
  return TBakedLightingContextSceneNodeHandle(index);
}

void CBakedLightingManager::UnRegisterContextNode(TBakedLightingContextSceneNodeHandle handle) {
  if (mProbeTexture->IsInitialized()) {
    mProbeTexture->OnUnRegisterContextNode(*mNodes[handle]);
  }
  if (mPrimaryNode == mNodes[handle]) {
    mPrimaryNode = nullptr;
  }
  mNodes[handle] = nullptr;
}

bool CBakedLightingManager::IsProbeTextureInitialized() const { return mProbeTexture->IsInitialized(); }

bool CBakedLightingManager::InitializeProbeTextureFromNode(const CBakedLightingContextSceneNode& node) {
  CAABox bounds = CAABox::skInvertedBox;
  CTransform4f worldToProbes = CTransform4f::skIdentity;
  accumulate_node(bounds, worldToProbes, &node);
  return !bounds.Invalid() && mProbeTexture->Initialize(worldToProbes, bounds, skTexelsPerUnit);
}

bool CBakedLightingManager::InitializeProbeTextureFromValues(const CTransform4f& worldToProbes, const CAABox& bounds) {
  return mProbeTexture->Initialize(worldToProbes, bounds, skTexelsPerUnit);
}

void CBakedLightingManager::Update(CGraphicsDeviceContext& context, const CTransform4f& camera,
                                   const rstl::optional_object< uchar >& group) {
  mGroup = group;
  if (!mStoredNodesRegistered && !InitializeProbeTexture()) {
    return;
  }
  mProbeTexture->Update(context, camera, mGroup);
}

bool CBakedLightingManager::InitializeProbeTexture() {
  if (mNodes.empty()) {
    return false;
  }
  if (!mProbeTexture->IsInitialized()) {
    InitializeProbeTextureFromStoredNodes();
  }
  for (const CBakedLightingContextSceneNode* const node : mNodes) {
    if (node != nullptr) {
      mProbeTexture->OnRegisterContextNode(*node);
    }
  }
  mStoredNodesRegistered = true;
  return true;
}

rstl::memory_array< CBakedLightingContextSceneNode* const > CBakedLightingManager::GetContextNodePtrs() const {
  return rstl::memory_array< CBakedLightingContextSceneNode* const >(mNodes.data(), mNodes.size());
}

CBakedLightingProbeTexture* CBakedLightingManager::BakedLightingProbeTexture() { return mProbeTexture.get(); }

const CBakedLightingProbeTexture* CBakedLightingManager::GetBakedLightingProbeTexture() const {
  return mProbeTexture.get();
}

const CMaterialInstanceData* CBakedLightingManager::GetBakedLightingProbeTextureMtrl() const {
  return mProbeTexture.get() != nullptr ? mProbeTexture->GetBakedProbeTexMaterial() : nullptr;
}

const CMaterialInstanceData* CBakedLightingManager::GetModulationColor() const { return mModulationColor.get(); }

void CBakedLightingManager::SetModulationColorOverride(const rstl::optional_object< CColor4f >& color) {
  mModulationColorOverride = color;
}

bool CBakedLightingManager::HasTextureData(uchar group) const { return GetTextureData(group) != nullptr; }

const CMaterialInstanceData* CBakedLightingManager::GetTextureData(uchar group) const {
  if (const CBakedLightingContextSceneNode* const node = FindContextNodeByGroupId(group)) {
    if (const CBakedLightingDataStorage* const storage = node->GetStorage()) {
      return storage->GetBakedLightingTextureMtrl();
    }
  }
  return nullptr;
}

const CBakedLightingContextSceneNode* CBakedLightingManager::FindContextNodeByGroupId(uchar group) const {
  for (const CBakedLightingContextSceneNode* const node : mNodes) {
    if (node != nullptr && node->GetGroup() == group) {
      return node;
    }
  }
  return nullptr;
}

bool CBakedLightingManager::HasProbeData(uchar group) const { return GetProbeData(group) != nullptr; }

const IBakedLightingProbeStorage* CBakedLightingManager::GetProbeData(uchar group) const {
  if (const CBakedLightingContextSceneNode* const node = FindContextNodeByGroupId(group)) {
    if (const CBakedLightingDataStorage* const storage = node->GetStorage()) {
      return storage->GetBakedLightingProbeStorage();
    }
  }
  return nullptr;
}

void CBakedLightingManager::EvaluateProbesStorageBuffer(CGraphicsDeviceContext& context,
                                                        const CSceneRenderBins& bins) {
  if (mProbeTexture.get() == nullptr) {
    return;
  }
  if (mProbeBuffer.get() == nullptr) {
    mProbeBuffer = CGraphicsUtil::BuildShaderStorageBuffer(
        SBuildStorageBufferParams(kMaxProbes, uint(sizeof(NLightProbe::SProbeNonlinearGPU)), CStorageBufferFlags()));
    mProbeMaterialData.reset(NEW_LIGHTING TMaterialInstanceData_TypedSingle< CMaterialStorageBufferData >(
        skUnknownMaterialId, TMaterialFlags(), kMDI_BLPD, mProbeBuffer));
  }
  rstl::reserved_vector< CVector4f, kMaxProbes > positions;
  uint index = 0;
  for (const CBakedLightingProbeBin& bin : bins.GetBakedLightProbeBinsByGroup()) {
    const uint count = uint(bin.GetPositions().size());
    for (uint i = 0; i < count; ++i, ++index) {
      CBakedLightingProbeHandle* const handle = bin.GetHandles()[i];
      if (index < kMaxProbes) {
        const CVector3f& position = bin.GetPositions()[i];
        positions.push_back(CVector4f(position.GetX(), position.GetY(), position.GetZ(), 1.f));
        handle->SetProbeIndex(index);
      } else {
        handle->SetProbeIndex(0);
      }
    }
  }
  NBakedLighting::write_probe_storage_buffer_from_probe_texture(
      context, mProbeBuffer, rstl::memory_array< const CVector4f >(positions.data(), positions.size()), *mProbeTexture);
  context.InsertBarrier(EBarrierType(4));
}

void CBakedLightingManager::UpdateLightModulationColor() {
  CColor4f& color = *mModulationColor->Color(kMDI_BLCM);
  if (NRenderDebugDefaults::skBakedLightingOverrideModulation) {
    const float scale = NRenderDebugDefaults::skBakedLightingOverrideModulationIntensity;
    color = CColor4f(scale * float(NRenderDebugDefaults::skBakedLightingOverrideModulationColorR) / 255.f,
                     scale * float(NRenderDebugDefaults::skBakedLightingOverrideModulationColorG) / 255.f,
                     scale * float(NRenderDebugDefaults::skBakedLightingOverrideModulationColorB) / 255.f, 1.f);
    return;
  }
  if (mModulationColorOverride.valid()) {
    color = *mModulationColorOverride;
    return;
  }
  const CBakedLightingContextSceneNode* node = mGroup.valid() ? FindContextNodeByGroupId(*mGroup) : nullptr;
  if (node == nullptr) {
    node = mPrimaryNode;
  }
  color = node != nullptr ? node->GetBakedLightingModulationColor() : skDefaultModulationColor;
}

CVector2i CBakedLightingManager::GetBakedLightmapTextureDimensions() const {
  if (mGroup.valid() && HasTextureData(*mGroup)) {
    if (const CMaterialInstanceData* const data = GetTextureData(*mGroup)) {
      if (const CMaterialTextureData* const texture = data->GetTextureData(kMDI_BLAT)) {
        if (const CGraphicsTextureToken* const token = texture->GetTexture()) {
          return token->GetDimensions2D();
        }
      }
    }
  }
  return CVector2i(0, 0);
}

bool CBakedLightingManager::InitializeProbeTextureFromStoredNodes() {
  CAABox bounds = CAABox::skInvertedBox;
  CTransform4f worldToProbes = CTransform4f::skIdentity;
  accumulate_node(bounds, worldToProbes, mPrimaryNode);
  if (bounds.Invalid()) {
    for (const CBakedLightingContextSceneNode* const node : mNodes) {
      accumulate_node(bounds, worldToProbes, node);
    }
  }
  return !bounds.Invalid() && mProbeTexture->Initialize(worldToProbes, bounds, skTexelsPerUnit);
}

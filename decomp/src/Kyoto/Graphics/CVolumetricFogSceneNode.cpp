#include "Kyoto/Graphics/CVolumetricFogSceneNode.hpp"

#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CRenderPass_VolumetricFog.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/NDepthFx.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/NMaterialFogParams.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/algorithm.hpp"

namespace {
struct SAddRegion {
  uint mHandle;
  SVolumetricFogCreateState mCreateState;
  SVolumetricFogRegionState mState;
};

struct SChangeRegion {
  uint mHandle;
  SVolumetricFogRegionState mState;
};

typedef TSceneNodeMsg1< NSceneNode::kM_0, SAddRegion, 'RADD' > TAddRegionMsg;
typedef TSceneNodeMsg1< NSceneNode::kM_1, uint, 'RDEL' > TRemoveRegionMsg;
typedef TSceneNodeMsg1< NSceneNode::kM_2, SChangeRegion, 'RCHG' > TChangeRegionMsg;

// Handles without a region come last.
struct SComparePriority {
  inline bool operator()(uint a, uint b) const {
    if (a == SVolumetricFogRegionData::kNoRegion) {
      return false;
    }
    if (b == SVolumetricFogRegionData::kNoRegion) {
      return true;
    }
    return mParams[a].mPriority < mParams[b].mPriority;
  }

  const SVolumetricFogRegionData::TVector< SVolumetricFogRegionParams >& mParams;
};
} // namespace

static const CAABox skBounds(CVector3f(-1.f, -1.f, -1.f), CVector3f(1.f, 1.f, 1.f));

SVolumetricFogRegionParams::SVolumetricFogRegionParams()
: mTransform(CTransform4f::skIdentity)
, mScale(1.f, 1.f, 1.f)
, x3c_(0.f, 0.f, 0.f)
, x58_(0.f)
, mPriority(1.f) {}

SVolumetricFogRegionData::SVolumetricFogRegionData() {}

SVolumetricFogRegionData::~SVolumetricFogRegionData() {}

CVolumetricFogSceneNode::CVolumetricFogSceneNode(CScene&, TNodeId id,
                                                 const CVolumetricFogSceneNodeCreateData& createData,
                                                 const rstl::ncrc_ptr< CVolumetricFogSceneNodeData >& data)
: CRenderSceneNode(id, createData, data)
, mDynamicData(data->mDynamicData)
, mPass(NEW CRenderPass_VolumetricFog)
, mAttenuation(CGraphicsUtil::BuildTexture(
      SBuildTextureParams(ETextureType(1), ETextureFormat(0x1f), EMultiSample(0),
                          SVolumetricFogDynamicData::kNumAttenuations, 1, 1, 0xff, 1, 2,
                          SBuildTextureSamplerParams::Simple(ETextureFilter(1), ETextureWrap(0), ETextureBorder(-1))))) {
}

CVolumetricFogSceneNode::~CVolumetricFogSceneNode() {}

CSceneNodeMsg CVolumetricFogSceneNode::BuildAddRegionMsg(uint handle, const SVolumetricFogCreateState& createState,
                                                         const SVolumetricFogRegionState& state) {
  const SAddRegion add = {handle, createState, state};
  return TAddRegionMsg::Build(add);
}

CSceneNodeMsg CVolumetricFogSceneNode::BuildRemoveRegionMsg(uint handle) { return TRemoveRegionMsg::Build(handle); }

CSceneNodeMsg CVolumetricFogSceneNode::BuildChangeRegionStateMsg(uint handle, const SVolumetricFogRegionState& state) {
  const SChangeRegion change = {handle, state};
  return TChangeRegionMsg::Build(change);
}

void CVolumetricFogSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (mActive) {
    mDynamicData = static_cast< CVolumetricFogSceneNodeData& >(*mData).mDynamicData;
  }
}

void CVolumetricFogSceneNode::HandleMsg(CScene& scene, const CSceneNodeMsg& msg) {
  CSceneNode::HandleMsg(scene, msg);
  switch (msg.GetMsg()) {
  case NSceneNode::kM_0: {
    const SAddRegion& add = TAddRegionMsg::Get(msg);
    const uint handle = add.mHandle;
    const uint count = uint(mRegions.mParams.size());
    if (count < handle + 1) {
      const ulong newCount = ulong(long(int(count == 0 ? 4 : count * 2)));
      mRegions.mActive.resize(newCount, false);
      mRegions.mBounds.resize(newCount, CAABox::skInvertedBox);
      mRegions.mGroupIds.resize(newCount, 0);
      mRegions.mParams.resize(newCount, SVolumetricFogRegionParams());
      mRegions.mOrder.resize(newCount, uint(SVolumetricFogRegionData::kNoRegion));
    }
    mRegions.mActive.set(handle, add.mState.mActive);
    mRegions.mBounds[handle] = add.mState.mBounds;
    mRegions.mGroupIds[handle] = add.mCreateState.mGroupId;
    // The rest comes with the next change.
    mRegions.mParams[handle].mTransform = add.mState.mTransform;
    mRegions.mParams[handle].mScale = add.mState.mScale;
    mRegions.mParams[handle].x3c_ = add.mState.x3c_;
    mRegions.mParams[handle].mDensityMap = CGraphicsUtilCache::Get()->GetDefaultFogRegionTextureVolume();
    mRegions.mParams[handle].mPriority = add.mCreateState.mPriority;
    *rstl::find(mRegions.mOrder.begin(), mRegions.mOrder.end(), uint(SVolumetricFogRegionData::kNoRegion)) = handle;
    break;
  }
  case NSceneNode::kM_1: {
    const uint handle = TRemoveRegionMsg::Get(msg);
    if (handle >= uint(mRegions.mParams.size())) {
      return;
    }
    mRegions.mActive.set(handle, false);
    mRegions.mParams[handle] = SVolumetricFogRegionParams();
    *rstl::find(mRegions.mOrder.begin(), mRegions.mOrder.end(), handle) = SVolumetricFogRegionData::kNoRegion;
    break;
  }
  case NSceneNode::kM_2: {
    const SChangeRegion& change = TChangeRegionMsg::Get(msg);
    const uint handle = change.mHandle;
    if (handle >= uint(mRegions.mParams.size())) {
      return;
    }
    mRegions.mActive.set(handle, change.mState.mActive);
    mRegions.mBounds[handle] = change.mState.mBounds;
    mRegions.mParams[handle].mTransform = change.mState.mTransform;
    mRegions.mParams[handle].mScale = change.mState.mScale;
    mRegions.mParams[handle].x3c_ = change.mState.x3c_;
    mRegions.mParams[handle].x58_ = change.mState.x60_;
    mRegions.mParams[handle].mColor = change.mState.mColor;
    mRegions.mParams[handle].x70_ = change.mState.x78_;
    return; // the order stays
  }
  default:
    return;
  }
  rstl::sort(mRegions.mOrder.begin(), mRegions.mOrder.end(), SComparePriority{mRegions.mParams});
}

uint CVolumetricFogSceneNode::GetRegionCount() const { return uint(mRegions.mParams.size()); }

void CVolumetricFogSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                            const CSceneRenderContext& renderContext,
                                                            CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  if (renderContext.mBins.GetFlags().Has(NSceneRenderContext::EFlag(9))) {
    return;
  }
  x31_2_ = true;
  if (!mPass->Initialize(renderContext)) {
    return;
  }
  bins.Flags().Set(NSceneRenderContext::kF_0, true);
  bins.Sort(kSRS_DepthFxSorted).AddSortEntry(SSceneRenderSortEntry(this, 0, -10000.f, skBounds));
  const CMaterialInstanceData* material = mPass->GetDepthFxMtrl();
  const CMaterialInstanceData* additive = mPass->GetAdditiveDepthFxMtrl();
  if (material != nullptr && additive != nullptr && material->IsReady() && additive->IsReady()) {
    bins.AddDepthFxNodeData(NDepthFx::SDepthFxData(NDepthFx::EDepthFxType(1), 2, NDepthFx::make_universal_bounds(),
                                                   *material, *additive));
  }
}

void CVolumetricFogSceneNode::RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                                     CSceneRenderContext& renderContext,
                                                     const SSceneRenderSortEntry&) const {
  if (renderContext.GetMaterialInstance() != nullptr &&
      CMaterialExec::MaterialHandleIsOfValue(renderContext.GetMaterialInstance()->GetMaterialHandle(),
                                             {NMaterialFogParams::get_function_desc().mTypeId})) {
    return;
  }

  {
    const CScopedGraphicsTextureMapper mapper(context, *mAttenuation, CGraphicsTextureToken::EMapType(1));
    if (float* values = static_cast< float* >(mapper.GetMapping().mData)) {
      for (int i = 0; i < SVolumetricFogDynamicData::kNumAttenuations; ++i) {
        values[i] = mDynamicData.mAttenuation[i];
      }
    }
  }

  const rstl::ncrc_ptr< CGraphicsTextureToken > depth = renderContext.mBuffers.x30_;
  if (depth.get() != nullptr) {
    const CCameraSceneNode& camera = *scene.GetDrawCamera();
    mPass->Generate(context, camera, renderContext, mDynamicData, mRegions, mAttenuation);
    mPass->Render(context, camera, depth, mDynamicData);
  }
}

const CAABox& CVolumetricFogSceneNode::GetBounds() const { return skBounds; }

const CTransform4f& CVolumetricFogSceneNode::GetTransform() const { return CTransform4f::skIdentity; }

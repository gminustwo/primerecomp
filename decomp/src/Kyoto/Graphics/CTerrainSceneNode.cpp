#include "Kyoto/Graphics/CTerrainSceneNode.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/CShadowDecalManager.hpp"
#include "Kyoto/Graphics/CTerrainClutterManager.hpp"
#include "Kyoto/Graphics/CTerrainClutterRenderer.hpp"
#include "Kyoto/Graphics/NRenderInstanced.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/CMaterialInstanceData_Redirect.hpp"
#include "Kyoto/Materials/CTerrainMaterialData.hpp"
#include "Kyoto/Materials/NMaterialTerrain.hpp"
#include "Kyoto/Materials/NMaterialTerrainShadowDecalStreamOut.hpp"
#include "Kyoto/Terrain/CTerrainMesh.hpp"
#include "Kyoto/Terrain/CTerrainProjectRuntime.hpp"
#include "Kyoto/Terrain/NTerrainFormat.hpp"
#include "Kyoto/Terrain/NTerrainUtils.hpp"

typedef rstl::ncrc_ptr< CMaterialInstanceData > TMaterial;

// For the near ground, where both meet and the far ground.
static void append_terrain_materials(rstl::reserved_vector< CMaterialInstance, 3 >& materials,
                                     const CMaterialInstance* base, const TMaterial& staticMaterial,
                                     const TMaterial& splatMaterial, const TMaterial& commonMaterial) {
  if (base != nullptr) {
    materials[2].Append(base);
    materials[1].Append(base);
    materials[0].Append(base);
  }
  materials[2].Append(staticMaterial.get());
  materials[2].Append(commonMaterial.get());
  materials[0].Append(splatMaterial.get());
  materials[0].Append(commonMaterial.get());
  materials[1].Append(commonMaterial.get());
  materials[1].Append(splatMaterial.get());
  materials[1].Append(staticMaterial.get());
}

// Lets go of the old one first.
static inline void take_material(TMaterial& to, rstl::single_ptr< CMaterialInstanceData > from) {
  CMaterialInstanceData* const material = from.release();
  if (to.get() == material) {
    return;
  }
  to = TMaterial();
  if (material != nullptr) {
    to = TMaterial(material);
  }
}

static inline ETextureFormat get_texture_format(NTerrainFormat::ETerrainChannelFormat format) {
  switch (format) {
  case 0:
    return ETextureFormat(6);
  case 1:
    return ETextureFormat(21);
  case 2:
    return ETextureFormat(12);
  case 3:
    return ETextureFormat(2);
  case 4:
    return ETextureFormat(32);
  case 5:
    return ETextureFormat(31);
  default:
    return ETextureFormat(-1);
  }
}

// Empty, with a layer for each level.
static inline rstl::ncrc_ptr< CGraphicsTextureToken >
build_clip_map_texture(const NTerrainFormat::STerrainChannelDescription& channel, uint dim, int levelCount) {
  SBuildTextureParams params(levelCount > 1 ? kTT_2DArray : kTT_2D, get_texture_format(channel.mFormat), kMS_1, dim,
                             dim, uint(levelCount), 0xff, 4, 0,
                             SBuildTextureSamplerParams::Simple(ETextureFilter(channel.mFormat == 1), ETextureWrap(1),
                                                                ETextureWrap(1), ETextureWrap(0), kTB_None));
  params.mMips.reserve(levelCount);
  const int size = NTerrainFormat::compute_tile_block_size(channel.mFormat, int(dim));
  for (int level = 0; level < levelCount; ++level) {
    const rstl::auto_ptr< uchar > data(NEW uchar[size]);
    CBasics::FastZeroMemory(data.get(), ulong(long(size)));
    params.mMips.push_back(STextureMip(data, ulong(long(size))));
  }
  return CGraphicsUtil::BuildTexture(params);
}

static inline TCachedToken< CGraphicsTextureToken > get_texture(IObjectStore& store, const CObjectId& texture,
                                                                const CObjectId& requester) {
  return TCachedToken< CGraphicsTextureToken >(store.GetObj(NTextureFormat::build_texture_tag(texture, requester)));
}

CTerrainSceneNode::CTerrainSceneNode(CScene& scene, TNodeId id, const CTerrainSceneNodeCreateData& createData,
                                     const rstl::ncrc_ptr< CTerrainSceneNodeData >& data)
: CRenderSceneNode(id, createData.mBase, data)
, mLevelCount(0)
, mHeightMapDim(0)
, mActiveLOD(0)
, mElemDistance(0.0f)
, mElevationMid(0.0f)
, mElevationRange(0.0f)
, mHalfDimension(0.0f)
, mImageryScale(1.0f / createData.mMaterial.mImageryDistance)
, mTerrainData(nullptr)
, mTextures(rstl::kRV_DefaultConstructAll)
, mBounds(CAABox::skInvertedBox)
, mTransform(createData.mMaterial.mTransform) {
  const STerrainMaterialCreateData& material = createData.mMaterial;
  IObjectStore& store = *material.mStore;
  const CTerrainProjectRuntime runtime(store, CObjectTag('TERR', material.mTerrain, material.mRequester, nullptr));
  const CTerrainProjectMetaData& metaData = runtime.GetMetaData();
  mElemDistance = metaData.GetElemDistance(0);
  mElevationMid = metaData.GetElevationMid();
  mElevationRange = metaData.GetElevationRange();
  mHalfDimension = metaData.GetTerrainDimension() * 0.5f;
  mLevelCount =
      NTerrainFormat::compute_clip_level_count(material.mMeshExtent, mElemDistance, metaData.GetTerrainDimension());
  BuildClipMapTextures(runtime, mLevelCount,
                       NTerrainFormat::compute_required_buffer_tile_dimension(material.mMeshExtent));
  BuildTerrainMaterials(material);
  mMesh = rstl::single_ptr< CTerrainMesh >(NEW
                                           CTerrainMesh(mLevelCount, mElemDistance, mElevationMid, mElevationRange));
  mMesh->RebuildTerrainMeshes(material.mMeshExtent);
  mMesh->RebuildBlendRange(material.mBlendExtent);
  mMesh->SetSplatBlendRange(material.mSplatBlendRange);
  mToroidalUVs.resize_uninitialized(NTerrainUtils::get_max_clip_level_count());
  if (createData.mClutter) {
    const uint maxInstances = uint(metaData.GetClutterTileMaxInstances());
    const float cullResolution = metaData.GetClutterCullResolution();
    mClutterRenderer = rstl::single_ptr< CTerrainClutterRenderer >(NEW CTerrainClutterRenderer(
        store, material.mRequester, createData.mClutter, maxInstances, cullResolution));
    scene.TerrainClutterManager().RegisterTerrainClutterNode(this);
  }
}

void CTerrainSceneNode::BuildClipMapTextures(const CTerrainProjectRuntime& runtime, int levelCount, int tileDim) {
  for (int i = 0; i < NTerrainFormat::kTCI_Max; ++i) {
    const NTerrainFormat::STerrainChannelDescription& channel =
        runtime.GetChannelDescription(NTerrainFormat::ETerrainChannelID(i));
    if (!channel.mHasBlocks || !channel.x1c_) {
      continue;
    }
    const int channelLevels = channel.mLODCount - channel.mFirstLOD;
    mTextures[i] = build_clip_map_texture(channel, uint(channel.mTileDim * tileDim),
                                          channelLevels < levelCount ? channelLevels : levelCount);
    if (i == NTerrainFormat::kTCI_0) {
      mHeightMapDim = channel.mTileDim * tileDim;
    }
  }
}

void CTerrainSceneNode::BuildTerrainMaterials(const STerrainMaterialCreateData& createData) {
  const STextureUsageInfo clampUsage(0, ETextureFilter(1), ETextureWrap(1), ETextureWrap(1), ETextureWrap(1), kTB_None);
  const STextureUsageInfo borderUsage(0, ETextureFilter(1), ETextureWrap(4), ETextureWrap(4), ETextureWrap(4),
                                      ETextureBorder(1));
  const STextureUsageInfo repeatUsage(0, ETextureFilter(1), ETextureWrap(0), ETextureWrap(0), ETextureWrap(0),
                                      kTB_None);
  IObjectStore& store = *createData.mStore;
  const CObjectId& requester = createData.mRequester;
  {
    CMaterialInstanceDataBuilder builder;
    builder.AddTextureRaw(NMaterialTerrain::get_height_map_id(), mTextures[NTerrainFormat::kTCI_0], clampUsage)
        .AddTextureToken(NMaterialTerrain::get_static_normal_id(),
                         get_texture(store, createData.mStaticNormal, requester), repeatUsage)
        .EmplaceComplexData< CTerrainMaterialData >(NMaterialTerrain::get_terrain_uniform_id());
    take_material(mCommonMaterial, builder.Finalize(NMaterialTerrain::get_function_desc().mTypeId, TMaterialFlags()));
    mTerrainData = static_cast< CTerrainMaterialData* >(
        mCommonMaterial->ComplexData(NMaterialTerrain::get_terrain_uniform_id()));
  }
  {
    CMaterialInstanceDataBuilder builder;
    builder.AddInt(NMaterialTerrain::get_render_static_geometry_id(), 1)
        .AddTextureToken(NMaterialTerrain::get_static_base_color_id(),
                         get_texture(store, createData.mStaticBaseColor, requester), borderUsage)
        .AddTextureToken(NMaterialTerrain::get_static_metal_id(),
                         get_texture(store, createData.mStaticMetal, requester), repeatUsage);
    take_material(mStaticMaterial, builder.Finalize(NMaterialTerrain::get_function_desc().mTypeId, TMaterialFlags()));
  }
  {
    CMaterialInstanceDataBuilder builder;
    builder.AddTextureRaw(NMaterialTerrain::get_splat_map_id(), mTextures[NTerrainFormat::kTCI_2])
        .AddTextureToken(NMaterialTerrain::get_splat_base_color_id(),
                         get_texture(store, createData.mSplatBaseColor, requester), clampUsage)
        .AddTextureToken(NMaterialTerrain::get_splat_normal_id(),
                         get_texture(store, createData.mSplatNormal, requester), clampUsage)
        .AddTextureToken(NMaterialTerrain::get_splat_metallic_id(),
                         get_texture(store, createData.mSplatMetallic, requester), clampUsage);
    take_material(mSplatMaterial, builder.Finalize(NMaterialTerrain::get_function_desc().mTypeId, TMaterialFlags()));
  }
}

CTerrainSceneNode::~CTerrainSceneNode() {}

void CTerrainSceneNode::RemovedFromScene(CScene& scene) {
  scene.TerrainClutterManager().UnregisterTerrainClutterNode(this);
}

void CTerrainSceneNode::RenderDecalCustom(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                          const NRenderDecal::CDecalForwardRenderCommand& command) const {
  if (!command.mBounds.DoBoundsOverlap(GetBounds())) {
    return;
  }
  const CMaterialInstanceData_Redirect decalMaterial(
      NMaterialTerrainShadowDecalStreamOut::get_function_desc().mTypeId, TMaterialFlags(),
      NMaterialTerrain::get_terrain_shadow_decal_params_id(), NRenderDecal::get_shadow_decal_stream_out_params_id(),
      *command.mMaterial);
  CMaterialInstance base;
  base.Append(&decalMaterial);
  base.Append(renderContext.mMaterialInstance);
  rstl::reserved_vector< CMaterialInstance, 3 > materials(rstl::kRV_DefaultConstructAll);
  append_terrain_materials(materials, &base, mStaticMaterial, mSplatMaterial, mCommonMaterial);
  mMesh->RenderDecalCustom(context, renderContext, materials, mTransform);
}

void CTerrainSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  CTerrainSceneNodeData& data = static_cast< CTerrainSceneNodeData& >(*mData);
  CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext();
  mTransform = data.mTerrainTransform;
  mActiveLOD = data.mActiveLOD;
  mFrustum = data.mFrustum;
  mChannelBuffers = data.mChannelBuffers;
  mDrawFlags = data.mDrawFlags;
  if (!data.mClipMap || !mChannelBuffers) {
    return;
  }
  mClipMap = *data.mClipMap;
  uint channels = 0;
  uint levels = 0;
  for (const NTerrainUtils::SLODRenderUpdate& update : data.mLODUpdates) {
    levels |= 1u << update.mLevel;
    channels |= update.mChannels;
    mToroidalUVs[update.mLevel] = update.mUVOffset;
  }
  if (channels != 0) {
    for (int level = 0; level < mLevelCount; ++level) {
      if (((levels >> level) & 1) == 0) {
        continue;
      }
      const TTerrainChannelBuffers& buffers = *mChannelBuffers;
      for (int i = 0; i < NTerrainFormat::kTCI_Max; ++i) {
        if ((channels & (1u << i)) != 0 && buffers[i] && level < buffers[i]->GetLevelCount() && mTextures[i]) {
          buffers[i]->UpdateRenderTexture(context, uint(level), *mTextures[i]);
        }
      }
    }
  }
  if (mClutterRenderer.get() != nullptr) {
    const rstl::ncrc_ptr< CTerrainChannelBuffer > clutter = (*mChannelBuffers)[NTerrainFormat::kTCI_4];
    if (clutter) {
      mClutterRenderer->UpdateInstances(context, data.mClutterInstances, data.mClutterCounts,
                                        data.mClutterInstanceCount);
    }
  }
}

void CTerrainSceneNode::ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) {
  if (mActive && CheckNodePassesQuery(query, mDrawFlags, GetBounds())) {
    result.Add(this);
  }
}

void CTerrainSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  const CVector2f& center = mClipMap.GetPosition();
  const CAABox bounds(CVector3f(center.GetX() - mHalfDimension, center.GetY() - mHalfDimension,
                                mElevationMid - mElevationRange),
                      CVector3f(center.GetX() + mHalfDimension, center.GetY() + mHalfDimension,
                                mElevationMid + mElevationRange));
  mBounds = bounds.GetTransformedAABox(mTransform);
}

void CTerrainSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                      const CSceneRenderContext& renderContext,
                                                      CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  if (mMesh->GenerateInstances(mActiveLOD, mClipMap, mFrustum, CTerrainMesh::TRenderFlags(ushort(0xffff)),
                               mTransform) <= 0) {
    return;
  }
  mTerrainData->SetClipMapPosition(mClipMap.GetPosition());
  mTerrainData->SetBaseMetersPerSample(mElemDistance);
  mTerrainData->SetClipMapScalar(1.0f / float(mHeightMapDim), mHalfDimension);
  mTerrainData->SetElevationAnchor(mElevationMid);
  mTerrainData->SetImageryValues(mImageryScale, 1.0f / mClipMap.GetHeightfieldDim());
  mTerrainData->SetBlendValues(mMesh->GetSplatBlendStart(), mMesh->GetSplatBlendRange());
  if (mClutterRenderer.get() != nullptr) {
    mTerrainData->SetClutterConstants(
        mClutterRenderer->GetClutterFadeOutSinkDistance(), mClutterRenderer->GetClutterFadeOutScale(),
        mClutterRenderer->GetClutterFadeOutDistance(), mClutterRenderer->GetClutterFadeOutRange());
  }
  for (int i = 0; i < mLevelCount; ++i) {
    mTerrainData->SetToroidalUV(i, mToroidalUVs[i]);
  }
  if (mClutterRenderer.get() != nullptr) {
    mClutterRenderer->PreRenderForContext(context);
  }
  bins.Sort(kSRS_UnsortedConcurrent).AddSortEntry(SSceneRenderSortEntry(this, mBounds));
}

void CTerrainSceneNode::RenderUnsortedEntryConcurrent(const CScene&, CGraphicsDeviceContext& context,
                                                      const CSceneRenderContext& renderContext,
                                                      const SSceneRenderSortEntry&) const {
  rstl::reserved_vector< CMaterialInstance, 3 > materials(rstl::kRV_DefaultConstructAll);
  append_terrain_materials(materials, renderContext.mMaterialInstance, mStaticMaterial, mSplatMaterial,
                           mCommonMaterial);
  if (mClutterRenderer.get() != nullptr) {
    mClutterRenderer->RenderClutterModels(context, renderContext);
  }
  mMesh->Render(context, renderContext, materials, mTransform);
  mTerrainData->SetSplatBlendDelta(mTerrainData->GetDefaultBlendDelta());
}

void CTerrainSceneNode::PrepareClutterRenderData(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext) {
  if (mClutterRenderer.get() != nullptr) {
    mClutterRenderer->GenerateStreamOutInstances(context, renderContext, mCommonMaterial, mTransform);
  }
}

void CTerrainSceneNode::RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                       const CSceneRenderContext& renderContext,
                                                       const IRenderSceneNodeCustomData* data) const {
  CRenderSceneNode::RenderUnsortedCustomConcurrent(scene, context, renderContext, data);
  if (data != nullptr && data->GetId() == NRenderDecal::CDecalForwardRenderCommand::kId) {
    RenderDecalCustom(context, renderContext, static_cast< const NRenderDecal::CDecalForwardRenderCommand& >(*data));
  }
}

void CTerrainSceneNode::RenderDepthSortedEntry(const CScene&, CGraphicsDeviceContext&, CSceneRenderContext&,
                                               const SSceneRenderSortEntry&) const {}

const CAABox& CTerrainSceneNode::GetBounds() const { return mBounds; }

const CTransform4f& CTerrainSceneNode::GetTransform() const { return mTransform; }

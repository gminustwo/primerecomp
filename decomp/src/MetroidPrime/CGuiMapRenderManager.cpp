#include "MetroidPrime/CGuiMapRenderManager.hpp"

#include "GuiSys/CGuiMapContextSceneNode.hpp"
#include "GuiSys/CGuiModelRenderCommands.hpp"
#include "GuiSys/CGuiModelSceneNode.hpp"
#include "GuiSys/SGuiMapRenderData.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsStreamBuilder.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneTonemapParams.hpp"
#include "Kyoto/Graphics/CScopedDepthRangeResetter.hpp"
#include "Kyoto/Graphics/NColorAccessibilityProduction.hpp"
#include "Kyoto/Graphics/NCustomRender.hpp"
#include "Kyoto/Graphics/NModelLod.hpp"
#include "Kyoto/Graphics/NRenderColorAccessibility.hpp"
#include "Kyoto/Graphics/NRenderTargets.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "Kyoto/Materials/NMaterialFormat.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "MetroidPrime/IGameRenderer.hpp"
#include "MetroidPrime/Materials/NMaterialGuiMap.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/new.hpp"


extern "C" float tanf(float);

using namespace NGuiMapFormat;

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
typedef rstl::ncrc_ptr< CGraphicsVertexBufferToken > TVertexBuffer;
typedef rstl::ncrc_ptr< CGraphicsIndexBufferToken > TIndexBuffer;
typedef rstl::optional_object< TCachedToken< CGraphicsTextureToken > > TTextureToken;
typedef CGraphicsStreamBuilder::ETexCoordSlot ETexCoordSlot;
typedef rstl::enum_bit_field< EClearTarget, uchar, EClearTarget(3) > TClearTargets;

static const float skEpsilon = 1e-5f;
static const int skHintIcon = 9;

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);
static CMatrix4f sModelProjection = CGraphicsMath::BuildProjectionMatrix(
    SProjectionState::BuildOrthographic(8.f, -8.f, -4.5f, 4.5f, -4096.f, 4096.f));

static inline bool are_same(const CColor4f& a, const CColor4f& b) {
  return a.GetRed() == b.GetRed() && a.GetGreen() == b.GetGreen() && a.GetBlue() == b.GetBlue() &&
         a.GetAlpha() == b.GetAlpha();
}

static inline bool is_transitioning(const SGuiMapRenderData& data) {
  return data.mTransitionLerp > 0.f && data.mTransitionLerp < 1.f;
}

static inline CVector4f with_w(const CVector3f& v, float w) { return CVector4f(v.GetX(), v.GetY(), v.GetZ(), w); }

static inline CColor4f with_alpha(const CColor4f& color, float alpha) {
  return CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), alpha);
}

static inline CVector3f get_view_direction(const CTransform4f& camera) {
  return CVector3f(-camera.Get(0, 2), -camera.Get(1, 2), -camera.Get(2, 2)).AsNormalized();
}

[[gnu::always_inline]] static inline void build_instance_buffer(CGuiMapRenderManager::SInstanceBuffer& instances,
                                                                  CGraphicsVertexComponentCollector& components) {
  SBuildVertexBufferParams params;
  params.mVertexCount = 0;
  params.x24_ = 2;
  params.mComponents = rstl::move(components.Components());
  params.mBuffers.reserve(1);
  params.mBuffers.push_back(SVertexDataBuffer(0, EBufferType(1), rstl::auto_ptr< uchar >(), 0));
  const TVertexBuffer buffer = CGraphicsTokenFactory::BuildVertexBufferToken();
  CGraphicsServerDevice::BuildVertexBufferResource(*buffer, params);
  instances.mStride = components.GetOffset(0);
  instances.mBuffer = buffer;
}

static void init_door_buffer(CGuiMapRenderManager::SInstanceBuffer& instances) {
  CGraphicsVertexComponentCollector components(4);
  components.Add(kVC_16, kVDF_Float4);
  components.Add(kVC_17, kVDF_Float4);
  components.Add(kVC_18, kVDF_Float4);
  components.Add(kVC_Color1, kVDF_Float4);
  components.MarkInstanced(1);
  components.Finalize();
  build_instance_buffer(instances, components);
}

static void init_hex_buffer(CGuiMapRenderManager::SInstanceBuffer& instances) {
  CGraphicsVertexComponentCollector components(1);
  components.Add(kVC_16, kVDF_Float4);
  components.MarkInstanced(1);
  components.Finalize();
  build_instance_buffer(instances, components);
}

template < typename TItems >
[[gnu::always_inline]] static inline void replace_instances(CGuiMapRenderManager::SInstanceBuffer& instances, const TItems& items) {
  const uint size = instances.mStride * items.size();
  rstl::auto_ptr< uchar > data(NEW uchar[size]);
  CBasics::FastZeroMemory(data.get(), size);
  CBasics::FastMemCopy(data.get(), items.data(), size);
  SVertexDataBuffer buffer(0, EBufferType(1), data, size);
  instances.mBuffer->ReplaceBuffer(buffer);
}

[[gnu::noinline]] static void upload_doors(CGuiMapRenderManager::SInstanceBuffer& instances,
                                           const rstl::vector< SDoorInstance, TGraphicsAllocator >& doors) {
  replace_instances(instances, doors);
}

[[gnu::noinline]] static void upload_hexes(CGuiMapRenderManager::SInstanceBuffer& instances,
                                           const CUniverseWorldResourceData::THexInstances& hexes) {
  replace_instances(instances, hexes);
}

static void stream_indices(CGraphicsStreamBuilder& builder, const uchar* indices, int count) {
  for (int i = 0; i < count; ++i) {
    builder.StreamIndex(indices[i]);
  }
}

static void build_hex(TIndexBuffer& indices, TVertexBuffer& vertices, bool surfaces) {
  static const uchar skSurfaces[] = {8, 7, 6,  9, 8, 6,  10, 9, 6,  11, 10, 6, 12, 11, 6, 7,  12, 6, 1,  0,  7, 8, 1, 7,
                                     2, 1, 8,  9, 2, 8,  3,  2, 9,  10, 3,  9, 4,  3, 10, 11, 4, 10, 5,  4, 11, 12, 5, 11,
                                     0, 5, 12, 7, 0, 12};
  static const uchar skOutlines[] = {0, 7, 1, 8, 2, 9, 3, 10, 4, 11, 5,  12, 0,  1,  1,  2,  2,  3,
                                     3, 4, 4, 5, 5, 0, 7, 8,  8, 9,  9,  10, 10, 11, 11, 12, 12, 7};
  const CVector3f normals[6] = {
      CVector3f(-1.f, 0.f, 1.f).AsNormalized(),  CVector3f(0.f, 0.f, 1.f).AsNormalized(),
      CVector3f(1.f, 0.f, 1.f).AsNormalized(),   CVector3f(1.f, 0.f, -1.f).AsNormalized(),
      CVector3f(0.f, 0.f, -1.f).AsNormalized(),  CVector3f(-1.f, 0.f, -1.f).AsNormalized(),
  };
  const CVector3f corner = CTransform4f::RotateZ(CRelAngle::FromRadians(1.0471976f)) * CVector3f(1.f, 0.f, 0.f);
  const float c = corner.GetX();
  const float s = corner.GetY();

  CGraphicsStreamBuilder builder;
  builder.ReserveVertexBufferSpace(13);
  builder.ReserveIndexBufferSpace(surfaces ? 0x36 : 0x24);
  for (int side = 0; side < 2; ++side) {
    const float y = side == 0 ? -1.f : 1.f;
    if (side == 1) {
      builder.StreamPosition(CVector3f(0.f, 1.f, 0.f));
      if (surfaces) {
        builder.StreamNormal(CVector3f(0.f, 1.f, 0.f));
      }
    }
    const CVector3f corners[6] = {CVector3f(-1.f, y, 0.f), CVector3f(-c, y, s), CVector3f(c, y, s),
                                  CVector3f(1.f, y, 0.f),  CVector3f(c, y, -s), CVector3f(-c, y, -s)};
    for (int i = 0; i < 6; ++i) {
      builder.StreamPosition(corners[i]);
      if (surfaces) {
        builder.StreamNormal(normals[i]);
      }
    }
  }
  if (surfaces) {
    stream_indices(builder, skSurfaces, sizeof(skSurfaces));
  } else {
    stream_indices(builder, skOutlines, sizeof(skOutlines));
  }
  indices = builder.BuildIndexBuffer(EBufferType(0));
  vertices = builder.BuildVertexBuffer(EBufferType(0));
}

CGuiMapRenderManager::SInstanceBuffer::SInstanceBuffer() : mStride(0) {}

CGuiMapRenderManager::SInstanceBuffer::~SInstanceBuffer() {}

CGuiMapRenderManager::CGuiMapRenderManager()
: x58_(nullptr)
, mIconMaterials(10)
, mState(kS_MiniMap)
, mViewDirection(kVD_0)
, mPlayerAreaIndex(-1)
, mSelectedAreaIndex(-1)
, mHintCount(0)
, mViewport(CVector2i(0, 0), CVector2i(0, 0))
, mDoorColor(1.f, 1.f, 1.f, 1.f)
, mIconTextures(10)
, mIconSizes(10, CVector4f::skZeroVector)
, mShowSelectedHex(false)
, mShowPlayerHex(false)
, mSameHex(false)
, x6b8_(1.f, 1.f, 1.f, 1.f)
, x6c8_(1.f, 1.f, 1.f, 1.f)
, x6d8_(0.f, 0.f, 0.f, 0.f)
, mPass(kMRP_Game)
, mSelectedAreaVisited(false)
, mFXAA(NEW CRenderPass_FXAA)
, mLostHealth(0.f)
, mLowHealth(0.f) {
  static const uchar skCube[] = {0, 1, 2, 2, 1, 3, 1, 5, 3, 3, 5, 7, 5, 4, 7, 7, 4, 6, 4, 2, 6, 0, 2, 4, 2, 3, 6, 6, 3, 7,
                                 4, 5, 0, 0, 5, 1, 0, 1, 1, 5, 5, 4, 4, 0, 0, 2, 1, 3, 5, 7, 4, 6, 2, 3, 3, 7, 7, 6, 6, 2};
  mLitColorMaterial = NMaterialGuiMap::build_lit_color_instance(skWhite);
  mColorMaterial = NMaterialGuiMap::build_color_instance(skWhite);
  x58_ = mColorMaterial.get();
  mColorMaterial2 = NMaterialGuiMap::build_color_instance(skWhite);
  mDoorMaterial = NMaterialGuiMap::build_doors_instance(skWhite);
  mMapMaterial = NMaterialGuiMap::build_map_instance(skWhite);
  mMapColorBlindMaterial = NMaterialGuiMap::build_map_color_blind_instance(skWhite);
  mHexOutlineMaterial = NMaterialGuiMap::build_world_hex_outline_instance();
  mHexSurfaceMaterial = NMaterialGuiMap::build_world_hex_surface_instance();
  mClearMaterial = NMaterialGuiMap::build_clear_color_and_depth_instance();
  mPlayerAreaDraws.Resize(1);
  mSelectedAreaDraws.Resize(1);

  {
    CGraphicsStreamBuilder builder;
    builder.ReserveVertexBufferSpace(4);
    for (int i = 0; i < 4; ++i) {
      builder.StreamPosition(CVector3f((i & 1) != 0 ? 1.f : -1.f, (i & 2) != 0 ? 1.f : -1.f, 0.f));
      builder.StreamTexCoord2f(ETexCoordSlot(0), CVector2f((i & 1) != 0 ? 1.f : 0.f, (i & 2) != 0 ? 1.f : 0.f));
    }
    mQuadVertices = builder.BuildVertexBuffer(EBufferType(0));
  }
  {
    CGraphicsStreamBuilder builder;
    builder.ReserveVertexBufferSpace(8);
    for (int i = 0; i < 8; ++i) {
      builder.StreamPosition(
          CVector3f((i & 1) != 0 ? 0.5f : -0.5f, (i & 2) != 0 ? 0.5f : -0.5f, (i & 4) != 0 ? 0.5f : -0.5f));
    }
    builder.ReserveIndexBufferSpace(sizeof(skCube));
    stream_indices(builder, skCube, sizeof(skCube));
    mCubeIndices = builder.BuildIndexBuffer(EBufferType(0));
    mCubeVertices = builder.BuildVertexBuffer(EBufferType(0));
  }
  init_door_buffer(x0_);
  init_door_buffer(x18_);
  build_hex(x440_, x430_, true);
  build_hex(x420_, x410_, false);
  {
    CGraphicsStreamBuilder builder;
    builder.ReserveVertexBufferSpace(4);
    for (int i = 0; i < 4; ++i) {
      builder.StreamPosition(CVector3f((i & 1) != 0 ? 1.f : -1.f, (i & 2) != 0 ? 1.f : -1.f, 0.f));
      builder.StreamTexCoord4f(ETexCoordSlot(0),
                               CVector4f((i & 1) != 0 ? 1.f : 0.f, (i & 2) != 0 ? 1.f : 0.f, 1.f, 0.f));
    }
    mScreenVertices = builder.BuildVertexBuffer(EBufferType(0));
  }
  mFrameBuffer = CGraphicsUtil::BuildEmptyFrameBuffer();
}

void CGuiMapRenderManager::SWorldIndirectIndexData::Resize(int count) {
  x0_.resize(count);
  x10_.resize(count);
  x20_.resize(count);
  x30_.resize(count);
}

CGuiMapRenderManager::~CGuiMapRenderManager() {}

static inline bool has_changes(const SGuiMapRenderData& data) {
  static uchar skAll = SGuiMapRenderData::kC_Universe | SGuiMapRenderData::kC_World;
  return (data.mChanged & skAll) != 0;
}

void CGuiMapRenderManager::RenderGame(CScene& scene, CGraphicsDeviceContext& context,
                                      const CSceneRenderContext& renderContext, ushort list) {
  mResult = TTexture();
  CGuiMapContextSceneNode* const node = static_cast< CGuiMapContextSceneNode* >(scene.FirstActiveContextNodeByListId(list));
  if (node == nullptr) {
    return;
  }
  const SGuiMapRenderData& data = node->mRenderData;
  if (data.mState == kS_MiniMap && !(__builtin_fabsf(data.xcc_) < skEpsilon) && !is_transitioning(data)) {
    GenerateMap(scene, context, *node, kMRP_Game);
  } else if (has_changes(data)) {
    Update(*node);
  }
}

void CGuiMapRenderManager::RenderHUD(CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, ushort list) {
  mResult = TTexture();
  CGuiMapContextSceneNode* const node = static_cast< CGuiMapContextSceneNode* >(scene.FirstActiveContextNodeByListId(list));
  if (node == nullptr) {
    return;
  }
  const SGuiMapRenderData& data = node->mRenderData;
  if (!(__builtin_fabsf(data.xcc_) < skEpsilon) && (data.mState != kS_MiniMap || is_transitioning(data))) {
    GenerateMap(scene, context, *node, kMRP_HUD);
  } else if (has_changes(data)) {
    Update(*node);
  }
}

static void begin_color_pass(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target) {
  CGraphicsState state;
  state.SetCullMode(kCM_None);
  state.SetBlendMode(SBlendModeState(kBM_Opaque));
  state.SetDepthMode(SDepthModeState(kDM_TestAndWrite));
  state.SetColorMask(SColorMaskState::FullColorWrite(0xff));
  state.SetScissorTest(SScissorTestState::Disabled());
  context.BindState(state);
  context.BindFrameBuffer(target);
  context.ClearTarget(TClearTargets(3));
}

void CGuiMapRenderManager::GenerateMap(CScene& scene, CGraphicsDeviceContext& context, CGuiMapContextSceneNode& node,
                                       EMapRenderPass pass) {
  if (!Update(node)) {
    return;
  }
  mPass = pass == kMRP_HUD;
  const SGuiMapRenderData& data = node.mRenderData;
  const CGraphicsState previousState(context.GetBoundState());
  const CCameraSceneNode* const camera = scene.GetDrawCamera();
  CGraphicsFrameBufferToken* const previousTarget = context.GetBoundFrameBuffer();

  TTexture colors[2];
  TTexture depth;
  const NRenderTargets::SAllocRequest colorRequest(
      NRenderTargets::SAllocDim::FullResolution(1),
      NRenderTargets::SAllocDim(data.mScreenSize.GetX(), data.mScreenSize.GetY(), 1), ETextureFormat(0xc),
      ETextureFilter(1), NRenderTargets::kAR_1);
  const NRenderTargets::SAllocRequest depthRequest(
      NRenderTargets::SAllocDim::FullResolution(1),
      NRenderTargets::SAllocDim(data.mScreenSize.GetX(), data.mScreenSize.GetY(), 1), ETextureFormat(0x11),
      ETextureFilter(0), NRenderTargets::kAR_1);
  colors[0] = NRenderTargets::alloc_target_texture_2D(colorRequest);
  colors[1] = NRenderTargets::alloc_target_texture_2D(colorRequest);
  depth = NRenderTargets::alloc_target_texture_2D(depthRequest);

  TTexture world;
  TTexture universe;
  const bool renderUniverse = ShouldRenderUniverseMap(data);
  const bool renderWorld = data.mState != kS_Universe || is_transitioning(data);
  if (renderWorld) {
    mFrameBuffer->ReplaceAttachments(colors[0], depth);
    ClearFrameBuffer(context, *mFrameBuffer, pass);
    world = RenderWorldMap(context, data, scene, *mFrameBuffer);
    context.UnBindFrameBuffer();
    if (renderUniverse) {
      mFrameBuffer->ReplaceAttachments(colors[1], TTexture());
      begin_color_pass(context, *mFrameBuffer);
      RenderMapTexture(context, data, *mScreenVertices, world, 1.f - data.mTransitionLerp);
      context.InsertBarrier(kBT_WaitFor1);
      context.UnBindFrameBuffer();
      mResult = mFrameBuffer->GetColorAttachment(0);
    } else {
      mResult = world;
    }
  }
  if (renderUniverse) {
    mFrameBuffer->ReplaceAttachments(colors[0], depth);
    ClearFrameBuffer(context, *mFrameBuffer, pass);
    universe = RenderUniverse(context, data, scene, *mFrameBuffer);
    context.UnBindFrameBuffer();
    if (renderWorld) {
      mFrameBuffer->ReplaceAttachments(colors[1], TTexture());
      context.BindFrameBuffer(*mFrameBuffer);
      RenderMapTexture(context, data, *mScreenVertices, universe, data.mTransitionLerp);
      context.InsertBarrier(kBT_WaitFor1);
      context.UnBindFrameBuffer();
      mResult = mFrameBuffer->GetColorAttachment(0);
    } else {
      mResult = universe;
    }
  }
  if (mPass == kMRP_HUD) {
    const uint target = renderWorld && renderUniverse;
    mFrameBuffer->ReplaceAttachments(colors[target], TTexture());
    RenderFXAA(context, *mFrameBuffer, colors[target ^ 1]);
  }

  context.UnBindFrameBuffer();
  if (previousTarget != nullptr) {
    context.BindFrameBuffer(*previousTarget);
  }
  context.BindExplicitState(previousState);
  context.TransformCache().BindProjectionState(camera->GetProjectionState());
  context.TransformCache().BindRetroViewToWorld(camera->GetCameraToWorld());
  UpdateMapState(data);
  mFrameBuffer->ClearAttachments();
}

static void finish_loading(TTextureToken& texture) {
  if (texture.valid()) {
    (*texture).Lock();
    if (!(*texture).TryToCache()) {
      texture.clear();
    }
  }
}

bool CGuiMapRenderManager::Update(CGuiMapContextSceneNode& node) {
  SGuiMapRenderData& data = node.mRenderData;
  if ((data.mChanged & SGuiMapRenderData::kC_Universe) != 0) {
    x6b8_ = CGraphicsMath::Linear_To_SRGB(node.xf0_);
    x6c8_ = CGraphicsMath::Linear_To_SRGB(node.x100_);
    x6d8_ = with_w(node.x110_, 1.f);
    mWorlds = rstl::move(data.mWorlds);
    x318_.resize(2);
    init_hex_buffer(x40_);
    mWorldInstances.resize(mWorlds.size());
    for (int i = 0; i < mWorlds.size(); ++i) {
      const CUniverseWorldResourceData& world = *mWorlds[i];
      init_hex_buffer(mWorldInstances[i]);
      upload_hexes(mWorldInstances[i], world.GetHexInstanceData());
    }
    for (int i = 0; i < 10; ++i) {
      {
        TTextureToken texture =
            node.mStore != nullptr && node.mIcons[i] != CObjectId::Invalid()
                ? TTextureToken(TCachedToken< CGraphicsTextureToken >(
                      node.mStore->GetObj(NTextureFormat::build_texture_tag(node.mIcons[i], CObjectId::Invalid()))))
                : TTextureToken();
        finish_loading(texture);
        mIconTextures[i] = texture;
      }
      if (mIconTextures[i].valid()) {
        mIconMaterials[i] = NMaterialGuiMap::build_icons_instance(*mIconTextures[i]);
      }
    }
    {
      TTextureToken texture =
          node.mStore != nullptr && node.mTexture != nullptr
              ? TTextureToken(TCachedToken< CGraphicsTextureToken >(node.mStore->GetObj(node.mTexture)))
              : TTextureToken();
      finish_loading(texture);
      mTexture = texture;
    }
    if (mTexture.valid()) {
      mTextureMaterial =
          NMaterialGuiMap::build_textured_untransformed_instance(*mTexture, skWhite);
    }
  }
  if ((data.mChanged & SGuiMapRenderData::kC_World) != 0) {
    rstl::single_ptr< CGuiMapResourceData > resource(rstl::move(data.mResourceData));
    rstl::single_ptr< CMappableObjectData > objects(rstl::move(data.mObjectData));
    if (objects.get() != nullptr && resource.get() != nullptr) {
      mRenderData.Init(*resource, *objects);
      const int areaCount = mRenderData.GetAreaCount();
      mVisibleAreas.reserve(areaCount);
      mAreasVisible.resize(areaCount, false);
      mAreasVisited.resize(areaCount, false);
      mPlayerAreaIndex = -1;
      mSelectedAreaIndex = -1;
      mVisitedDraws.Resize(areaCount);
      mUnvisitedDraws.Resize(areaCount);
      x480_.reserve(mRenderData.GetDoorCount());
      x490_.reserve(mRenderData.GetDoorCount());
      x470_.reserve(mRenderData.GetDoorCount());
      mIcons.reserve(mRenderData.GetIconCount());
    }
  }
  if (!data.mVisible || !mRenderData.IsValid() || data.mScreenSize.GetX() < 1 || data.mScreenSize.GetY() < 1 ||
      __builtin_fabsf(data.mCameraDistance) < skEpsilon) {
    return false;
  }

  const float aspect = float(data.mViewport.GetWidth()) / float(data.mViewport.GetHeight());
  const float distance = data.mCameraDistance > 0.f ? data.mCameraDistance : 1.f;
  const float angle = data.mCameraAngle * -(1.f / 360.f) * 6.2831855f * 0.5f + 1.5707964f;
  const float height = distance / tanf(angle);
  mProjection = SProjectionState::BuildOrthographic(aspect * height, -(aspect * height), -height, height, -10000.f, 10000.f);
  if (data.mState != kS_Universe || is_transitioning(data)) {
    UpdateWorldData(data);
  }
  if (ShouldRenderUniverseMap(data)) {
    UpdateUniverseData(data);
  }
  return true;
}

bool CGuiMapRenderManager::ShouldRenderUniverseMap(const SGuiMapRenderData& data) const {
  return data.mState == kS_Universe || (mState == kS_Universe && is_transitioning(data));
}

static void bind_screen_transforms(CGraphicsDeviceContext& context) {
  const SProjectionState projection = SProjectionState::BuildOrthographic(1.f, -1.f, -1.f, 1.f, -1.f, 1.f);
  context.TransformCache().BindProjectionState(projection);
  context.TransformCache().BindRetroViewToWorld(CTransform4f::skIdentity);
  context.TransformCache().BindModelToWorld(CTransform4f::skIdentity);
}

void CGuiMapRenderManager::ClearFrameBuffer(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                            EMapRenderPass pass) const {
  if (pass == kMRP_Game && mClearMaterial.get() != nullptr) {
    bind_screen_transforms(context);
    CGraphicsState state;
    state.SetDepthMode(SDepthModeState(kDM_Write));
    state.SetBlendMode(SBlendModeState(kBM_Opaque));
    state.SetCullMode(kCM_None);
    state.SetColorMask(SColorMaskState::FullColorWrite(0xff));
    state.SetScissorTest(SScissorTestState::Disabled());
    context.BindState(state);
    CMaterialInstance instance;
    instance.Append(mClearMaterial.get());
    context.BindFrameBuffer(target);
    CMaterialExec::DrawIndexedMesh(context, *mFrameVertices, *mFrameIndices, instance, kPrim_Triangles, 0,
                                   mFrameIndices->GetIndexCount(), kMT_ForwardRender);
    return;
  }
  begin_color_pass(context, target);
}

CGuiMapRenderManager::TTexture CGuiMapRenderManager::RenderWorldMap(CGraphicsDeviceContext& context,
                                                                    const SGuiMapRenderData& data, CScene& scene,
                                                                    CGraphicsFrameBufferToken& target) {
  context.SetViewport(data.mViewport.GetMinPoint().GetX(), data.mViewport.GetMinPoint().GetY(), data.mViewport.GetWidth(),
                      data.mViewport.GetHeight());
  const CTransform4f camera = data.mCameraOrientation.BuildTransform4f(data.mAreaPoint);
  CSceneRenderQuery query;
  query.SetFrustum(CGraphicsMath::RebuildFrustumFromState(camera, mProjection));
  CSceneRenderContext renderContext(
      scene, camera, data.mViewport, nullptr, query,
      NModelLod::BuildParamsFromProjectionAndViewport(camera, mProjection, data.mViewport), CSceneTonemapParams(),
      CSceneRenderContext::kRP_Color, NSceneRenderContext::TFlags(0x100));
  const CSceneRenderContext::CScopedMaterialPass materialPass(renderContext, kMT_ForwardRender, kMP_Unsorted);
  context.TransformCache().BindProjectionState(mProjection);
  context.TransformCache().BindRetroViewToWorld(camera);
  context.TransformCache().BindModelToWorld(CTransform4f::Translate(data.mWorldOffset));
  const CScopedDepthRangeResetter depthRange(context, 0.f, 1.f);
  if (data.mState != kS_MiniMap || is_transitioning(data)) {
    mLostHealth = data.mLostHealth;
    mLowHealth = data.mLowHealth;
    x58_ = mLitColorMaterial.get();
  } else {
    x58_ = mColorMaterial.get();
  }
  RenderFaceSurfaces(context, renderContext, data);
  RenderPathSurfaces(context, renderContext, data);
  RenderDoors(context, renderContext, data);
  RenderOutlines(context, renderContext, data);
  RenderDoorSurfaces(context, renderContext, data, kMDT_1);
  RenderIcons(context, renderContext, data);
  RenderModels(scene, context, renderContext, data);
  context.InsertBarrier(kBT_WaitFor1);
  return target.GetColorAttachment(0);
}

void CGuiMapRenderManager::RenderMapTexture(CGraphicsDeviceContext& context, const SGuiMapRenderData& data,
                                            const CGraphicsVertexBufferToken& vertices, const TTexture& texture,
                                            float alpha) const {
  static const TIndexBuffer skNoIndices;
  RenderMapTexture(context, data, vertices, skNoIndices, texture, alpha, false);
}

CGuiMapRenderManager::TTexture CGuiMapRenderManager::RenderUniverse(CGraphicsDeviceContext& context,
                                                                    const SGuiMapRenderData& data, CScene& scene,
                                                                    CGraphicsFrameBufferToken& target) {
  if (mWorlds.empty()) {
    return TTexture();
  }
  context.SetViewport(data.mViewport.GetMinPoint().GetX(), data.mViewport.GetMinPoint().GetY(), data.mViewport.GetWidth(),
                      data.mViewport.GetHeight());
  const CTransform4f camera = data.mCameraOrientation.BuildTransform4f(data.mAreaPoint);
  CSceneRenderQuery query;
  query.SetFrustum(CGraphicsMath::RebuildFrustumFromState(camera, mProjection));
  CSceneRenderContext renderContext(
      scene, camera, data.mViewport, nullptr, query,
      NModelLod::BuildParamsFromProjectionAndViewport(camera, mProjection, data.mViewport), CSceneTonemapParams(),
      CSceneRenderContext::kRP_Color, NSceneRenderContext::TFlags(0x100));
  const CSceneRenderContext::CScopedMaterialPass materialPass(renderContext, kMT_ForwardRender, kMP_Unsorted);
  CGraphicsState state;
  state.SetDepthMode(SDepthModeState(kDM_TestAndWrite));
  state.SetBlendMode(SBlendModeState(kBM_Opaque));
  state.SetCullMode(kCM_Front);
  context.BindState(state);
  context.TransformCache().BindProjectionState(mProjection);
  context.TransformCache().BindRetroViewToWorld(camera);
  context.TransformCache().BindModelToWorld(CTransform4f::skIdentity);
  const CScopedDepthRangeResetter depthRange(context, 0.f, 1.f);
  RenderWorldHexHighlights(context, data, camera);
  for (ulong i = 0; i < data.mWorldsVisited.size(); ++i) {
    if (data.mWorldsVisited[i]) {
      RenderWorldHexSurfaces(context, data, int(i), camera);
      RenderWorldHexOutlines(context, data, int(i));
    }
  }
  RenderModels(scene, context, renderContext, data);
  context.InsertBarrier(kBT_WaitFor1);
  return target.GetColorAttachment(0);
}

void CGuiMapRenderManager::RenderFXAA(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                      TTexture& texture) {
  const uint width = target.GetColorAttachment(0)->GetWidth();
  const uint height = target.GetColorAttachment(0)->GetHeight();
  const TTexture luma = NRenderTargets::alloc_target_texture_2D(NRenderTargets::SAllocRequest(
      NRenderTargets::SAllocDim::FullResolution(1), NRenderTargets::SAllocDim(width, height, 1), ETextureFormat(0),
      ETextureFilter(1), NRenderTargets::kAR_0));
  mFXAA->Render(context, NFXAA::EQuality(1), SScissorTestState::Disabled(), target, luma, texture);
}

void CGuiMapRenderManager::UpdateMapState(const SGuiMapRenderData& data) {
  if (mState != data.mState && !is_transitioning(data)) {
    mState = data.mState;
  }
}

void CGuiMapRenderManager::RenderToScreen(CScene& scene, CGraphicsDeviceContext& context,
                                          const CSceneRenderContext& renderContext, EMapRenderPass pass, ushort list) {
  const CGuiMapContextSceneNode* const node =
      static_cast< const CGuiMapContextSceneNode* >(scene.FirstActiveContextNodeByListId(list));
  if (node != nullptr && !(__builtin_fabsf(node->mRenderData.xcc_) < skEpsilon)) {
    const SGuiMapRenderData& data = node->mRenderData;
    bool draws;
    if (pass == kMRP_HUD) {
      draws = data.mState != kS_MiniMap || is_transitioning(data);
    } else {
      draws = pass == kMRP_Game && data.mState == kS_MiniMap && !is_transitioning(data);
    }
    if (draws && mResult.get() != nullptr && mFrameVertices.get() != nullptr) {
      const CCameraSceneNode* const camera = scene.GetDrawCamera();
      const CGraphicsState& state = context.GetBoundState();
      const CScopedDepthRangeResetter depthRange(context, data.x10_.GetX(), data.x10_.GetY());
      RenderMapTexture(context, data, *mFrameVertices, mFrameIndices, mResult, data.xcc_,
                       NRenderColorAccessibility::is_color_blind_render_active() &&
                           NColorAccessibilityProduction::is_color_blind_lut_valid());
      context.BindExplicitState(state);
      context.TransformCache().BindProjectionState(camera->GetProjectionState());
      context.TransformCache().BindRetroViewToWorld(camera->GetCameraToWorld());
    }
  }
  mResult = TTexture();
}

void CGuiMapRenderManager::RenderMapTexture(CGraphicsDeviceContext& context, const SGuiMapRenderData& data,
                                            const CGraphicsVertexBufferToken& vertices, const TIndexBuffer& indices,
                                            const TTexture& texture, float alpha, bool colorBlind) const {
  CMaterialInstanceData* const material = colorBlind ? mMapColorBlindMaterial.get() : mMapMaterial.get();
  if (material == nullptr || texture.get() == nullptr) {
    return;
  }
  bind_screen_transforms(context);
  CGraphicsState state;
  state.SetDepthMode(SDepthModeState(kDM_Test));
  state.SetBlendMode(SBlendModeState(kBM_Alpha));
  state.SetCullMode(kCM_None);
  context.BindState(state);
  const CColor4f color = with_alpha(data.xd8_, data.xd8_.GetAlpha() * alpha);
  CMaterialInstance instance;
  instance.Append(material);
  material->BindTextureData(NMaterialGuiMap::get_texture_sample_data_id(), texture);
  material->BindColorData(NMaterialGuiMap::get_color_data_id(), color);
  rstl::optional_object< TMaterialInstanceData_TypedSingle< CMaterialTextureTokenData > > lutData;
  if (colorBlind) {
    const TCachedToken< CGraphicsTextureToken > lut = NColorAccessibilityProduction::get_color_blind_LUT();
    const float texel = FastReciprocalF(float(lut.GetLast()->GetWidth()));
    material->BindVec4Data(NMaterialGuiMap::get_scalar_params_data_id(),
                           CVector4f(texel * 0.5f, 1.f - texel, 0.f, 0.f));
    lutData.emplace(skUnknownMaterialId, TMaterialFlags(), NMaterialGuiMap::get_color_blind_texture_data_id(), lut);
    instance.Append(&*lutData);
  }
  if (indices.get() != nullptr) {
    CMaterialExec::DrawIndexedMesh(context, vertices, *indices, instance, kPrim_Triangles, 0, indices->GetIndexCount(),
                                   kMT_ForwardRender);
  } else {
    CMaterialExec::DrawMesh(context, vertices, instance, kPrim_TriangleStrip, 0, 4, kMT_ForwardRender);
  }
  material->BindTextureData(NMaterialGuiMap::get_texture_sample_data_id(), TTexture());
}

static void add_draw(CGuiMapRenderManager::TDraws& draws, const SIndexRenderRange& range, uint vertexOffset) {
  SDrawInstancedIndexedIndirectData draw;
  draw.mIndexCount = range.mCount;
  draw.mInstanceCount = 1;
  draw.mFirstIndex = range.mFirst;
  draw.mFirstVertex = vertexOffset;
  draw.mFirstInstance = 0;
  draws.push_back(draw);
}

static void add_draws(EViewDirection direction, const CAreaRenderData& area,
                      CGuiMapRenderManager::SWorldIndirectIndexData& draws) {
  const uint vertexOffset = area.GetVertexOffset();
  add_draw(draws.x0_, area.GetRenderRange(direction, kSRT_0), vertexOffset);
  add_draw(draws.x10_, area.GetRenderRange(direction, kSRT_1), vertexOffset);
  add_draw(draws.x20_, area.GetRenderRange(kORT_0), vertexOffset);
  add_draw(draws.x30_, area.GetRenderRange(kORT_1), vertexOffset);
}

static inline void clear_draws(CGuiMapRenderManager::SWorldIndirectIndexData& draws) {
  draws.x0_.clear();
  draws.x10_.clear();
  draws.x20_.clear();
  draws.x30_.clear();
}

static inline CVector3f normalize_or_zero(const CVector3f& v) {
  const float squared = v.GetX() * v.GetX() + v.GetY() * v.GetY() + v.GetZ() * v.GetZ();
  const float scale = squared > __FLT_EPSILON__ ? FastInvSqrtF(squared) : 0.f;
  return CVector3f(v.GetX() * scale, v.GetY() * scale, v.GetZ() * scale);
}

static inline CVector3f get_edge_normal(const CVector3f& from, const CVector3f& to) {
  return normalize_or_zero(CVector3f(-(to.GetY() - from.GetY()), to.GetX() - from.GetX(), 0.f));
}

static inline void stream_frame_vertex(CGraphicsStreamBuilder& builder, const CVector3f& position, float alpha) {
  builder.StreamPosition(position);
  builder.StreamTexCoord4f(ETexCoordSlot(0),
                           CVector4f((position.GetX() + 1.f) * 0.5f, (position.GetY() + 1.f) * 0.5f, alpha, 0.f));
}

[[gnu::always_inline]] static inline void stream_frame_corner(CGraphicsStreamBuilder& builder, const CVector3f& corner, const CVector3f& a,
                                const CVector3f& middle, const CVector3f& b) {
  stream_frame_vertex(builder, corner, 1.f);
  stream_frame_vertex(builder, a + corner, 0.f);
  stream_frame_vertex(builder, middle + corner, 0.f);
  stream_frame_vertex(builder, b + corner, 0.f);
}

void CGuiMapRenderManager::UpdateWorldData(const SGuiMapRenderData& data) {
  if (!(mAreasVisible == data.mAreasVisible) || !(mAreasVisited == data.mAreasVisited) ||
      mPlayerAreaIndex != data.mPlayerAreaIndex || mSelectedAreaIndex != data.mSelectedAreaIndex ||
      !(mDoorsVisible == data.mDoorsVisible) || !(mDoorsVisited == data.mDoorsVisited) ||
      mHintCount != data.mHints.size() || !are_same(mDoorColor, data.x108_)) {
    mVisibleAreas.clear();
    mAreasVisible = data.mAreasVisible;
    mAreasVisited = data.mAreasVisited;
    mPlayerAreaIndex = data.mPlayerAreaIndex;
    mSelectedAreaIndex = data.mSelectedAreaIndex;
    clear_draws(mVisitedDraws);
    clear_draws(mUnvisitedDraws);
    clear_draws(mPlayerAreaDraws);
    clear_draws(mSelectedAreaDraws);
    mIcons.clear();
    mSelectedAreaVisited = false;
    for (int i = 0; i < mRenderData.GetAreaCount(); ++i) {
      if (!ShouldRenderArea(data, i)) {
        continue;
      }
      mVisibleAreas.push_back(i);
      const bool visited = mAreasVisited[i];
      const bool isSelected = i == data.mSelectedAreaIndex;
      const bool isPlayer = i == data.mPlayerAreaIndex;
      const CAreaRenderData& area = mRenderData.GetAreaRenderRanges(i);
      if (!isSelected && !isPlayer) {
        add_draws(mViewDirection, area, visited ? mVisitedDraws : mUnvisitedDraws);
      }
      if (isSelected) {
        mSelectedAreaVisited = visited;
        add_draws(mViewDirection, area, mSelectedAreaDraws);
      }
      if (isPlayer) {
        add_draws(mViewDirection, area, mPlayerAreaDraws);
      }
      const SObjectRenderRange& range = mRenderData.GetObjectRenderRange(area.GetRenderIndex(), kOBT_Icon);
      const int end = range.mFirst + range.mCount;
      for (int icon = range.mFirst; icon < end; ++icon) {
        mIcons.push_back(mRenderData.GetIconInstance(icon));
      }
    }
    UpdateDoorStates(data);
    mDoorsVisible = data.mDoorsVisible;
    mDoorsVisited = data.mDoorsVisited;
    mHintCount = data.mHints.size();
  }

  if (!(mViewport.GetMinPoint() == data.mViewport.GetMinPoint() && mViewport.GetMaxPoint() == data.mViewport.GetMaxPoint())) {
    static const uchar skFrameIndices[] = {12, 13, 14, 12, 14, 15, 8,  11, 13, 8, 13, 12, 8, 9, 10, 8, 10, 11,
                                           4,  7,  9,  4,  9,  8,  0,  4,  8,  0, 8,  12, 12, 15, 1, 12, 1, 0,
                                           0,  1,  2,  0,  2,  3,  0,  3,  5,  0, 5,  4,  4, 5, 6, 4, 6, 7};
    const CVector3f a(data.x24_.GetX(), data.x34_.GetX(), 1.f);
    const CVector3f b(data.x24_.GetY(), data.x34_.GetY(), 1.f);
    const CVector3f c(data.x24_.GetW(), data.x34_.GetW(), 1.f);
    const CVector3f d(data.x24_.GetZ(), data.x34_.GetZ(), 1.f);
    const CVector3f normalA = get_edge_normal(b, a);
    const CVector3f normalB = get_edge_normal(c, b);
    const CVector3f normalC = get_edge_normal(d, c);
    const CVector3f normalD = get_edge_normal(a, d);
    const CVector3f middleA = normalize_or_zero(normalA + normalD);
    const CVector3f middleB = normalize_or_zero(normalA + normalB);
    const CVector3f middleC = normalize_or_zero(normalB + normalC);
    const CVector3f middleD = normalize_or_zero(normalC + normalD);
    const float width = float(data.x44_) / float(data.mScreenSize.GetX()) * 2.f;
    const float height = float(data.x44_) / float(data.mScreenSize.GetY()) * 2.f;
    const float middle = width + (height - width) * 0.7071f;
    {
      CGraphicsStreamBuilder builder;
      builder.ReserveVertexBufferSpace(16);
      stream_frame_corner(builder, a, normalD * width, middleA * middle, normalA * height);
      stream_frame_corner(builder, b, normalA * height, middleB * middle, normalB * width);
      stream_frame_corner(builder, c, normalB * width, middleC * middle, normalC * height);
      stream_frame_corner(builder, d, normalC * height, middleD * middle, normalD * width);
      builder.ReserveIndexBufferSpace(sizeof(skFrameIndices));
      stream_indices(builder, skFrameIndices, sizeof(skFrameIndices));
      mFrameVertices = builder.BuildVertexBuffer(EBufferType(0));
      mFrameIndices = builder.BuildIndexBuffer(EBufferType(0));
    }

    for (int i = 0; i < 10; ++i) {
      const TTextureToken texture = mIconTextures[i];
      if (texture.valid()) {
        const CGraphicsTextureToken& picture = *(*texture).GetLast();
        const float height = float(picture.GetHeight()) / float(data.mViewport.GetHeight());
        const float width = float(picture.GetWidth()) / float(data.mViewport.GetWidth());
        mIconSizes[i] = CVector4f(width, height, 0.f, 0.f);
      }
    }
    mViewport = data.mViewport;
  }
}

void CGuiMapRenderManager::UpdateUniverseData(const SGuiMapRenderData& data) {
  mShowSelectedHex = false;
  mShowPlayerHex = false;
  const int selectedWorld = data.x300_[0];
  const int selectedArea = data.x300_[1];
  const int playerWorld = data.x300_[2];
  const int playerArea = data.x300_[3];
  const bool playerWorldVisited = playerWorld >= 0 && data.mWorldsVisited[playerWorld];
  mSameHex = playerArea == selectedArea && selectedWorld == playerWorld;
  mShowPlayerHex = playerWorldVisited && playerArea >= 0;
  mShowSelectedHex = selectedWorld >= 0 && selectedArea >= 0 && !mSameHex;
  if (!mShowSelectedHex && !mShowPlayerHex) {
    return;
  }
  if (mShowPlayerHex) {
    x318_[0] = mWorlds[playerWorld]->GetHexInstanceData()[playerArea];
  }
  if (mShowSelectedHex) {
    x318_[1] = mWorlds[selectedWorld]->GetHexInstanceData()[selectedArea];
  }
  replace_instances(x40_, x318_);
}

bool CGuiMapRenderManager::ShouldRenderArea(const SGuiMapRenderData& data, int area) const {
  return area >= 0 && area < data.mAreasVisible.size() && data.mAreasVisible[area];
}

void CGuiMapRenderManager::UpdateDoorStates(const SGuiMapRenderData& data) {
  x470_.clear();
  x480_.clear();
  x490_.clear();
  const bool isWorldMap = data.mState == kS_WorldMap;
  CVector3f cameraPosition;
  if (isWorldMap) {
    cameraPosition = data.mCameraOrientation.BuildTransform4f(data.mAreaPoint).GetTranslation();
  }
  for (auto it = mVisibleAreas.begin(); it != mVisibleAreas.end(); ++it) {
    const int areaIndex = *it;
    if (!data.mAreasVisited[areaIndex]) {
      bool hasHint = false;
      for (auto hint = data.mHints.begin(); hint != data.mHints.end(); ++hint) {
        if (hint->mArea == areaIndex) {
          hasHint = true;
          break;
        }
      }
      if (!hasHint) {
        continue;
      }
    }
    const bool highlighted = areaIndex == (isWorldMap ? data.mSelectedAreaIndex : data.mPlayerAreaIndex);
    const CAreaRenderData& area = mRenderData.GetAreaRenderRanges(areaIndex);
    const SObjectRenderRange& range = mRenderData.GetObjectRenderRange(area.GetRenderIndex(), kOBT_Door);
    const int end = range.mFirst + range.mCount;
    for (int door = range.mFirst; door < end; ++door) {
      const bool visited = data.mDoorsVisited[door];
      if (!data.mDoorsVisible[door] || !(highlighted || visited)) {
        continue;
      }
      const SDoorInstance& instance = mRenderData.GetDoorInstance(door);
      float distance = 0.f;
      if (isWorldMap) {
        const CVector3f offset = instance.mTransform * CVector3f(1.f, 1.f, 0.f) - cameraPosition;
        distance = offset.MagSquared();
      }
      if (highlighted) {
        SDoorInstance highlightedDoor;
        highlightedDoor.mTransform = instance.mTransform;
        highlightedDoor.mColor = visited && data.mDoorsMissile[door] ? data.xf8_ : instance.mColor;
        x490_.push_back(highlightedDoor);
      } else {
        SDoorState state;
        state.mDoor = door;
        state.mDistance = distance;
        state.mColor = data.x108_;
        x470_.push_back(state);
      }
    }
    mDoorColor = data.x108_;
  }
  if (isWorldMap) {
    rstl::sort(x470_.begin(), x470_.end(),
               [](const SDoorState& a, const SDoorState& b) { return a.mDistance > b.mDistance; });
  }
  for (auto it = x470_.begin(); it != x470_.end(); ++it) {
    SDoorInstance door;
    door.mTransform = mRenderData.GetDoorInstance(it->mDoor).mTransform;
    door.mColor = it->mColor;
    x480_.push_back(door);
  }
  upload_doors(x0_, x480_);
  upload_doors(x18_, x490_);
}

void CGuiMapRenderManager::RenderOutlines(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                          const SGuiMapRenderData& data) const {
  CGraphicsState state;
  state.SetDepthMode(SDepthModeState(kDM_TestAndWrite));
  state.SetBlendMode(SBlendModeState(kBM_Opaque));
  state.SetCullMode(kCM_None);
  state.SetLineWidth(data.mDrawDepth1);
  context.BindState(state);
  CMaterialInstance instance;
  instance.Append(renderContext.GetMaterialInstance());
  instance.Append(mColorMaterial2.get());
  RenderOutlineType(kORT_0, context, renderContext, instance, data);
  RenderOutlineType(kORT_1, context, renderContext, instance, data);
}

static inline const CGuiMapRenderManager::TDraws& get_draws(const CGuiMapRenderManager::SWorldIndirectIndexData& draws,
                                                            EOutlineRenderType type) {
  return type == kORT_0 ? draws.x20_ : draws.x30_;
}

static inline const CGuiMapRenderManager::TDraws& get_draws(const CGuiMapRenderManager::SWorldIndirectIndexData& draws,
                                                            ESurfaceRenderType type) {
  return type == kSRT_0 ? draws.x0_ : draws.x10_;
}

void CGuiMapRenderManager::RenderOutlineType(EOutlineRenderType type, CGraphicsDeviceContext& context,
                                             const CSceneRenderContext& renderContext, CMaterialInstance& instance,
                                             const SGuiMapRenderData& data) const {
  const TVertexBuffer& vertices = mRenderData.GetVertexBuffer();
  const TIndexBuffer& indices = mRenderData.GetIndexBuffer(type);
  if (vertices.get() == nullptr || indices.get() == nullptr || !context.BindVertexBuffer(*vertices) ||
      !context.BindIndexBuffer(*indices)) {
    return;
  }
  SMaterialDrawInfo info;
  info.mTechnique = renderContext.GetTechnique();
  const SGuiMapRenderData::TColors& colors = type == kORT_0 ? data.x16c_ : data.x1f4_;
  const CColor4f visited = colors[1];
  RenderGeometry(kPrim_Lines, get_draws(mVisitedDraws, type), with_alpha(visited, data.mAlphaOutlineVisited), instance,
                 info, context);
  RenderGeometry(kPrim_Lines, get_draws(mUnvisitedDraws, type), with_alpha(colors[0], data.mAlphaOutlineUnvisited),
                 instance, info, context);
  const float pulse = data.mState == kS_WorldMap ? data.mBeaconPulse : 0.f;
  const bool isSameArea = data.mPlayerAreaIndex == data.mSelectedAreaIndex;
  const bool isPulsing = !(__builtin_fabsf(data.mBeaconPulse) < skEpsilon);
  if (!isSameArea || !isPulsing) {
    RenderGeometry(kPrim_Lines, get_draws(mPlayerAreaDraws, type), CColor4f::Lerp(visited, data.x118_, data.mPulse),
                   instance, info, context);
  }
  if (!isSameArea || isPulsing) {
    const CColor4f selected = colors[mSelectedAreaVisited ? 3 : 2];
    RenderGeometry(kPrim_Lines, get_draws(mSelectedAreaDraws, type),
                   CColor4f::Add(selected, CColor4f(pulse, pulse, pulse, 0.f)), instance, info, context);
  }
}

void CGuiMapRenderManager::RenderGeometry(EPrimitive primitive, const TDraws& draws, const CColor4f& color,
                                          CMaterialInstance& instance, SMaterialDrawInfo& info,
                                          CGraphicsDeviceContext& context) const {
  if (draws.size() <= 0) {
    return;
  }
  CMaterialInstanceData* const material = primitive == kPrim_Triangles ? x58_ : mColorMaterial2.get();
  if (material == nullptr) {
    return;
  }
  material->BindColorData(NMaterialGuiMap::get_color_data_id(), color);
  const CMaterial* const applied = CMaterialExec::ApplyMaterial(context, instance, info);
  if (applied != nullptr) {
    context.DrawInstancedIndexedPrimitivesMulti(
        primitive, rstl::memory_array< const SDrawInstancedIndexedIndirectData >(draws.data(), draws.size()));
    applied->DetachMaterial(context, info);
  }
}

void CGuiMapRenderManager::RenderDoors(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                       const SGuiMapRenderData& data) const {
  CGraphicsState state;
  state.SetDepthBias(SDepthBiasState());
  state.SetCullMode(kCM_None);
  context.BindState(state);
  RenderDoorOutlines(context, renderContext, 1.f, data);
  RenderDoorSurfaces(context, renderContext, data, kMDT_0);
}

void CGuiMapRenderManager::RenderDoorOutlines(CGraphicsDeviceContext& context,
                                              const CSceneRenderContext& renderContext, float alpha,
                                              const SGuiMapRenderData& data) const {
  if (x480_.size() <= 0) {
    return;
  }
  const CVector4f scale(data.mDrawDepth2, data.mDrawDepth2, data.mDrawDepth2, 1.f);
  CGraphicsState state;
  state.SetDepthMode(SDepthModeState(kDM_Always));
  context.BindState(state);
  CMaterialInstance instance;
  instance.Append(renderContext.GetMaterialInstance());
  instance.Append(mDoorMaterial.get());
  mDoorMaterial->BindColorData(NMaterialGuiMap::get_color_data_id(), CColor4f(1.f, 1.f, 1.f, alpha));
  mDoorMaterial->BindVec4Data(NMaterialGuiMap::get_scalar_params_data_id(), scale);
  CMaterialExec::DrawIndexedInstancedMesh(context, *mCubeVertices, *mCubeIndices, *x0_.mBuffer, instance, kPrim_Lines,
                                          0x24, 0x18, 0, x480_.size(), renderContext.GetTechnique());
}

void CGuiMapRenderManager::RenderDoorSurfaces(CGraphicsDeviceContext& context,
                                              const CSceneRenderContext& renderContext, const SGuiMapRenderData& data,
                                              EMapDoorType type) const {
  int count;
  if (type == kMDT_1) {
    count = x490_.size();
  } else if (type == kMDT_0) {
    count = x480_.size();
  } else {
    return;
  }
  if (count <= 0) {
    return;
  }
  const CVector4f scale(data.mDrawDepth2, data.mDrawDepth2, data.mDrawDepth2, 1.f);
  CMaterialInstance instance;
  instance.Append(renderContext.GetMaterialInstance());
  instance.Append(mDoorMaterial.get());
  mDoorMaterial->BindColorData(NMaterialGuiMap::get_color_data_id(), CColor4f(1.f, 1.f, 1.f, 1.f));
  mDoorMaterial->BindVec4Data(NMaterialGuiMap::get_scalar_params_data_id(), scale);
  if (type == kMDT_0) {
    CGraphicsState state;
    state.SetDepthMode(SDepthModeState(kDM_TestAndWrite));
    context.BindState(state);
    CMaterialExec::DrawIndexedInstancedMesh(context, *mCubeVertices, *mCubeIndices, *x0_.mBuffer, instance,
                                            kPrim_Triangles, 0, 0x24, 0, x480_.size(), renderContext.GetTechnique());
  } else if (type == kMDT_1) {
    CGraphicsState state;
    state.SetDepthMode(SDepthModeState(kDM_Write));
    context.BindState(state);
    CMaterialExec::DrawIndexedInstancedMesh(context, *mCubeVertices, *mCubeIndices, *x18_.mBuffer, instance,
                                            kPrim_Triangles, 0, 0x24, 0, x490_.size(), renderContext.GetTechnique());
  }
}

void CGuiMapRenderManager::RenderPathSurfaces(CGraphicsDeviceContext& context,
                                              const CSceneRenderContext& renderContext,
                                              const SGuiMapRenderData& data) const {
  CGraphicsState state;
  state.SetDepthBias(SDepthBiasState(0.5f, 1.f, 0.f));
  state.SetDepthMode(SDepthModeState(kDM_TestAndWrite));
  state.SetBlendMode(SBlendModeState(kBM_Opaque));
  state.SetCullMode(kCM_None);
  context.BindState(state);
  CMaterialInstance instance;
  instance.Append(renderContext.GetMaterialInstance());
  instance.Append(x58_);
  RenderSurfaceType(kSRT_1, context, renderContext, instance, data);
}

void CGuiMapRenderManager::RenderSurfaceType(ESurfaceRenderType type, CGraphicsDeviceContext& context,
                                             const CSceneRenderContext& renderContext, CMaterialInstance& instance,
                                             const SGuiMapRenderData& data) const {
  const TVertexBuffer& vertices = mRenderData.GetVertexBuffer();
  const TIndexBuffer& indices = mRenderData.GetIndexBuffer(mViewDirection, type);
  if (vertices.get() == nullptr || indices.get() == nullptr || !context.BindVertexBuffer(*vertices) ||
      !context.BindIndexBuffer(*indices)) {
    return;
  }
  SMaterialDrawInfo info;
  info.mTechnique = renderContext.GetTechnique();
  const SGuiMapRenderData::TColors& colors = type == kSRT_0 ? data.x128_ : data.x1b0_;
  const CColor4f visited = colors[1];
  RenderGeometry(kPrim_Triangles, get_draws(mVisitedDraws, type), with_alpha(visited, data.mAlphaSurfaceVisited),
                 instance, info, context);
  RenderGeometry(kPrim_Triangles, get_draws(mUnvisitedDraws, type), with_alpha(colors[0], data.mAlphaSurfaceUnvisited),
                 instance, info, context);
  const float pulse = data.mState == kS_WorldMap ? data.mBeaconPulse : 0.f;
  const bool isSameArea = data.mPlayerAreaIndex == data.mSelectedAreaIndex;
  const bool isPulsing = !(__builtin_fabsf(pulse) < skEpsilon);
  if (!isSameArea || !isPulsing) {
    RenderGeometry(kPrim_Triangles, get_draws(mPlayerAreaDraws, type),
                   CColor4f::Add(visited, CColor4f::Scale(data.x118_, data.mPulse)), instance, info, context);
  }
  if (!isSameArea || isPulsing) {
    const CColor4f selected = colors[mSelectedAreaVisited ? 3 : 2];
    RenderGeometry(kPrim_Triangles, get_draws(mSelectedAreaDraws, type),
                   CColor4f::Add(selected, CColor4f(pulse, pulse, pulse, 0.f)), instance, info, context);
  }
}

void CGuiMapRenderManager::RenderFaceSurfaces(CGraphicsDeviceContext& context,
                                              const CSceneRenderContext& renderContext,
                                              const SGuiMapRenderData& data) const {
  CGraphicsState state;
  state.SetDepthBias(SDepthBiasState(0.5f, 1.f, 0.f));
  state.SetDepthMode(SDepthModeState(kDM_TestAndWrite));
  state.SetBlendMode(SBlendModeState(kBM_Opaque));
  state.SetCullMode(kCM_Back);
  context.BindState(state);
  if (data.mState != kS_MiniMap || is_transitioning(data)) {
    const float ambient = data.mState == kS_Universe || mState == kS_Universe
                              ? data.xd4_
                              : data.xd4_ + (1.f - data.mTransitionLerp) * (1.f - data.xd4_);
    const CTransform4f camera = data.mCameraOrientation.BuildTransform4f(data.mAreaPoint);
    mLitColorMaterial->BindVec4Data(NMaterialGuiMap::get_scalar_params_data_id(),
                                    with_w(get_view_direction(camera), ambient));
    const CVector4f refresh(data.mRefreshTime, data.x8c_, float(data.mViewport.GetHeight()), data.x98_);
    const CVector4f cellRefresh(data.x9c_, data.xa0_, data.xa4_, data.xa8_);
    const CVector4f energy(mLostHealth, mLowHealth, data.xac_, 1.f);
    mLitColorMaterial->BindVec4Data(NMaterialGuiMap::get_map_refresh_data_id(), refresh);
    mLitColorMaterial->BindVec4Data(NMaterialGuiMap::get_map_cell_refresh_data_id(), cellRefresh);
    mLitColorMaterial->BindVec4Data(NMaterialGuiMap::get_map_energy_divergence_data_id(), energy);
  }
  CMaterialInstance instance;
  instance.Append(renderContext.GetMaterialInstance());
  instance.Append(x58_);
  RenderSurfaceType(kSRT_0, context, renderContext, instance, data);
}

void CGuiMapRenderManager::RenderIcons(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                       const SGuiMapRenderData& data) const {
  if (mIcons.size() <= 0 && data.mHints.empty()) {
    return;
  }
  CGraphicsState state;
  state.SetDepthMode(SDepthModeState(kDM_Always));
  state.SetBlendMode(SBlendModeState(kBM_Alpha));
  state.SetCullMode(kCM_None);
  context.BindState(state);
  for (int i = 0; i < mIcons.size(); ++i) {
    const SIconInstance& icon = mIcons[i];
    const TTextureToken texture = mIconTextures[icon.mIcon];
    if (!texture.valid() || !data.mAreasVisited[icon.mAreaIndex]) {
      continue;
    }
    CMaterialInstanceData* const material = mIconMaterials[icon.mIcon].get();
    CMaterialInstance instance;
    instance.Append(renderContext.GetMaterialInstance());
    instance.Append(material);
    material->BindVec4Data(NMaterialGuiMap::get_sprite_position_data_id(), with_w(icon.mPosition, 1.f));
    material->BindVec4Data(NMaterialGuiMap::get_scalar_params_data_id(), mIconSizes[icon.mIcon]);
    CMaterialExec::DrawMesh(context, *mQuadVertices, instance, kPrim_TriangleStrip, 0, 4, renderContext.GetTechnique());
  }
  if (!data.mHints.empty() && mIconMaterials[skHintIcon].get() != nullptr) {
    CMaterialInstanceData* const material = mIconMaterials[skHintIcon].get();
    CMaterialInstance instance;
    instance.Append(renderContext.GetMaterialInstance());
    instance.Append(material);
    material->BindVec4Data(NMaterialGuiMap::get_scalar_params_data_id(), mIconSizes[skHintIcon]);
    for (auto it = data.mHints.begin(); it != data.mHints.end(); ++it) {
      material->BindColorData(NMaterialGuiMap::get_color_data_id(), CColor4f(1.f, 1.f, 1.f, it->mAlpha));
      material->BindVec4Data(NMaterialGuiMap::get_sprite_position_data_id(), with_w(it->mPosition, 1.f));
      CMaterialExec::DrawMesh(context, *mQuadVertices, instance, kPrim_TriangleStrip, 0, 4,
                              renderContext.GetTechnique());
    }
  }
}

void CGuiMapRenderManager::RenderModels(CScene& scene, CGraphicsDeviceContext& context,
                                        CSceneRenderContext& renderContext, const SGuiMapRenderData& data) const {
  CGraphicsState state;
  state.SetDepthMode(SDepthModeState(kDM_Always));
  state.SetBlendMode(SBlendModeState(kBM_Opaque));
  state.SetCullMode(kCM_Back);
  context.BindState(state);
  for (auto it = data.x2d8_.begin(); it != data.x2d8_.end(); ++it) {
    const CRenderSceneNode* const node = scene.GetRenderNodeByHandle(**it);
    if (node != nullptr) {
      const CGuiModelSceneNode* const model =
          static_cast< const CGuiModelSceneNode* >(scene.GetRenderNodeByHandle(**it));
      if (model != nullptr && model->IsActive()) {
        const NCustomRender::CGuiModelCommand command(*it, model->GetTransform(), model->GetFlags());
        NCustomRender::render_unsorted_custom(*node, scene, context, renderContext, &command);
      }
    }
  }
  for (auto it = data.x2e8_.begin(); it != data.x2e8_.end(); ++it) {
    const CRenderSceneNode* const node = scene.GetRenderNodeByHandle(**it);
    if (node != nullptr) {
      const CGuiModelSceneNode* const model =
          static_cast< const CGuiModelSceneNode* >(scene.GetRenderNodeByHandle(**it));
      if (model != nullptr && node->IsActive()) {
        const NCustomRender::CGuiModelProjectionCommand command(*it, sModelProjection, model->GetTransform(),
                                                                model->GetFlags());
        NCustomRender::render_unsorted_custom(*node, scene, context, renderContext, &command);
      }
    }
  }
}

void CGuiMapRenderManager::RenderScanLines(CGraphicsDeviceContext& context, const SGuiMapRenderData& data) const {
  if (!mTexture.valid()) {
    return;
  }
  CGraphicsState state;
  state.SetCullMode(kCM_None);
  state.SetBlendMode(SBlendModeState(kBM_Mode3));
  state.SetDepthMode(SDepthModeState(kDM_Always));
  state.SetColorMask(SColorMaskState::FullColorWrite(0xff));
  context.BindState(state);
  const CVector4f scale(1.f, float(data.mViewport.GetHeight()) / float((*mTexture).GetLast()->GetHeight()), 1.f, 1.f);
  const CMaterialInstance instance({static_cast< const CMaterialInstanceData* >(mTextureMaterial.get())});
  mTextureMaterial->BindVec4Data(NMaterialGuiMap::get_scalar_params_data_id(), scale);
  mTextureMaterial->BindColorData(NMaterialGuiMap::get_color_data_id(), CColor4f(0.f, 0.f, 0.f, 0.95f));
  CMaterialExec::DrawMesh(context, *mScreenVertices, instance, kPrim_TriangleStrip, 0, 4, kMT_ForwardRender);
}

void CGuiMapRenderManager::RenderWorldHexHighlights(CGraphicsDeviceContext& context, const SGuiMapRenderData& data,
                                                    const CTransform4f& transform) const {
  if (!mShowSelectedHex && !mShowPlayerHex) {
    return;
  }
  const CColor4f selectedColor = with_alpha(x6c8_, data.xd0_ * x6c8_.GetAlpha());
  CColor4f playerColor = with_alpha(x6b8_, data.xd0_ * x6b8_.GetAlpha());
  const CGraphicsVertexBufferToken& vertices = *x430_;
  const CGraphicsIndexBufferToken& indices = *x440_;
  const CGraphicsVertexBufferToken& instances = *x40_.mBuffer;
  const CVector4f view = with_w(get_view_direction(transform), data.xd4_);
  CMaterialInstance instance;
  instance.Append(mHexSurfaceMaterial.get());
  const CVector4f scale(x6d8_.GetX() + 0.5f, x6d8_.GetY() + 0.5f, x6d8_.GetZ() + 0.5f, x6d8_.GetW() + 0.f);
  mHexSurfaceMaterial->BindVec4Data(NMaterialGuiMap::get_scalar_params_data_id(), scale);
  mHexSurfaceMaterial->BindVec4Data(NMaterialGuiMap::get_sprite_position_data_id(), view);
  CGraphicsState state;
  state.SetDepthBias(SDepthBiasState(0.5f, 1.f, 0.f));
  context.BindState(state);
  if (mShowPlayerHex) {
    if (mSameHex) {
      playerColor = CColor4f::Lerp(playerColor, selectedColor, data.mPulse);
    }
    mHexSurfaceMaterial->BindColorData(NMaterialGuiMap::get_color_data_id(), playerColor);
    CMaterialExec::DrawIndexedInstancedMesh(context, vertices, indices, instances, instance, kPrim_Triangles, 0, 0x36, 0,
                                            1, kMT_ForwardRender);
  }
  if (mShowSelectedHex && !mSameHex) {
    const CColor4f color =
        CColor4f::Lerp(mWorlds[data.x300_[0]]->GetRenderColors(kURT_0).mSurface, selectedColor, data.mPulse);
    mHexSurfaceMaterial->BindColorData(NMaterialGuiMap::get_color_data_id(), color);
    CMaterialExec::DrawIndexedInstancedMesh(context, vertices, indices, instances, instance, kPrim_Triangles, 0, 0x36, 1,
                                            1, kMT_ForwardRender);
  }
  state.SetDepthBias(SDepthBiasState());
  context.BindState(state);
}

void CGuiMapRenderManager::RenderWorldHexSurfaces(CGraphicsDeviceContext& context, const SGuiMapRenderData& data,
                                                  int world, const CTransform4f& transform) const {
  const CGraphicsVertexBufferToken& instances = *mWorldInstances[world].mBuffer;
  const CUniverseWorldResourceData& resource = *mWorlds[world];
  const CGraphicsVertexBufferToken& vertices = *x430_;
  const CGraphicsIndexBufferToken& indices = *x440_;
  const int count = resource.GetHexInstanceData().size();
  const CColor4f& surface = resource.GetRenderColors(EUniverseRenderType(data.x300_[2] != world)).mSurface;
  const CColor4f color = with_alpha(surface, data.xd0_ * surface.GetAlpha());
  const CVector4f view = with_w(get_view_direction(transform), data.xd4_);
  const CVector4f refresh(data.mRefreshTime, data.x8c_, float(data.mViewport.GetHeight()), data.x98_);
  const CVector4f cellRefresh(data.x9c_, data.xa0_, data.xa4_, data.xa8_);
  const CVector4f energy(mLostHealth, mLowHealth, data.xac_, 1.f);
  CMaterialInstance instance;
  instance.Append(mHexSurfaceMaterial.get());
  mHexSurfaceMaterial->BindColorData(NMaterialGuiMap::get_color_data_id(), color);
  mHexSurfaceMaterial->BindVec4Data(NMaterialGuiMap::get_scalar_params_data_id(), x6d8_);
  mHexSurfaceMaterial->BindVec4Data(NMaterialGuiMap::get_sprite_position_data_id(), view);
  mHexSurfaceMaterial->BindVec4Data(NMaterialGuiMap::get_map_refresh_data_id(), refresh);
  mHexSurfaceMaterial->BindVec4Data(NMaterialGuiMap::get_map_cell_refresh_data_id(), cellRefresh);
  mHexSurfaceMaterial->BindVec4Data(NMaterialGuiMap::get_map_energy_divergence_data_id(), energy);
  CGraphicsState state;
  state.SetDepthBias(SDepthBiasState(0.5f, 1.f, 0.f));
  context.BindState(state);
  CMaterialExec::DrawIndexedInstancedMesh(context, vertices, indices, instances, instance, kPrim_Triangles, 0, 0x36, 0,
                                          count, kMT_ForwardRender);
  state.SetDepthBias(SDepthBiasState());
  context.BindState(state);
}

void CGuiMapRenderManager::RenderWorldHexOutlines(CGraphicsDeviceContext& context, const SGuiMapRenderData& data,
                                                  int world) const {
  CGraphicsState state;
  state.SetDepthBias(SDepthBiasState());
  state.SetLineWidth(data.mDrawDepth1);
  context.BindState(state);
  const CGraphicsVertexBufferToken& instances = *mWorldInstances[world].mBuffer;
  const CUniverseWorldResourceData& resource = *mWorlds[world];
  const CGraphicsVertexBufferToken& vertices = *x410_;
  const CGraphicsIndexBufferToken& indices = *x420_;
  const int count = resource.GetHexInstanceData().size();
  const CColor4f color = resource.GetRenderColors(EUniverseRenderType(data.x300_[2] != world)).mOutline;
  CMaterialInstance instance;
  instance.Append(mHexOutlineMaterial.get());
  mHexOutlineMaterial->BindColorData(NMaterialGuiMap::get_color_data_id(), color);
  mHexOutlineMaterial->BindVec4Data(NMaterialGuiMap::get_scalar_params_data_id(), x6d8_);
  CMaterialExec::DrawIndexedInstancedMesh(context, vertices, indices, instances, instance, kPrim_Lines, 0, 0x24, 0,
                                          count, kMT_ForwardRender);
  state.SetLineWidth(1.f);
  context.BindState(state);
}

float CGuiMapRenderManager::GetMapFrameLerp(const SGuiMapRenderData& data) const {
  if (data.mState == kS_MiniMap) {
    return is_transitioning(data) ? data.mTransitionLerp : 0.f;
  }
  if (mState != kS_MiniMap) {
    return 1.f;
  }
  return is_transitioning(data) ? data.mTransitionLerp : 1.f;
}

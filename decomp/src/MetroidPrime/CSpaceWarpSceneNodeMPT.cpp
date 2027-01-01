#include "MetroidPrime/CSpaceWarpSceneNodeMPT.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "MetroidPrime/CSpaceWarpRenderCommandMPT.hpp"
#include "MetroidPrime/Materials/NMaterialSpaceWarp.hpp"
#include "rstl/auto_ptr.hpp"

namespace {

static const int skWarpTextureSize = 32;
static const float skWarpRadius = 14.f;
static constexpr CColor4f skNoWarp(0.f, 0.f, 0.f, 1.f);

// The name is a guess.
struct SWarpVertex {
  inline void Set(float x_, float y_, float u, float v, float screenU, float screenV) {
    x = x_;
    y = y_;
    z = 0.5f;
    mWarpUv[0] = u;
    mWarpUv[1] = v;
    mScreenUv[0] = screenU;
    mScreenUv[1] = screenV;
  }

  float x;
  float y;
  float z;
  float mWarpUv[2];
  float mScreenUv[2];
};
CHECK_SIZEOF(SWarpVertex, 0x1c);

inline uchar PackDirection(float v) { return uchar(int(CMath::Clamp(0.f, v * 128.f + 128.f, 255.f))); }

} // namespace

CSpaceWarpSceneNodeMPT::CSpaceWarpSceneNodeMPT(TNodeId id, const CSpaceWarpSceneNodeMPTCreateData& createData,
                                               const rstl::ncrc_ptr< CSpaceWarpSceneNodeMPTData >& data)
: CRenderSceneNode(id, createData.mBase, data), mVertexBuffer(CGraphicsTokenFactory::BuildVertexBufferToken()) {
  mWarpTexture = BuildWarpTexture();
  InitVertexBuffer();
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(NMaterialSpaceWarp::get_mode_id(), 0)
      .AddTextureRaw(NMaterialSpaceWarp::get_screen_texture_id(), rstl::ncrc_ptr< CGraphicsTextureToken >())
      .AddTextureRaw(NMaterialSpaceWarp::get_indirect_texture_id(), mWarpTexture)
      .AddColor(NMaterialSpaceWarp::get_params_id(), skNoWarp);
  mMaterial = builder.Finalize(NMaterialSpaceWarp::get_function_desc().mTypeId, TMaterialFlags());
}

// Points away from the middle, the more so the nearer it is.
rstl::ncrc_ptr< CGraphicsTextureToken > CSpaceWarpSceneNodeMPT::BuildWarpTexture() {
  SBuildTextureParams params(kTT_2D, ETextureFormat(0x20), kMS_1, skWarpTextureSize, skWarpTextureSize, 1, 0xff, 1, 0,
                             SBuildTextureSamplerParams::Simple(ETextureFilter(1), ETextureWrap(0), kTB_None));
  params.mMips.reserve(1);
  const ulong size = skWarpTextureSize * skWarpTextureSize * sizeof(ushort);
  const rstl::auto_ptr< uchar > data(NEW uchar[size]);
  ushort* const texels = reinterpret_cast< ushort* >(data.get());
  for (int x = 0; x < skWarpTextureSize; ++x) {
    for (int y = 0; y < skWarpTextureSize; ++y) {
      CVector2f direction(float(x) - skWarpRadius, skWarpRadius - float(y));
      const float distance = direction.Magnitude();
      if (distance <= skWarpRadius) {
        if (direction.IsNormalizable()) {
          direction.Normalize();
        }
        direction *= (skWarpRadius - distance) / skWarpRadius;
      } else {
        direction = CVector2f(0.f, 0.f);
      }
      texels[y * skWarpTextureSize + x] =
          ushort(PackDirection(direction.GetX()) | PackDirection(direction.GetY()) << 8);
    }
  }
  params.mMips.push_back(STextureMip(data, size));
  return CGraphicsUtil::BuildTexture(params);
}

void CSpaceWarpSceneNodeMPT::InitVertexBuffer() {
  CGraphicsVertexComponentCollector components(3);
  components.Add(EVertexComponent(0), EVertexDataFormat(0x25));
  components.Add(EVertexComponent(5), EVertexDataFormat(0x1d));
  components.Add(EVertexComponent(6), EVertexDataFormat(0x1d));
  components.Finalize();
  SBuildVertexBufferParams params;
  params.mVertexCount = 4;
  params.x24_ = 2;
  params.mComponents = rstl::move(components.Components());
  params.mBuffers.reserve(1);
  params.mBuffers.push_back(
      SVertexDataBuffer(0, EBufferType(1), rstl::auto_ptr< uchar >(), 4 * sizeof(SWarpVertex)));
  mVertexBuffer = CGraphicsTokenFactory::BuildVertexBufferToken();
  CGraphicsServerDevice::BuildVertexBufferResource(*mVertexBuffer, params);
}

CSpaceWarpSceneNodeMPT::~CSpaceWarpSceneNodeMPT() {}

void CSpaceWarpSceneNodeMPT::RenderDepthSortedCustom(const CScene&, CGraphicsDeviceContext& context,
                                                     CSceneRenderContext&,
                                                     const IRenderSceneNodeCustomData* data) const {
  if (data == nullptr) {
    return;
  }
  const CGraphicsFrameBufferToken* const frameBuffer = context.GetBoundFrameBuffer();
  if (frameBuffer == nullptr) {
    return;
  }
  const NCustomRender::CSpaceWarpRenderCommandMPT& command =
      static_cast< const NCustomRender::CSpaceWarpRenderCommandMPT& >(*data);
  const CVector2i dimensions = frameBuffer->GetViewportDimensions();
  const CVector2f size(float(dimensions.GetX()), float(dimensions.GetY()));
  const CVector2f middle = size / 2.f;

  // The part of the picture that is bent, and where the part that is in the picture begins and ends in it.
  const float extent = size.GetX() / 640.f * 192.f;
  const float inverseExtent = 1.f / extent;
  const float half = extent * 0.5f;
  const float x = middle.GetX() * (command.mPosition.GetX() + 1.f);
  const float y = middle.GetY() * (command.mPosition.GetY() + 1.f);
  float left = x - half;
  float right = x + half;
  float top = y - half;
  float bottom = half + y;
  float leftUv = 0.f;
  float rightUv = 1.f;
  float topUv = 1.f;
  float bottomUv = 0.f;
  if (left < 0.f) {
    leftUv = inverseExtent * -left;
    left = 0.f;
  }
  if (right > size.GetX()) {
    rightUv = 1.f - inverseExtent * (right - size.GetX());
    right = size.GetX();
  }
  if (top < 0.f) {
    topUv = inverseExtent * top + 1.f;
    top = 0.f;
  }
  if (bottom > size.GetY()) {
    bottomUv = inverseExtent * (bottom - size.GetY());
    bottom = size.GetY();
  }
  left = __builtin_floorf(left + 0.5f);
  right = __builtin_floorf(right + 0.5f);
  top = __builtin_floorf(top + 0.5f);
  bottom = __builtin_floorf(bottom + 0.5f);
  const int width = int(right - left);
  const int height = int(bottom - top);
  if (width <= 0 || height <= 0) {
    return;
  }

  BuildRenderQuad(context,
                  CVector2f(left / size.GetX() * 2.f - 1.f, top / size.GetY() * 2.f - 1.f),
                  CVector2f(right / size.GetX() * 2.f - 1.f, bottom / size.GetY() * 2.f - 1.f),
                  CVector2f(leftUv, topUv), CVector2f(rightUv, bottomUv));
  const SCopyRegion region(SCopyOffset(int(left), int(top), 0), width, height, 1);
  const rstl::ncrc_ptr< CGraphicsTextureToken > picture = context.GetBoundFrameBuffer()->GetColorAttachment(0);
  const rstl::ncrc_ptr< CGraphicsTextureToken > copy =
      CGraphicsUtil::BuildTextureForRenderTarget(width, height, picture->GetFormat());
  context.CopyTextureSubregion(*picture, 0, region, *copy, 0, SCopyOffset(0, 0, 0));

  CGraphicsTransformCache& transforms = context.TransformCache();
  const CMatrix4f projection = transforms.GetViewToClip();
  const CTransform4f viewToWorld = transforms.GetRetroViewToWorld();
  transforms.BindModelToWorld(CTransform4f::skIdentity);
  transforms.BindRetroViewToWorld(CTransform4f::skIdentity);
  transforms.BindProjectionState(SProjectionState::BuildNormalizedOrthographic());
  {
    CGraphicsState state;
    state.SetDepthMode(SDepthModeState(EDepthMode(1)));
    state.SetBlendMode(SBlendModeState(EBlendMode(0)));
    state.SetCullMode(ECullMode(0));
    context.BindState(state);
  }
  mMaterial->BindTextureData(NMaterialSpaceWarp::get_screen_texture_id(), copy);
  mMaterial->BindColorData(NMaterialSpaceWarp::get_params_id(), CColor4f(command.mStrength * 0.5f, 0.f, 0.f, 0.f));
  CMaterialExec::DrawMesh(context, *mVertexBuffer, *mMaterial, EPrimitive(4), 0, 4, EMaterialTechnique(-1));
  mMaterial->BindTextureData(NMaterialSpaceWarp::get_screen_texture_id(),
                             rstl::ncrc_ptr< CGraphicsTextureToken >());
  transforms.BindRetroViewToWorld(viewToWorld);
  transforms.BindProjection(projection);
  CGraphicsState state;
  state.SetCullMode(ECullMode(2));
  context.BindState(state);
}

bool CSpaceWarpSceneNodeMPT::BuildRenderQuad(CGraphicsDeviceContext& context, const CVector2f& min,
                                             const CVector2f& max, const CVector2f& minUv,
                                             const CVector2f& maxUv) const {
  const CVector2f from = min;
  const CVector2f to = max;
  const CVector2f fromUv = minUv;
  const CVector2f toUv = maxUv;
  const CScopedGraphicsVertexBufferLocker lock(context, *mVertexBuffer, 0, CGraphicsVertexBufferToken::ELockType(2));
  if (SWarpVertex* const vertices = static_cast< SWarpVertex* >(lock.GetData())) {
    vertices[0].Set(from.GetX(), to.GetY(), 0.f, 1.f, fromUv.GetX(), toUv.GetY());
    vertices[1].Set(from.GetX(), from.GetY(), 0.f, 0.f, fromUv.GetX(), fromUv.GetY());
    vertices[2].Set(to.GetX(), to.GetY(), 1.f, 1.f, toUv.GetX(), toUv.GetY());
    vertices[3].Set(to.GetX(), from.GetY(), 1.f, 0.f, toUv.GetX(), fromUv.GetY());
  }
  return true;
}

const CAABox& CSpaceWarpSceneNodeMPT::GetBounds() const { return CAABox::skInvertedBox; }

const CTransform4f& CSpaceWarpSceneNodeMPT::GetTransform() const { return CTransform4f::skIdentity; }

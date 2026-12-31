#include "MetroidPrime/CHUDRenderJob.hpp"

#include "Kyoto/Graphics/CGraphicsDrawBuffer.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsStreamBuilder.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/CRenderJobMsg.hpp"
#include "Kyoto/Graphics/CSimpleGeomSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NRenderTargets.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/NMaterialFont.hpp"
#include "Kyoto/Materials/NMaterialSimpleColor.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Text/CFont.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

static const CColor4f kWhite(1.0f, 1.0f, 1.0f, 1.0f);

namespace NHUDRenderJob {

class ITask {
public:
  virtual ~ITask();
  virtual void Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) = 0;
};

ITask::~ITask() {}

typedef TRenderJobMsg1< 0, rstl::ncrc_ptr< ITask >, 'HUD0' > TAddTaskMsg;

// The screen's corners at -1 and 1, whatever its shape.
static inline void bind_flat_view(CGraphicsDeviceContext& device) {
  device.TransformCache().BindRetroViewToWorld(CTransform4f::skIdentity);
  device.TransformCache().BindProjectionState(SProjectionState::BuildNormalizedOrthographic());
}

// The two halves of an identity that is only touched where it must be.
static inline void scale_by(CTransform4f& xf, float x, float y) {
  if (x != 1.0f || y != 1.0f) {
    xf = CTransform4f::Scale(CVector3f(x, y, 1.0f));
  }
}
static inline void move_by(CTransform4f& xf, float x, float y) {
  if (x != 0.0f || y != 0.0f) {
    xf = CTransform4f::Translate(CVector3f(-x, y, 0.0f)) * xf;
  }
}

// Loads a texture, or forgets it.
class CTextureTask : public ITask {
public:
  enum EAction : int { kA_Resolve, kA_Remove };

  CTextureTask(IObjectStore* store, const CObjectTag& texture, EAction action);
  ~CTextureTask() override {}
  void Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) override;

private:
  IObjectStore* mStore;
  CObjectTag mTexture;
  EAction mAction;
};
CHECK_SIZEOF(CTextureTask, 0x48);

class CDrawTexturedQuadTask : public ITask {
public:
  CDrawTexturedQuadTask(const CObjectTag& texture, const CVector2f& center,
                        const rstl::optional_object< CVector2f >& size,
                        const rstl::optional_object< CRelAngle >& rotation,
                        const rstl::optional_object< CAABox2f >& coords,
                        const rstl::optional_object< CColor4f >& color, const SBlendModeState& blend);
  ~CDrawTexturedQuadTask() override {}
  void Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) override;

private:
  CObjectTag mTexture;
  CVector2f mCenter;
  rstl::optional_object< CVector2f > mSize;
  rstl::optional_object< CRelAngle > mRotation;
  rstl::optional_object< CAABox2f > mCoords; // in pixels
  rstl::optional_object< CColor4f > mColor;
  SBlendModeState mBlend;
};
CHECK_SIZEOF(CDrawTexturedQuadTask, 0xe8);

class CDrawTextTask : public ITask {
public:
  CDrawTextTask(const CFont& font, const CObjectTag& texture, const rstl::string& text, const CVector2f& position,
                const CVector2f& scale, const rstl::optional_object< CColor4f >& color);
  ~CDrawTextTask() override {}
  void Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) override;

private:
  const CFont& mFont;
  CObjectTag mTexture;
  const rstl::string& mText; // the caller's, it must still be there then
  CVector2f mPosition;
  CVector2f mScale;
  rstl::optional_object< CColor4f > mColor;
};
CHECK_SIZEOF(CDrawTextTask, 0x70);

class CDrawSolidRect : public ITask {
public:
  CDrawSolidRect(const CAABox2f& rect, const CColor4f& color, const SBlendModeState& blend);
  ~CDrawSolidRect() override {}
  void Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) override;

private:
  CAABox2f mRect;
  CColor4f mColor;
  SBlendModeState mBlend;
};
CHECK_SIZEOF(CDrawSolidRect, 0x90);

class CDrawLineTask : public ITask {
public:
  CDrawLineTask(const CVector2f& from, const CVector2f& to, const CColor4f& color);
  ~CDrawLineTask() override {}
  void Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) override;

private:
  CVector2f mFrom;
  CVector2f mTo;
  CColor4f mColor;
};
CHECK_SIZEOF(CDrawLineTask, 0x28);

class CTargetTask : public ITask {
public:
  enum EAction : int { kA_Create, kA_Remove };

  CTargetTask(int target, const CVector2i& size, EAction action);
  ~CTargetTask() override {}
  void Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) override;

private:
  int mTarget;
  CVector2i mSize;
  EAction mAction;
};
CHECK_SIZEOF(CTargetTask, 0x18);

class CClearTargetTask : public ITask {
public:
  CClearTargetTask(int target, CClearTargets what, const CColor4f& color, float depth);
  ~CClearTargetTask() override {}
  void Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) override;

private:
  int mTarget;
  CClearTargets mWhat;
  CColor4f mColor;
  float mDepth;
};
CHECK_SIZEOF(CClearTargetTask, 0x28);

class CRenderToTargetTask : public ITask {
public:
  CRenderToTargetTask(int target, const rstl::ncrc_ptr< ITask >& task);
  ~CRenderToTargetTask() override;
  void Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) override;

private:
  int mTarget;
  rstl::ncrc_ptr< ITask > mTask;
};
CHECK_SIZEOF(CRenderToTargetTask, 0x20);

// Copies what is on the screen for something else to show.
class CScreenShotToTargetTask : public ITask {
public:
  CScreenShotToTargetTask(int target, const rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >& data);
  ~CScreenShotToTargetTask() override;
  void Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) override;

private:
  int mTarget;
  rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData > mData;
};
CHECK_SIZEOF(CScreenShotToTargetTask, 0x20);

class CTargetToMainTask : public ITask {
public:
  CTargetToMainTask(int target, const CAABox2f& rect);
  ~CTargetToMainTask() override {}
  void Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) override;

private:
  int mTarget;
  CAABox2f mRect;
};
CHECK_SIZEOF(CTargetToMainTask, 0x20);

CTextureTask::CTextureTask(IObjectStore* store, const CObjectTag& texture, EAction action)
: mStore(store), mTexture(texture), mAction(action) {}

void CTextureTask::Execute(CGraphicsDeviceContext&, CHUDRenderJobContext& context) {
  if (mAction == kA_Resolve) {
    context.ResolveTextureToken(mStore, mTexture).Lock();
  } else {
    context.RemoveTextureToken(mTexture);
  }
}

CDrawTexturedQuadTask::CDrawTexturedQuadTask(const CObjectTag& texture, const CVector2f& center,
                                             const rstl::optional_object< CVector2f >& size,
                                             const rstl::optional_object< CRelAngle >& rotation,
                                             const rstl::optional_object< CAABox2f >& coords,
                                             const rstl::optional_object< CColor4f >& color,
                                             const SBlendModeState& blend)
: mTexture(texture)
, mCenter(center)
, mSize(size)
, mRotation(rotation)
, mCoords(coords)
, mColor(color)
, mBlend(blend) {}

void CDrawTexturedQuadTask::Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) {
  rstl::optional_object< TCachedToken< CGraphicsTextureToken > > token = context.FindTextureToken(mTexture);
  if (!token.valid()) {
    return;
  }
  if (!token->TryToCache()) {
    return;
  }
  const CGraphicsTextureToken* const texture = token->GetLast();
  const CColor4f& color = mColor.valid() ? *mColor : kWhite;
  rstl::optional_object< CVector2f > size = mSize;
  const float textureWidth = texture->GetWidth();
  const float textureHeight = texture->GetHeight();
  rstl::single_ptr< CMaterialInstanceData > material;
  if (mCoords.valid()) {
    if (!size.valid()) {
      const float width = mCoords->GetWidth();
      size = CVector2f(width, mCoords->GetHeight());
    }
    const float scaleX = FastReciprocalF(textureWidth);
    const float scaleY = FastReciprocalF(textureHeight);
    const float x = mCoords->GetMinPoint().GetX() * scaleX;
    const float y = mCoords->GetMinPoint().GetY() * scaleY;
    const float width = mCoords->GetWidth() * scaleX;
    material = NMaterialSimpleTexture::build_transform_texture_sample_mod_color_instance(
        *token, CVector4f(x, y, width, mCoords->GetHeight() * scaleY), color);
  } else {
    material = NMaterialSimpleTexture::build_texture_sample_mod_color_instance(*token, color);
  }
  if (material.get() == nullptr) {
    return;
  }
  const CVector2f halfSize((size.valid() ? size->GetX() : textureWidth) * 0.5f,
                           (size.valid() ? size->GetY() : textureHeight) * 0.5f);
  CTransform4f xf = CTransform4f::skIdentity;
  scale_by(xf, halfSize.GetX(), halfSize.GetY());
  if (mRotation.valid() && mRotation->AsRadians() != 0.0f) {
    const CAABox2i bounds = CGraphicsServerDevice::GetCurrentContextBounds();
    const int width = bounds.GetWidth();
    const float aspect = float(width) / float(bounds.GetHeight());
    // Turned where a step is as wide as it is high.
    xf = CTransform4f::Scale(CVector3f(aspect, 1.0f, 1.0f)) * xf;
    xf = CTransform4f::RotateZ(*mRotation) * xf;
    xf = CTransform4f::Scale(CVector3f(1.0f / aspect, 1.0f, 1.0f)) * xf;
  }
  move_by(xf, mCenter.GetX(), mCenter.GetY());
  device.TransformCache().BindModelToWorld(xf);
  bind_flat_view(device);
  CRender2D::BindStateWithBlendMode(device, mBlend);
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly(device, *material);
}

CDrawTextTask::CDrawTextTask(const CFont& font, const CObjectTag& texture, const rstl::string& text,
                             const CVector2f& position, const CVector2f& scale,
                             const rstl::optional_object< CColor4f >& color)
: mFont(font), mTexture(texture), mText(text), mPosition(position), mScale(scale), mColor(color) {}

void CDrawTextTask::Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) {
  rstl::optional_object< TCachedToken< CGraphicsTextureToken > > token = context.FindTextureToken(mTexture);
  if (!token.valid()) {
    return;
  }
  if (!token->TryToCache()) {
    return;
  }
  const CColor4f& color = mColor.valid() ? *mColor : kWhite;
  rstl::ncrc_ptr< CGraphicsVertexBufferToken > vertexBuffer;
  rstl::ncrc_ptr< CGraphicsIndexBufferToken > indexBuffer;
  int count = 0;
  {
    CGraphicsStreamBuilder vertices;
    CGraphicsStreamBuilder indices;
    float x = 0.0f;
    rstl::string::const_iterator last = mText.end();
    for (rstl::string::const_iterator it = mText.begin(); it != mText.end(); ++it) {
      const CFont::SGlyphSettings settings(uchar(*it), false, false, false, false, false);
      CFont::SGlyphInfo info;
      if (!mFont.GetGlyphInfo(settings, info)) {
        continue;
      }
      if (last != mText.end()) {
        const float kerning =
            mFont.GetKerning(CFont::SGlyphSettings(uchar(*last), false, false, false, false, false), settings);
        if (kerning != 0.0f) {
          x += kerning;
        }
      }
      if (info.mSize.GetX() != 0.0f && info.mSize.GetY() != 0.0f) {
        struct SCorner {
          CVector3f mPosition;
          CColor4f mColor;
          CVector2f mTexCoord;
        };
        const float center = x + (info.mSize.GetX() * 0.5f + info.mOffset.GetX());
        const float left = info.mSize.GetX() * 0.5f - center;
        const float right = info.mSize.GetX() * -0.5f - center;
        const float top = info.mOffset.GetY();
        const float bottom = info.mOffset.GetY() - info.mSize.GetY();
        const float uvWidth = info.mUvMax.GetX() - info.mUvMin.GetX();
        const float uvHeight = info.mUvMax.GetY() - info.mUvMin.GetY();
        const float uvLeft = info.mUvMin.GetX() + uvWidth * 0.0f;
        const float uvRight = info.mUvMin.GetX() + uvWidth;
        const float uvTop = info.mUvMin.GetY() + uvHeight;
        const float uvBottom = info.mUvMin.GetY() + uvHeight * 0.0f;
        const SCorner corners[4] = {
            {CVector3f(left, top, 0.0f), CColor4f(1.0f, 1.0f, 1.0f, 1.0f), CVector2f(uvLeft, uvTop)},
            {CVector3f(left, bottom, 0.0f), CColor4f(1.0f, 1.0f, 1.0f, 1.0f), CVector2f(uvLeft, uvBottom)},
            {CVector3f(right, top, 0.0f), CColor4f(1.0f, 1.0f, 1.0f, 1.0f), CVector2f(uvRight, uvTop)},
            {CVector3f(right, bottom, 0.0f), CColor4f(1.0f, 1.0f, 1.0f, 1.0f), CVector2f(uvRight, uvBottom)},
        };
        for (const SCorner& corner : corners) {
          vertices.StreamPosition(corner.mPosition);
          vertices.StreamColor(corner.mColor);
          vertices.StreamTexCoord2f(CGraphicsStreamBuilder::ETexCoordSlot(0), corner.mTexCoord);
        }
        const uint first = count * 4;
        indices.StreamIndex(first);
        indices.StreamIndex(first + 1);
        indices.StreamIndex(first + 2);
        indices.StreamIndex(first + 2);
        indices.StreamIndex(first + 1);
        indices.StreamIndex(first + 3);
        ++count;
      }
      x += info.mAdvance;
      last = it;
    }
    vertexBuffer = vertices.BuildVertexBuffer(EBufferType(0));
    indexBuffer = indices.BuildIndexBuffer(EBufferType(0));
  }
  const rstl::single_ptr< CMaterialInstanceData > material = NMaterialFont::build_font_instance(
      TMaterialFlags(0), color, 0, *token, NMaterialFont::TFeatureFlags(1));
  if (material.get() == nullptr) {
    return;
  }
  CTransform4f xf = CTransform4f::skIdentity;
  scale_by(xf, mScale.GetX() * 2.0f, mScale.GetY() * 2.0f);
  move_by(xf, mPosition.GetX() * 2.0f, mPosition.GetY() * 2.0f);
  device.TransformCache().BindModelToWorld(xf);
  bind_flat_view(device);
  CRender2D::BindState(device, kBM_Alpha);
  CMaterialExec::DrawIndexedMesh(device, *vertexBuffer, *indexBuffer, *material, EPrimitive(3), 0, count * 6,
                                 EMaterialTechnique(-1));
}

CDrawSolidRect::CDrawSolidRect(const CAABox2f& rect, const CColor4f& color, const SBlendModeState& blend)
: mRect(rect), mColor(color), mBlend(blend) {}

void CDrawSolidRect::Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext&) {
  const rstl::single_ptr< CMaterialInstanceData > material(
      NMaterialSimpleColor::build_color_sample_instance(mColor).release());
  __builtin_assume(material.get() != nullptr); // the game gives it back without asking
  const float halfWidth = mRect.GetWidth() * 0.5f;
  const float halfHeight = mRect.GetHeight() * 0.5f;
  const float centerX = halfWidth + mRect.GetMinPoint().GetX();
  const float centerY = halfHeight + mRect.GetMinPoint().GetY();
  device.TransformCache().BindModelToWorld(CTransform4f(halfWidth, 0.0f, 0.0f, -centerX, 0.0f, halfHeight, 0.0f,
                                                        centerY, 0.0f, 0.0f, 1.0f, 0.0f));
  bind_flat_view(device);
  CRender2D::BindStateWithBlendMode(device, mBlend);
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionOnly(device, *material);
}

CDrawLineTask::CDrawLineTask(const CVector2f& from, const CVector2f& to, const CColor4f& color)
: mFrom(from), mTo(to), mColor(color) {}

void CDrawLineTask::Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext&) {
  CGraphicsDrawBuffer buffer;
  buffer.BeginBatch(CGraphicsDrawBuffer::kBP_Lines);
  buffer.SubmitVertex(CVector3f(-mFrom.GetX(), mFrom.GetY(), 0.0f), mColor);
  buffer.SubmitVertex(CVector3f(-mTo.GetX(), mTo.GetY(), 0.0f), mColor);
  buffer.EndBatch();
  bind_flat_view(device);
  CGraphicsDrawBufferExec().DrawBuffer(device, buffer, CTransform4f::skIdentity);
}

CTargetTask::CTargetTask(int target, const CVector2i& size, EAction action)
: mTarget(target), mSize(size), mAction(action) {}

void CTargetTask::Execute(CGraphicsDeviceContext&, CHUDRenderJobContext& context) {
  if (mAction == kA_Create) {
    context.CreateTargetTexture(mTarget, mSize);
  } else {
    context.RemoveTargetTexture(mTarget);
  }
}

CClearTargetTask::CClearTargetTask(int target, CClearTargets what, const CColor4f& color, float depth)
: mTarget(target), mWhat(what), mColor(color), mDepth(depth) {}

void CClearTargetTask::Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) {
  if (mWhat.GetBits() == 0) {
    return;
  }
  CGraphicsFrameBufferToken* const target = context.FindTargetTexture(mTarget);
  if (target == nullptr) {
    return;
  }
  device.BindFrameBuffer(*target);
  CGraphicsState state;
  if (mWhat.Has(kCT_Color)) {
    state.SetClearColor(mColor);
  }
  if (mWhat.Has(kCT_Depth)) {
    state.SetClearDepth(mDepth);
  }
  device.BindState(state);
  device.ClearTarget(mWhat);
  device.UnBindFrameBuffer();
}

CRenderToTargetTask::CRenderToTargetTask(int target, const rstl::ncrc_ptr< ITask >& task)
: mTarget(target), mTask(task) {}

CRenderToTargetTask::~CRenderToTargetTask() {}

void CRenderToTargetTask::Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) {
  CGraphicsFrameBufferToken* const target = context.FindTargetTexture(mTarget);
  if (target != nullptr) {
    CRender2D::SetupTransforms(device.TransformCache());
    device.BindFrameBuffer(*target);
    mTask->Execute(device, context);
    device.UnBindFrameBuffer();
  }
}

CScreenShotToTargetTask::CScreenShotToTargetTask(int target,
                                                 const rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >& data)
: mTarget(target), mData(data) {}

CScreenShotToTargetTask::~CScreenShotToTargetTask() {}

void CScreenShotToTargetTask::Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) {
  const CGraphicsFrameBufferToken* const screen = CGraphicsServerDevice::GetCurrentContextFrameBuffer().get();
  if (screen == nullptr) {
    return;
  }
  const int width = screen->GetViewport().GetWidth();
  context.CreateTargetTexture(mTarget, CVector2i(width, screen->GetViewport().GetHeight()));
  const CGraphicsFrameBufferToken* const target = context.FindTargetTexture(mTarget);
  if (target != nullptr) {
    device.CopyTexture(*screen->GetColorAttachment(0), 0, 0, *target->GetColorAttachment(0), 0, 0);
    mData->mTextureToken = target->GetColorAttachment(0);
  }
}

CTargetToMainTask::CTargetToMainTask(int target, const CAABox2f& rect) : mTarget(target), mRect(rect) {}

void CTargetToMainTask::Execute(CGraphicsDeviceContext& device, CHUDRenderJobContext& context) {
  CGraphicsFrameBufferToken* const screen = NRenderTargets::get_main_frame_buffer().get();
  if (screen == nullptr) {
    return;
  }
  const CGraphicsFrameBufferToken* const target = context.FindTargetTexture(mTarget);
  if (target == nullptr) {
    return;
  }
  device.BindFrameBuffer(*screen);
  const float halfWidth = mRect.GetWidth() * 0.5f;
  const float halfHeight = mRect.GetHeight() * 0.5f;
  const float centerX = halfWidth + mRect.GetMinPoint().GetX();
  const float centerY = halfHeight + mRect.GetMinPoint().GetY();
  const float scaleX = FastReciprocalF(halfWidth);
  const float scaleY = FastReciprocalF(halfHeight);
  device.TransformCache().BindModelToWorld(CTransform4f(scaleX, 0.0f, 0.0f, -centerX * scaleX, 0.0f, scaleY, 0.0f,
                                                        -centerY * scaleY, 0.0f, 0.0f, 1.0f, 0.0f));
  bind_flat_view(device);
  {
    const rstl::single_ptr< CMaterialInstanceData > material =
        NMaterialSimpleTexture::build_texture_sample_instance(target->GetColorAttachment(0));
    CRender2D::BindStateWithBlendMode(device, SBlendModeState(kBM_Opaque));
    CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly(device, *material);
  }
  device.UnBindFrameBuffer();
}

CRenderJobMsg make_add_task_msg(const rstl::ncrc_ptr< ITask >& task) { return TAddTaskMsg::Build(task); }

rstl::ncrc_ptr< ITask > make_resolve_texture_task(IObjectStore* store, const CObjectTag& texture) {
  return rstl::ncrc_ptr< ITask >(NEW CTextureTask(store, texture, CTextureTask::kA_Resolve));
}

rstl::ncrc_ptr< ITask > make_remove_texture_task(const CObjectTag& texture) {
  return rstl::ncrc_ptr< ITask >(NEW CTextureTask(nullptr, texture, CTextureTask::kA_Remove));
}

rstl::ncrc_ptr< ITask > make_draw_textured_quad_task(const CObjectTag& texture, const CVector2f& center,
                                                     const rstl::optional_object< CVector2f >& size,
                                                     const rstl::optional_object< CRelAngle >& rotation,
                                                     const rstl::optional_object< CAABox2f >& coords,
                                                     const rstl::optional_object< CColor4f >& color,
                                                     const SBlendModeState& blend) {
  return rstl::ncrc_ptr< ITask >(
      NEW CDrawTexturedQuadTask(texture, center, size, rotation, coords, color, blend));
}

rstl::ncrc_ptr< ITask > make_draw_text_task(const CFont& font, const CObjectTag& texture, const rstl::string& text,
                                            const CVector2f& position, const CVector2f& scale,
                                            const rstl::optional_object< CColor4f >& color) {
  return rstl::ncrc_ptr< ITask >(NEW CDrawTextTask(font, texture, text, position, scale, color));
}

rstl::ncrc_ptr< ITask > make_draw_solid_rect_task(const CAABox2f& rect, const CColor4f& color,
                                                  const SBlendModeState& blend) {
  return rstl::ncrc_ptr< ITask >(NEW CDrawSolidRect(rect, color, blend));
}

rstl::ncrc_ptr< ITask > make_draw_line_task(const CVector2f& from, const CVector2f& to, const CColor4f& color) {
  return rstl::ncrc_ptr< ITask >(NEW CDrawLineTask(from, to, color));
}

rstl::ncrc_ptr< ITask > make_create_target_task(int target, const CVector2i& size) {
  return rstl::ncrc_ptr< ITask >(NEW CTargetTask(target, size, CTargetTask::kA_Create));
}

rstl::ncrc_ptr< ITask > make_remove_target_task(int target) {
  return rstl::ncrc_ptr< ITask >(NEW CTargetTask(target, CVector2i(0, 0), CTargetTask::kA_Remove));
}

rstl::ncrc_ptr< ITask > make_clear_target_task(int target, CClearTargets what, const CColor4f& color, float depth) {
  return rstl::ncrc_ptr< ITask >(NEW CClearTargetTask(target, what, color, depth));
}

rstl::ncrc_ptr< ITask > make_render_to_target_task(int target, const rstl::ncrc_ptr< ITask >& task) {
  return rstl::ncrc_ptr< ITask >(NEW CRenderToTargetTask(target, task));
}

rstl::ncrc_ptr< ITask > make_screenshot_to_target_task(int target,
                                                       const rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >& data) {
  return rstl::ncrc_ptr< ITask >(NEW CScreenShotToTargetTask(target, data));
}

rstl::ncrc_ptr< ITask > make_target_to_main_task(int target, const CAABox2f& rect) {
  return rstl::ncrc_ptr< ITask >(NEW CTargetToMainTask(target, rect));
}

void add_task(const CRenderJobProxy& job, const rstl::ncrc_ptr< ITask >& task) {
  if (task.get() != nullptr) {
    job.SendMsg(TAddTaskMsg::Build(task));
  }
}

} // namespace NHUDRenderJob

CHUDRenderJobContext::SCachedTextureEntry::SCachedTextureEntry(const CObjectTag& tag,
                                                               const TCachedToken< CGraphicsTextureToken >& texture)
: mTag(tag), mTexture(texture) {}

// What it is, which one, and who asked for it.
static inline bool is_before(const CObjectTag& a, const CObjectTag& b) {
  if (a.GetType() != b.GetType()) {
    return a.GetType() < b.GetType();
  }
  if (a.GetId() != b.GetId()) {
    return a.GetId() < b.GetId();
  }
  return a.GetRequester() < b.GetRequester();
}

bool CHUDRenderJobContext::SCompareCachedTextureEntryId::operator()(const CObjectTag& a,
                                                                    const SCachedTextureEntry& b) const {
  return is_before(a, b.mTag);
}

bool CHUDRenderJobContext::SCompareCachedTextureEntryId::operator()(const SCachedTextureEntry& a,
                                                                    const CObjectTag& b) const {
  return is_before(a.mTag, b);
}

bool CHUDRenderJobContext::SCompareCachedTextureEntryId::operator()(const SCachedTextureEntry& a,
                                                                    const SCachedTextureEntry& b) const {
  return is_before(a.mTag, b.mTag);
}

CHUDRenderJobContext::STargetTextureEntry::STargetTextureEntry(
    int id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
    const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& frameBuffer)
: mId(id), mTexture(texture), mFrameBuffer(frameBuffer) {}

bool CHUDRenderJobContext::SCompareTargetTextureEntryId::operator()(int a, const STargetTextureEntry& b) const {
  return a < b.mId;
}

bool CHUDRenderJobContext::SCompareTargetTextureEntryId::operator()(const STargetTextureEntry& a, int b) const {
  return a.mId < b;
}

bool CHUDRenderJobContext::SCompareTargetTextureEntryId::operator()(const STargetTextureEntry& a,
                                                                    const STargetTextureEntry& b) const {
  return a.mId < b.mId;
}

CHUDRenderJobContext::CHUDRenderJobContext() {}

CHUDRenderJobContext::~CHUDRenderJobContext() {}

TCachedToken< CGraphicsTextureToken >& CHUDRenderJobContext::ResolveTextureToken(IObjectStore* store,
                                                                                 const CObjectTag& texture) {
  rstl::vector< SCachedTextureEntry >::iterator at =
      rstl::binary_find(mTextures.begin(), mTextures.end(), texture, SCompareCachedTextureEntryId());
  if (at == mTextures.end()) {
    const TCachedToken< CGraphicsTextureToken > token(store->GetObj(texture));
    const SCachedTextureEntry entry(texture, token);
    at = rstl::lower_bound(mTextures.begin(), mTextures.end(), entry, SCompareCachedTextureEntryId());
    const long index = at - mTextures.begin();
    mTextures.insert_into(at, 1, rstl::const_counting_iterator< SCachedTextureEntry >(&entry, 0));
    at = mTextures.begin() + index;
  }
  return at->mTexture;
}

// Takes the one that comes next if it isn't there.
void CHUDRenderJobContext::RemoveTextureToken(const CObjectTag& texture) {
  const rstl::vector< SCachedTextureEntry >::iterator at =
      rstl::lower_bound(mTextures.begin(), mTextures.end(), texture, SCompareCachedTextureEntryId());
  if (at != mTextures.end()) {
    mTextures.erase(at);
  }
}

rstl::optional_object< TCachedToken< CGraphicsTextureToken > >
CHUDRenderJobContext::FindTextureToken(const CObjectTag& texture) const {
  const rstl::vector< SCachedTextureEntry >::const_iterator at =
      rstl::binary_find(mTextures.begin(), mTextures.end(), texture, SCompareCachedTextureEntryId());
  if (at == mTextures.end()) {
    return rstl::optional_object< TCachedToken< CGraphicsTextureToken > >();
  }
  return at->mTexture;
}

void CHUDRenderJobContext::CreateTargetTexture(int id, const CVector2i& size) {
  if (FindTargetTexture(id) != nullptr) {
    return;
  }
  const rstl::ncrc_ptr< CGraphicsTextureToken > texture =
      CGraphicsUtil::BuildTextureForRenderTarget(size.GetX(), size.GetY(), kTFmt_Rgba8Srgb);
  const rstl::ncrc_ptr< CGraphicsFrameBufferToken > frameBuffer = CGraphicsUtil::BuildFrameBufferFromTexture(texture);
  const STargetTextureEntry entry(id, texture, frameBuffer);
  mTargets.insert_into(rstl::lower_bound(mTargets.begin(), mTargets.end(), entry, SCompareTargetTextureEntryId()), 1,
                       rstl::const_counting_iterator< STargetTextureEntry >(&entry, 0));
}

void CHUDRenderJobContext::RemoveTargetTexture(int id) {
  const rstl::vector< STargetTextureEntry >::iterator at =
      rstl::binary_find(mTargets.begin(), mTargets.end(), id, SCompareTargetTextureEntryId());
  if (at != mTargets.end()) {
    mTargets.erase(at);
  }
}

CGraphicsFrameBufferToken* CHUDRenderJobContext::FindTargetTexture(int id) const {
  const rstl::vector< STargetTextureEntry >::const_iterator at =
      rstl::binary_find(mTargets.begin(), mTargets.end(), id, SCompareTargetTextureEntryId());
  return at != mTargets.end() ? at->mFrameBuffer.get() : nullptr;
}

CHUDRenderJob::CHUDRenderJob() {}

CHUDRenderJob::~CHUDRenderJob() {}

void CHUDRenderJob::Execute(CRenderManager&, CScene*) {
  CGraphicsDeviceContext& device = CGraphicsServerDevice::DefaultContext();
  device.BindFrameBuffer(*NRenderTargets::get_content_frame_buffer());
  for (const rstl::ncrc_ptr< NHUDRenderJob::ITask >& task : mTasks) {
    task->Execute(device, mContext);
  }
  mTasks.clear();
  device.UnBindFrameBuffer();
}

void CHUDRenderJob::HandleMsg(CRenderManager&, const CRenderJobMsg& msg) {
  if (msg.GetMsg() == 0) {
    rstl::reserve_by_doubling(mTasks, ulong(long(mTasks.size()) + 1), 1);
    mTasks.push_back(NHUDRenderJob::TAddTaskMsg::Get(msg));
  }
}

#include "GuiSys/CGuiTextPane.hpp"

#include "GuiSys/CGuiCamera.hpp"
#include "GuiSys/CGuiFrame.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CGuiWidget* CGuiTextPane::Create(CInputStream& in, CGuiFrame* frame) {
  return NEW CGuiTextPane(in, frame);
}

void CGuiTextPane::PutTo(COutputStream& out, const rstl::reserved_vector< uint, 32 >& meshIndexes,
                         const CAABox& box, const CGuiTextProperties& properties) {
  CGuiPane::PutTo(out, meshIndexes, box);
  properties.PutTo(out);
}

CGuiTextPane::CGuiTextPane(CInputStream& in, CGuiFrame* frame)
: CGuiPane(in, frame), mTextSupport(in), x298_(false) {}

CGuiTextPane::~CGuiTextPane() {}

// How many pixels of the screen a length is.
static inline int to_pixels(float length, int screen) {
  return int(__builtin_floorf(length * float(screen) * 0.5f + 0.5f));
}

void CGuiTextPane::Initialize(const CGuiFrame* frame) {
  if (frame != nullptr && frame->GetFrameCamera() != nullptr) {
    const CVector3f size =
        frame->GetFrameCamera()->ConvertToScreenSpace(CVector3f(GetWidth(), GetHeight(), 0.0f));
    mTextSupport.SetExtentX(to_pixels(size.GetX(), COsContext::GetScreenWidth()));
    mTextSupport.SetExtentY(to_pixels(size.GetY(), COsContext::GetScreenHeight()));
  }
  mTextSupport.SetNoDepthTest(!GetIsAlwaysDepthRead());
}

void CGuiTextPane::Update(float dt) {
  CGuiWidget::Update(dt);
  mTextSupport.Update(dt);
}

void CGuiTextPane::Draw(const CGuiFrame& frame, CGuiRenderCommandState& state,
                        const CGuiWidgetDrawParms& parms) const {
  if (!GetIsVisible()) {
    return;
  }
  CColor4f color = GetDrawColor(parms);
  if (!GetIsAlwaysDepthWrite() && __builtin_fabsf(color.GetAlpha()) < 1e-5f) {
    return;
  }
  SDepthModeState depth(kDM_TestAndWrite);
  if (GetIsAlwaysDepthWrite()) {
    depth = SDepthModeState(GetIsAlwaysDepthRead() ? kDM_TestAndWrite : kDM_Write);
  } else {
    depth = SDepthModeState(GetIsAlwaysDepthRead() ? kDM_Test : kDM_Always);
  }

  float width = GetWidth();
  float height = GetHeight();
  if (mTextSupport.GetExtentX() != 0) {
    width /= float(mTextSupport.GetExtentX());
  }
  if (mTextSupport.GetExtentY() != 0) {
    height /= float(mTextSupport.GetExtentY());
  }
  const float scale = mTextSupport.GetTextScale();
  const CTransform4f xf =
      GetWorldTransform() * CTransform4f::Scale(scale * width, scale * height, 1.0f);
  if (!xf.IsInvertible()) {
    return;
  }

  SBlendModeState blend(kBM_Opaque);
  switch (GetDrawFlags()) {
  case kGMDF_Shadeless:
  case kGMDF_Opaque:
    blend = SBlendModeState(kBM_Multiply);
    break;
  case kGMDF_Alpha:
    blend = SBlendModeState(kBM_Alpha);
    break;
  case kGMDF_Additive:
    blend = SBlendModeState(kBM_Additive);
    break;
  case kGMDF_AlphaAdditiveOverdraw: {
    blend = SBlendModeState(kBM_Alpha);
    mTextSupport.HUDRender(state, xf, color, depth, blend);
    const float alpha = color.GetAlpha();
    color = CColor4f::Modulate(color, CColor4f(alpha, alpha, alpha, 1.0f));
    blend = SBlendModeState(kBM_Add);
    break;
  }
  default:
    return;
  }
  mTextSupport.HUDRender(state, xf, color, depth, blend);
}

void CGuiTextPane::Touch(IObjectStore& store, const IFactory& factory, const CObjectId& id,
                         const rstl::ncrc_ptr< CSceneProxy >& scene,
                         const rstl::ncrc_ptr< rstl::vector< CObjectId > >& ids) {
  mTextSupport.CheckAndRebuildTextSceneNode(store, factory, id, scene, ids);
}

void CGuiTextPane::ReleaseSceneNodeProxies() { mTextSupport.ReleaseSceneNodeProxies(); }

bool CGuiTextPane::GetIsVisible() const {
  return mTextSupport.HaveValidTextSceneNode() && CGuiWidget::GetIsVisible();
}

CGuiWidget::EWidgetType CGuiTextPane::GetWidgetType() const { return kWT_TextPane; }

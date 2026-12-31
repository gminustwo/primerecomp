#include "GuiSys/CGuiFrame.hpp"

#include "GuiSys/CAuiEnergyBarT01.hpp"
#include "GuiSys/CAuiImagePane.hpp"
#include "GuiSys/CAuiMeter.hpp"
#include "GuiSys/CGuiCamera.hpp"
#include "GuiSys/CGuiFrameSceneNodeProxy.hpp"
#include "GuiSys/CGuiGroup.hpp"
#include "GuiSys/CGuiHeadWidget.hpp"
#include "GuiSys/CGuiLight.hpp"
#include "GuiSys/CGuiMapWindow.hpp"
#include "GuiSys/CGuiModel.hpp"
#include "GuiSys/CGuiSliderGroup.hpp"
#include "GuiSys/CGuiTableGroup.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "rstl/algorithm.hpp"

CHECK_SIZEOF(NSceneNodeProxy::graveyard_control_block< CGuiFrameSceneNodeProxy >, 0x18);
CHECK_SIZEOF(TObjOwnerDerivedFromIObj< CGuiFrame >, 0x10);

namespace rstl {

// The first to be drawn first.
struct CWidgetFartherFromCamera {
  inline bool operator()(const CGuiWidget* a, const CGuiWidget* b) const {
    if (a->GetIsAlwaysDepthWrite()) {
      return true;
    }
    if (b->GetIsAlwaysDepthWrite()) {
      return false;
    }
    const float z = a->GetWorldPosition().GetZ();
    return z < b->GetWorldPosition().GetZ();
  }
};

} // namespace rstl

typedef rstl::reserved_vector< NCustomRender::SGuiRenderGroup, 32 > TRenderGroups;

void CGuiFrame::SortDrawOrder() {
  rstl::sort(mWidgets.begin(), mWidgets.end(), rstl::CWidgetFartherFromCamera());
}

CGuiFrame::CGuiFrame(CInputStream& in)
: mModel(in)
, mHeadWidget(nullptr)
, mRootWidget(nullptr)
, mCamera(nullptr)
, mGroups(CGuiWidget::kRG_Count)
, mLights(1, nullptr) {
  mRootWidget = NEW CGuiWidget();
  LoadWidgetsInGame(in);
}

int CGuiFrame::LoadWidgetsInGame(CInputStream& in) {
  const int count = in.ReadInt32();
  mWidgets.reserve(count);
  for (int i = 0; i < count; ++i) {
    CGuiWidget* widget = nullptr;
    switch (static_cast< CGuiWidget::EWidgetType >(in.ReadInt32())) {
    default:
    case CGuiWidget::kWT_Widget:
      widget = CGuiWidget::Create(in, this);
      break;
    case CGuiWidget::kWT_Camera:
      widget = CGuiCamera::Create(in, this);
      break;
    case CGuiWidget::kWT_EnergyBar:
      widget = CAuiEnergyBarT01::Create(in, this);
      break;
    case CGuiWidget::kWT_Group:
      widget = CGuiGroup::Create(in, this);
      break;
    case CGuiWidget::kWT_HeadWidget:
      widget = CGuiHeadWidget::Create(in, this);
      break;
    case CGuiWidget::kWT_ImagePane:
      widget = CAuiImagePane::Create(in, this);
      break;
    case CGuiWidget::kWT_Light:
      widget = CGuiLight::Create(in, this);
      break;
    case CGuiWidget::kWT_MapWindow:
      widget = CGuiMapWindow::Create(in, this);
      break;
    case CGuiWidget::kWT_Meter:
      widget = CAuiMeter::Create(in, this);
      break;
    case CGuiWidget::kWT_Model:
      widget = CGuiModel::Create(in, this);
      break;
    case CGuiWidget::kWT_SliderGroup:
      widget = CGuiSliderGroup::Create(in, this);
      break;
    case CGuiWidget::kWT_TableGroup:
      widget = CGuiTableGroup::Create(in, this);
      break;
    case CGuiWidget::kWT_TextPane:
      widget = CGuiTextPane::Create(in, this);
      break;
    }
    if (widget != nullptr && widget->GetWidgetType() != CGuiWidget::kWT_Camera &&
        widget->GetWidgetType() != CGuiWidget::kWT_Light && widget->GetIsForLanguage()) {
      mWidgets.push_back(widget);
    }
  }
  Initialize();
  return 0;
}

CGuiFrame::~CGuiFrame() { delete mRootWidget; }

uint CGuiFrame::CurrentVersion() {
  return NAssetTypesList::query_asset_type_info_by_type('GUIF')->mVersion;
}

void CGuiFrame::Initialize() {
  SortDrawOrder();
  mHeadWidget->SetColor(mHeadWidget->GetColor());
  mHeadWidget->InitializeRecursive(this);
  for (CGuiWidget* widget : mWidgets) {
    rstl::vector< CGuiWidget* >& group = mGroups[widget->GetRenderGroup()];
    if (uint(group.size() + 1) > uint(group.capacity())) {
      group.reserve(ulong(long(group.capacity())) + 1);
    }
    group.push_back(widget);
  }
}

// What there is to draw of a group: whether there is anything.
// Kept whole, as in the game, so that it can be compared on its own.
[[gnu::noinline, gnu::used]] static bool collect_render_groups(const rstl::vector< CGuiWidget* >& widgets,
                                  const CGuiWidgetDrawParms& parms, TRenderGroups& groups) {
  if (widgets.empty()) {
    return false;
  }
  for (const CGuiWidget* widget : widgets) {
    if (!widget->GetIsVisible()) {
      continue;
    }
    const CColor4f color = widget->GetDrawColor(parms);
    const rstl::reserved_vector< uint, 32 >& meshIndexes = widget->GetMeshIndexes();
    if (meshIndexes.empty()) {
      continue;
    }
    if (__builtin_fabsf(color.GetAlpha()) < 1e-5f && !widget->GetIsAlwaysDepthWrite()) {
      continue;
    }
    if (widget->GetWorldTransform().IsInvertible()) {
      groups.push_back(
          NCustomRender::SGuiRenderGroup(color, widget->GetWorldTransform(), meshIndexes));
    }
  }
  return !groups.empty();
}

void CGuiFrame::Draw(CGuiRenderCommandState& state, float nearDepth, float farDepth,
                     const CGuiWidgetDrawParms& parms) const {
  if (GetSceneNodeProxy() == nullptr) {
    return;
  }
  mSceneNodeProxy->QueueSetup(state, nearDepth, farDepth);
  mCamera->Draw(*this, state, parms);
  const CGuiWidgetCameraParams camera(parms, *mCamera, CVector2f(nearDepth, farDepth));
  const float alpha = __builtin_fabsf(parms.GetAlpha());
  ushort drawn = 0;
  for (const CGuiWidget* widget : mWidgets) {
    const CGuiWidget::EGuiRenderGroup group = widget->GetRenderGroup();
    const ushort bit = ushort(1 << group);
    if ((drawn & bit) != 0) {
      continue;
    }
    if (group == CGuiWidget::kRG_FaceReflection) {
      if (parms.GetDrawFaceReflection()) {
        DrawFaceReflection(state);
        drawn |= bit;
      }
      continue;
    }
    if (!widget->ShouldDraw(!(alpha < 1e-5f))) {
      continue;
    }
    switch (group) {
    case CGuiWidget::kRG_None:
      widget->Draw(*this, state, parms);
      break;
    case CGuiWidget::kRG_Normal1:
    case CGuiWidget::kRG_Normal2:
    case CGuiWidget::kRG_Normal3:
      DrawGroup(group, state, kRGF_Normal, parms);
      drawn |= bit;
      break;
    case CGuiWidget::kRG_Batched1:
    case CGuiWidget::kRG_Batched2:
    case CGuiWidget::kRG_Batched3:
      DrawGroup(group, state, kRGF_Batched, parms);
      drawn |= bit;
      break;
    case CGuiWidget::kRG_SamusHelmet:
      DrawHelmet(camera, state, parms);
      drawn |= bit;
      break;
    default:
      break;
    }
  }
}

void CGuiFrame::DisableLights() const {}

static const EBlendMode skBlendModes[] = {kBM_Opaque, kBM_Multiply, kBM_Alpha, kBM_Additive,
                                          kBM_Opaque};

void CGuiFrame::DrawGroup(CGuiWidget::EGuiRenderGroup group, CGuiRenderCommandState& state,
                          ERenderGroupFlag flag, const CGuiWidgetDrawParms& parms) const {
  TRenderGroups groups;
  if (!collect_render_groups(mGroups[group], parms, groups)) {
    return;
  }
  // All are drawn like the first one.
  const CGuiWidget* first = mGroups[group][0];
  const EDepthTestEnabled depthTest = static_cast< EDepthTestEnabled >(first->GetIsAlwaysDepthRead());
  const EDepthWriteEnabled depthWrite =
      static_cast< EDepthWriteEnabled >(first->GetIsAlwaysDepthWrite());
  const ECompareFunction function = first->GetIsDepthBackwards() ? kCF_GreaterEqual : kCF_Greater;
  const EBlendMode blend = skBlendModes[first->GetDrawFlags()];
  switch (flag) {
  case kRGF_Normal:
    mSceneNodeProxy->QueueRenderMeshGroup_Normal(
        state, rstl::move(groups), first->GetIsBackfaceCullingOn(),
        SDepthModeState(depthTest, function, depthWrite), SBlendModeState(blend));
    break;
  case kRGF_Batched:
    mSceneNodeProxy->QueueRenderMeshGroup_Batched(
        state, rstl::move(groups), first->GetIsBackfaceCullingOn(),
        SDepthModeState(depthTest, function, depthWrite), SBlendModeState(blend));
    break;
  }
}

void CGuiFrame::DrawHelmet(CGuiWidgetCameraParams camera, CGuiRenderCommandState& state,
                           const CGuiWidgetDrawParms& parms) const {
  TRenderGroups groups;
  if (collect_render_groups(mGroups[CGuiWidget::kRG_SamusHelmet], parms, groups)) {
    mSceneNodeProxy->QueueRenderMesh_SamusHelmet(state, camera, rstl::move(groups));
  }
}

void CGuiFrame::DrawFaceReflection(CGuiRenderCommandState& state) const {
  const rstl::vector< CGuiWidget* >& widgets = mGroups[CGuiWidget::kRG_FaceReflection];
  if (widgets.size() != 1) {
    return;
  }
  const CGuiWidget* widget = widgets[0];
  for (uint index : widget->GetMeshIndexes()) {
    mSceneNodeProxy->QueueRenderMesh_FaceReflection(state, index, widget->GetWorldTransform());
  }
}

void CGuiFrame::DrawVisorOverlay(CGuiRenderCommandState& state, const CToken& texture,
                                 const CColor4f& color) const {
  const rstl::vector< CGuiWidget* >& widgets = mGroups[CGuiWidget::kRG_VisorOverlay];
  if (widgets.size() != 1) {
    return;
  }
  const CGuiWidget* widget = widgets[0];
  if (widget == nullptr) {
    return;
  }
  for (uint index : widget->GetMeshIndexes()) {
    mSceneNodeProxy->QueueRenderMesh_VisorOverlay(state, index, widget->GetWorldTransform(),
                                                  texture, color);
  }
}

bool CGuiFrame::BuildSceneNodeProxyIfNeeded(IObjectStore& store, const CObjectId& id,
                                            const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (GetSceneNodeProxy() != nullptr) {
    return true;
  }
  const SRenderMaterialOverrideData overrides;
  const CGuiFrameSceneNodeCreateData data(
      CRenderSceneNodeCreateData("GuiFrame"), store, mModel, id, overrides,
      SRenderDepthBiasOverrideData(), CGuiFrameSceneNodeCreateData::TFlags(), 0.f);
  mSceneNodeProxy = NSceneNodeProxy::make_scene_node_proxy_ptr(
      CGuiFrameSceneNodeProxy::Build(scene, data, mRootWidget->GetWorldTransform(), true));
  mSceneNodeProxy->Set92(10);
  return true;
}

void CGuiFrame::ReleaseSceneNodeProxies() {
  mSceneNodeProxy.reset();
  for (CGuiWidget* widget : mWidgets) {
    widget->ReleaseSceneNodeProxies();
  }
}

void CGuiFrame::Update(float dt) { mHeadWidget->Update(dt); }

void CGuiFrame::ProcessControllerInput(const NGuiUtils::SWidgetInput& input) {
  if (input.mController != 0) {
    return;
  }
  for (CGuiWidget* widget : mWidgets) {
    if (widget->GetIsActive()) {
      widget->ProcessControllerInput(input);
    }
  }
}

void CGuiFrame::Touch(IObjectStore& store, const IFactory& factory, const CObjectId& id,
                      const rstl::ncrc_ptr< CSceneProxy >& scene,
                      const rstl::ncrc_ptr< rstl::vector< CObjectId > >& ids) {
  BuildSceneNodeProxyIfNeeded(store, id, scene);
  for (CGuiWidget* widget : mWidgets) {
    widget->Touch(store, factory, id, scene, ids);
  }
}

void CGuiFrame::AddLight(CGuiLight* light) {
  if (light != nullptr && light->GetLightIndex() < skMaxLights) {
    mLights[light->GetLightIndex()] = light;
  }
}

void CGuiFrame::RemoveLight(CGuiLight* light) {
  if (light != nullptr && light->GetLightIndex() < skMaxLights &&
      mLights[light->GetLightIndex()] == light) {
    mLights[light->GetLightIndex()] = nullptr;
  }
}

void CGuiFrame::EnableLights(uint mask) const {}

CGuiLight* CGuiFrame::GetFrameLight(uint index) {
  return index < skMaxLights ? mLights[index] : nullptr;
}

CGuiWidget* CGuiFrame::FindWidget(const char* name) const {
  return FindWidget(rstl::string_l(name));
}

CGuiWidget* CGuiFrame::FindWidget(const rstl::string& name) const {
  return mRootWidget->FindWidget(name);
}

CGuiWidget* CGuiFrame::FindWidget(int id) const { return mRootWidget->FindWidget(id); }

void CGuiFrame::SetHeadWidget(CGuiHeadWidget* widget) { mHeadWidget = widget; }

void CGuiFrame::SetFrameCamera(CGuiCamera* camera) { mCamera = camera; }

void CGuiFrame::SetColorAssistModeForTextPanes(EColorAssistMode mode) {
  for (CGuiWidget* widget : mWidgets) {
    if (widget->GetWidgetType() == CGuiWidget::kWT_TextPane) {
      static_cast< CGuiTextPane* >(widget)->TextSupport().SetColorAssistMode(mode);
    }
  }
}

const CFactoryFnReturn FGuiFrameFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data,
                                        int size, IObjectStore* store) {
  CMemoryInStream in(data.get(), size);
  CFormDescriptor form(in);
  CGuiFrame* frame = NEW CGuiFrame(in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CGuiFrame >(frame));
}

const SFactoryDefinition FGuiFrameFactoryDef = {&FGuiFrameFactory, 0, 'GUIF'};

template void rstl::sort(rstl::vector< CGuiWidget* >::iterator, rstl::vector< CGuiWidget* >::iterator,
                         const rstl::CWidgetFartherFromCamera&);
template void rstl::__sort3(CGuiWidget*&, CGuiWidget*&, CGuiWidget*&,
                            const rstl::CWidgetFartherFromCamera&);

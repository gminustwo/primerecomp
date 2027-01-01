#include "GuiSys/CGuiModel.hpp"

#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiFrameSceneNodeProxy.hpp"
#include "GuiSys/CGuiWidgetDrawParms.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CGuiWidget* CGuiModel::Create(CInputStream& in, CGuiFrame* frame) {
  return NEW CGuiModel(in, frame);
}

void CGuiModel::PutTo(COutputStream& out, const rstl::reserved_vector< uint, 32 >& meshIndexes,
                      EGuiRenderGroup group) {
  out.WriteInt32(meshIndexes.size());
  for (uint index : meshIndexes) {
    out.WriteUint32(index);
  }
  out.WriteInt32(group);
}

CGuiModel::CGuiModel(CInputStream& in, CGuiFrame* frame)
: CGuiWidget(in, frame)
, mMeshIndexes(in)
, mRenderGroup(static_cast< EGuiRenderGroup >(in.ReadInt32())) {}

CGuiModel::~CGuiModel() {}

void CGuiModel::Draw(const CGuiFrame& frame, CGuiRenderCommandState& state,
                     const CGuiWidgetDrawParms& parms) const {
  const CColor4f color = GetDrawColor(parms);
  const ECompareFunction function = GetIsDepthBackwards() ? kCF_GreaterEqual : kCF_Greater;
  EDepthTestEnabled depthTest = static_cast< EDepthTestEnabled >(GetIsAlwaysDepthRead());
  EDepthWriteEnabled depthWrite = static_cast< EDepthWriteEnabled >(GetIsAlwaysDepthWrite());

  EBlendMode blend;
  switch (GetDrawFlags()) {
  case kGMDF_Shadeless:
    blend = kBM_Opaque;
    break;
  case kGMDF_Opaque:
    blend = kBM_Multiply;
    depthTest = kDTE_Enabled;
    depthWrite = kDWE_Enabled;
    break;
  case kGMDF_Alpha:
    blend = kBM_Alpha;
    break;
  case kGMDF_Additive:
    blend = kBM_Additive;
    break;
  case kGMDF_AlphaAdditiveOverdraw:
    for (uint index : mMeshIndexes) {
      frame.GetSceneNodeProxy()->QueueRenderMeshNormal_Unsorted(
          state, index, GetWorldTransform(), GetIsBackfaceCullingOn(), color,
          SDepthModeState(depthTest, function, kDWE_Disabled), SBlendModeState(kBM_Alpha));
    }
    blend = kBM_Add;
    break;
  default:
    return;
  }
  for (uint index : mMeshIndexes) {
    frame.GetSceneNodeProxy()->QueueRenderMeshNormal_Unsorted(
        state, index, GetWorldTransform(), GetIsBackfaceCullingOn(), color,
        SDepthModeState(depthTest, function, depthWrite), SBlendModeState(blend));
  }
}

CGuiWidget::EWidgetType CGuiModel::GetWidgetType() const { return kWT_Model; }

const rstl::reserved_vector< uint, 32 >& CGuiModel::GetMeshIndexes() const { return mMeshIndexes; }

CGuiWidget::EGuiRenderGroup CGuiModel::GetRenderGroup() const { return mRenderGroup; }

#include "GuiSys/CGuiPane.hpp"

#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiFrameSceneNodeProxy.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

void CGuiPane::PutTo(COutputStream& out, const rstl::reserved_vector< uint, 32 >& meshIndexes,
                     const CAABox& box) {
  out.WriteInt32(meshIndexes.size());
  for (uint index : meshIndexes) {
    out.WriteUint32(index);
  }
  out.WriteReal32(box.GetMaxPoint().GetX() - box.GetMinPoint().GetX());
  out.WriteReal32(box.GetMaxPoint().GetY() - box.GetMinPoint().GetY());
  box.GetCenterPoint().PutTo(out);
}

CGuiPane::CGuiPane(CInputStream& in, CGuiFrame* frame)
: CGuiWidget(in, frame)
, mMeshIndexes(in)
, mWidth(in.Get< float >())
, mHeight(in.Get< float >())
, mCenter(in) {}

CGuiPane::~CGuiPane() {}

void CGuiPane::Draw(const CGuiFrame& frame, CGuiRenderCommandState& state,
                    const CGuiWidgetDrawParms& parms) const {
  if (frame.GetSceneNodeProxy() == nullptr) {
    return;
  }
  const CColor4f color = GetDrawColor(parms);
  const SDepthModeState depth(static_cast< EDepthTestEnabled >(GetIsAlwaysDepthRead()), kCF_Greater,
                              static_cast< EDepthWriteEnabled >(GetIsAlwaysDepthWrite()));
  const SBlendModeState blend(kBM_Alpha);
  for (uint index : mMeshIndexes) {
    frame.GetSceneNodeProxy()->QueueRenderMeshNormal_Unsorted(
        state, index, GetWorldTransform(), GetIsBackfaceCullingOn(), color, depth, blend);
  }
}

CGuiWidget::EWidgetType CGuiPane::GetWidgetType() const { return kWT_None; }

const rstl::reserved_vector< uint, 32 >& CGuiPane::GetMeshIndexes() const { return mMeshIndexes; }

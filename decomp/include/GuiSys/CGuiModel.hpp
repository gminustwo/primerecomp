#pragma once

#include "GuiSys/CGuiWidget.hpp"
#include "types.h"

// Some of the meshes of the frame's model.
class CGuiModel : public CGuiWidget {
public:
  CGuiModel(CInputStream& in, CGuiFrame* frame);

  static CGuiWidget* Create(CInputStream& in, CGuiFrame* frame);
  static void PutTo(COutputStream& out, const rstl::reserved_vector< uint, 32 >& meshIndexes,
                    EGuiRenderGroup group);

  ~CGuiModel() override;
  EWidgetType GetWidgetType() const override;
  void Draw(const CGuiFrame& frame, CGuiRenderCommandState& state,
            const CGuiWidgetDrawParms& parms) const override;
  const rstl::reserved_vector< uint, 32 >& GetMeshIndexes() const override;
  EGuiRenderGroup GetRenderGroup() const override;

private:
  rstl::reserved_vector< uint, 32 > mMeshIndexes;
  EGuiRenderGroup mRenderGroup;
};
CHECK_SIZEOF(CGuiModel, 0x190);

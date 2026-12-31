#pragma once

#include "GuiSys/CGuiWidget.hpp"
#include "types.h"

class CAABox;

// A flat rectangle: meshes of the frame's model, and how large they are.
class CGuiPane : public CGuiWidget {
public:
  CGuiPane(CInputStream& in, CGuiFrame* frame);

  static void PutTo(COutputStream& out, const rstl::reserved_vector< uint, 32 >& meshIndexes,
                    const CAABox& box);

  ~CGuiPane() override;
  EWidgetType GetWidgetType() const override;
  void Draw(const CGuiFrame& frame, CGuiRenderCommandState& state,
            const CGuiWidgetDrawParms& parms) const override;
  const rstl::reserved_vector< uint, 32 >& GetMeshIndexes() const override;

  inline float GetWidth() const { return mWidth; }
  inline float GetHeight() const { return mHeight; }

private:
  rstl::reserved_vector< uint, 32 > mMeshIndexes;
  float mWidth;
  float mHeight;
  CVector3f mCenter;
};
CHECK_SIZEOF(CGuiPane, 0x1a0);

#pragma once

#include "GuiSys/CGuiPane.hpp"
#include "GuiSys/CGuiTextSupport.hpp"
#include "types.h"

class CGuiTextPane : public CGuiPane {
public:
  CGuiTextPane(CInputStream& in, CGuiFrame* frame);

  static CGuiWidget* Create(CInputStream& in, CGuiFrame* frame);
  static void PutTo(COutputStream& out, const rstl::reserved_vector< uint, 32 >& meshIndexes,
                    const CAABox& box, const CGuiTextProperties& properties);

  ~CGuiTextPane() override;
  void Update(float dt) override;
  EWidgetType GetWidgetType() const override;
  void Initialize(const CGuiFrame* frame) override;
  void Draw(const CGuiFrame& frame, CGuiRenderCommandState& state,
            const CGuiWidgetDrawParms& parms) const override;
  void Touch(IObjectStore& store, const IFactory& factory, const CObjectId& id,
             const rstl::ncrc_ptr< CSceneProxy >& scene,
             const rstl::ncrc_ptr< rstl::vector< CObjectId > >& ids) override;
  void ReleaseSceneNodeProxies() override;
  bool GetIsVisible() const override;

  inline CGuiTextSupport& TextSupport() { return mTextSupport; }
  inline const CGuiTextSupport& GetTextSupport() const { return mTextSupport; }

private:
  CGuiTextSupport mTextSupport;
  bool x298_;
};
CHECK_SIZEOF(CGuiTextPane, 0x2a0);

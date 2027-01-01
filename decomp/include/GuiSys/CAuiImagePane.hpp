#pragma once

#include "GuiSys/CAuiImagePaneSceneNodeProxy.hpp"
#include "GuiSys/CGuiWidget.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsTextureToken;
class CVector2f;
struct SBlendModeState;
struct SDepthModeState;

// Shows a texture, or the pictures in it one after the other.
class CAuiImagePane : public CGuiWidget {
public:
  CAuiImagePane(CInputStream& in, CGuiFrame* frame);

  static CGuiWidget* Create(CInputStream& in, CGuiFrame* frame);
  static void PutTo(COutputStream& out, const rstl::reserved_vector< uint, 32 >& meshIndexes,
                    const rstl::vector< CVector3f >& corners);

  ~CAuiImagePane() override;
  void Update(float dt) override;
  EWidgetType GetWidgetType() const override;
  void Draw(const CGuiFrame& frame, CGuiRenderCommandState& state,
            const CGuiWidgetDrawParms& parms) const override;
  void Touch(IObjectStore& store, const IFactory& factory, const CObjectId& id,
             const rstl::ncrc_ptr< CSceneProxy >& scene,
             const rstl::ncrc_ptr< rstl::vector< CObjectId > >& ids) override;
  void ReleaseSceneNodeProxies() override;
  bool GetIsVisible() const override;

  void SetAnimationParms(const CVector2f& tileSize, float interval, float fadeDuration);
  void SetTextureID0(const CObjectId& texture);

  inline void SetDeResFactor(float factor) { mDeResFactor = factor; }
  inline void SetFlashFactor(float factor) { mFlashFactor = factor; }

private:
  void DoDrawImagePane(const CGuiFrame& frame, CGuiRenderCommandState& state, CColor4f color,
                       uint image, float alpha, const SDepthModeState& depth,
                       const SBlendModeState& blend, bool noBlur) const;

  rstl::reserved_vector< uint, 32 > mMeshIndexes;
  rstl::reserved_vector< CVector3f, 4 > mCorners;
  CObjectId mTexture;
  rstl::optional_object< TCachedToken< CGraphicsTextureToken > > mTextureToken;
  rstl::optional_object< CVector2i > mImageSize;
  CVector2i mTileCounts;
  CVector2i mTileSize;
  float mInterval;
  float mFrameTimer;
  float mFadeDuration;
  float mDeResFactor;
  float mFlashFactor;
  rstl::ncrc_ptr< CAuiImagePaneSceneNodeProxy > mSceneNodeProxy;
};
CHECK_SIZEOF(CAuiImagePane, 0x230);

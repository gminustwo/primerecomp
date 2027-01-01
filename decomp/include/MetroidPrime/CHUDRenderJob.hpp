#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Math/CAABox2f.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFont;
class CGraphicsFrameBufferToken;
class CGraphicsTextureToken;
class CRenderJobMsg;
class CSimpleGeomSceneNodeCreateData;
class IObjectStore;
struct SBlendModeState;

namespace NHUDRenderJob {
class ITask;
}

// The pictures that the tasks share: textures from the disc, and targets they made themselves.
class CHUDRenderJobContext {
public:
  CHUDRenderJobContext();
  ~CHUDRenderJobContext();

  TCachedToken< CGraphicsTextureToken >& ResolveTextureToken(IObjectStore* store, const CObjectTag& texture);
  void RemoveTextureToken(const CObjectTag& texture);
  rstl::optional_object< TCachedToken< CGraphicsTextureToken > > FindTextureToken(const CObjectTag& texture) const;
  void CreateTargetTexture(int id, const CVector2i& size);
  void RemoveTargetTexture(int id);
  CGraphicsFrameBufferToken* FindTargetTexture(int id) const;

private:
  struct SCachedTextureEntry {
    SCachedTextureEntry(const CObjectTag& tag, const TCachedToken< CGraphicsTextureToken >& texture);

    CObjectTag mTag;
    TCachedToken< CGraphicsTextureToken > mTexture;
  };
  struct SCompareCachedTextureEntryId {
    bool operator()(const CObjectTag& a, const SCachedTextureEntry& b) const;
    bool operator()(const SCachedTextureEntry& a, const CObjectTag& b) const;
    bool operator()(const SCachedTextureEntry& a, const SCachedTextureEntry& b) const;
  };
  struct STargetTextureEntry {
    STargetTextureEntry(int id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                        const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& frameBuffer);

    int mId;
    rstl::ncrc_ptr< CGraphicsTextureToken > mTexture;
    rstl::ncrc_ptr< CGraphicsFrameBufferToken > mFrameBuffer;
  };
  struct SCompareTargetTextureEntryId {
    bool operator()(int a, const STargetTextureEntry& b) const;
    bool operator()(const STargetTextureEntry& a, int b) const;
    bool operator()(const STargetTextureEntry& a, const STargetTextureEntry& b) const;
  };

  // Both in the order of what they are found by.
  rstl::vector< SCachedTextureEntry > mTextures;
  rstl::vector< STargetTextureEntry > mTargets;
};
CHECK_SIZEOF(CHUDRenderJobContext, 0x20);

// Draws simple things over the picture: whatever it was told to since the last time.
class CHUDRenderJob : public IRenderJob {
public:
  CHUDRenderJob();
  ~CHUDRenderJob() override;
  void Execute(CRenderManager& manager, CScene* scene) override;
  void HandleMsg(CRenderManager& manager, const CRenderJobMsg& msg) override;

private:
  CHUDRenderJobContext mContext;
  rstl::vector< rstl::ncrc_ptr< NHUDRenderJob::ITask > > mTasks;
};
CHECK_SIZEOF(CHUDRenderJob, 0x38);

// What the job can be told to do, in the order it comes. The corners of the screen are at -1 and 1.
namespace NHUDRenderJob {
rstl::ncrc_ptr< ITask > make_resolve_texture_task(IObjectStore* store, const CObjectTag& texture);
rstl::ncrc_ptr< ITask > make_remove_texture_task(const CObjectTag& texture);
rstl::ncrc_ptr< ITask > make_draw_solid_rect_task(const CAABox2f& rect, const CColor4f& color,
                                                  const SBlendModeState& blend);
rstl::ncrc_ptr< ITask > make_draw_textured_quad_task(const CObjectTag& texture, const CVector2f& center,
                                                     const rstl::optional_object< CVector2f >& size,
                                                     const rstl::optional_object< CRelAngle >& rotation,
                                                     const rstl::optional_object< CAABox2f >& coords,
                                                     const rstl::optional_object< CColor4f >& color,
                                                     const SBlendModeState& blend);
rstl::ncrc_ptr< ITask > make_draw_text_task(const CFont& font, const CObjectTag& texture, const rstl::string& text,
                                            const CVector2f& position, const CVector2f& scale,
                                            const rstl::optional_object< CColor4f >& color);
rstl::ncrc_ptr< ITask > make_draw_line_task(const CVector2f& from, const CVector2f& to, const CColor4f& color);
// The others can draw into a target of their own, that is known by its number.
rstl::ncrc_ptr< ITask > make_create_target_task(int target, const CVector2i& size);
rstl::ncrc_ptr< ITask > make_remove_target_task(int target);
rstl::ncrc_ptr< ITask > make_clear_target_task(int target, CClearTargets what, const CColor4f& color, float depth);
rstl::ncrc_ptr< ITask > make_render_to_target_task(int target, const rstl::ncrc_ptr< ITask >& task);
rstl::ncrc_ptr< ITask > make_screenshot_to_target_task(int target,
                                                       const rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >& data);
rstl::ncrc_ptr< ITask > make_target_to_main_task(int target, const CAABox2f& rect);
CRenderJobMsg make_add_task_msg(const rstl::ncrc_ptr< ITask >& task);
void add_task(const CRenderJobProxy& job, const rstl::ncrc_ptr< ITask >& task);
} // namespace NHUDRenderJob

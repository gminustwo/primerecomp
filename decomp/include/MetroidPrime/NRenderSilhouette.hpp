#pragma once

#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;
class CMaterialInstance;
class CSceneRenderContext;

// The shell that is drawn around a model for its outline.
namespace NRenderSilhouette {
enum ESilhouetteType : uchar;

// The materials of the shells.
class IShellData {
public:
  virtual ~IShellData() {}
};

// Lives as long as something is drawn with it. What the first two hold is a guess.
struct SShellModelOverrideMtrlData {
  rstl::optional_object< TMaterialInstanceData_TypedSingle< CMaterialColorData > > x0_;
  rstl::optional_object< TMaterialInstanceData_TypedSingle< CMaterialColorData > > x44_;
  rstl::optional_object< TMaterialInstanceData_TypedSingle< CMaterialTextureRawData > > mOverlay;
};
CHECK_SIZEOF(SShellModelOverrideMtrlData, 0xe4);

rstl::single_ptr< IShellData > create_shell_render_data(); // null when the game has no materials for it
void init_render_context(const IShellData& shell, CSceneRenderContext& renderContext);
void append_shell_model_override_mtrl(CMaterialInstance& instance, SShellModelOverrideMtrlData& data,
                                      const IShellData& shell, ESilhouetteType type, float alpha);
void set_indirect_overlay_texture(IShellData& shell, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
} // namespace NRenderSilhouette

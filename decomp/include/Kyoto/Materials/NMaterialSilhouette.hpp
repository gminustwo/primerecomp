#pragma once

#include "rstl/single_ptr.hpp"

class CAABox;
class CGraphicsDeviceContext;
class CModelRenderable;
class CScene;
class CSceneRenderContext;
class CSkinnedModelRenderable;

namespace NMaterialSilhouette {

// What a model with an outline needs.
class IShellData {
public:
  virtual ~IShellData() {}
};

rstl::single_ptr< IShellData > create_shell_render_data(const CScene& scene);
void render_skinned_silhouette(const CSkinnedModelRenderable& model, const CScene& scene,
                               CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                               const CAABox& bounds, IShellData& data);
void render_model_silhouette(const CModelRenderable& model, const CScene& scene, CGraphicsDeviceContext& context,
                             CSceneRenderContext& renderContext, const CAABox& bounds, IShellData& data);

} // namespace NMaterialSilhouette

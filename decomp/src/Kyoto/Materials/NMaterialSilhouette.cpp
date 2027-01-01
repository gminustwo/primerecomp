#include "Kyoto/Materials/NMaterialSilhouette.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp" // has the bound state
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelRenderUtil.hpp"
#include "Kyoto/Graphics/CModelRenderable.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CRenderResourcesContextSceneNode.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CScopedGraphicsDepthBias.hpp"
#include "Kyoto/Graphics/CSkinnedModelRenderable.hpp"
#include "Kyoto/Graphics/NSceneRenderGraphs.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/shared_ptr.hpp"

namespace NMaterialSilhouette {
enum { kRenderResourcesList = 0x12 }; // the scene's list with the node that has the material's name; a guess

// The names of the fields are guesses.
class CShellData final : public IShellData {
public:
  typedef TCachedToken< NMaterialInstance::CMaterialInstanceResource > TMaterial;

  inline explicit CShellData(TMaterial&& material) : mMaterial(rstl::move(material)), mSceneColorId(EMaterialDataId(0x1c)) {
    mMaterial.Lock();
    mMaterial.TryCache();
    mFlags.Set(NSceneRenderContext::kF_ReadsColor, true);
  }
  ~CShellData() override;

  TMaterial mMaterial;
  NSceneRenderContext::TFlags mFlags; // what the picture needs for it
  EMaterialDataId mSceneColorId;      // where the material wants the picture so far
};
CHECK_SIZEOF(CShellData, 0x28);

rstl::single_ptr< IShellData > create_shell_render_data(const CScene& scene) {
  const CContextSceneNode* const node = scene.GetFirstActiveContextNodeByListId(kRenderResourcesList);
  if (node != nullptr) {
    const SRenderResourcesNodeData& resources =
        static_cast< const CRenderResourcesContextSceneNode* >(node)->GetRenderResourcesNodeData();
    const CObjectId id = resources.mShellMaterial;
    if (id != CObjectId::Invalid()) {
      const rstl::strong_ptr< IObjectStore > store = CStoreManager::GetStoreById(resources.mStoreId).lock();
      if (store.get() != nullptr) {
        CShellData::TMaterial material(
            store->GetObj(NMaterialInstanceFormat::build_tag(id, CObjectId::Invalid())));
        return rstl::single_ptr< IShellData >(new ("NA", nullptr) CShellData(rstl::move(material)));
      }
    }
  }
  return rstl::single_ptr< IShellData >();
}

// First only into the depth buffer, so that the outline has a single layer. The function draws the meshes.
template < typename TRenderMeshes >
static inline void render_silhouette(const CScene& scene, CGraphicsDeviceContext& context,
                                     CSceneRenderContext& renderContext, const CAABox& bounds, IShellData& data,
                                     const TRenderMeshes& renderMeshes) {
  const CShellData& shell = static_cast< const CShellData& >(data);
  const NMaterialInstance::CMaterialInstanceResource* const material = shell.mMaterial.GetLast();
  if (material == nullptr) {
    return;
  }
  const CScopedGraphicsDepthBias depthBias(context, bounds.GetCenterPoint(), 1.f);
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  rstl::optional_object< TMaterialInstanceData_TypedSingle< CMaterialTextureRawData > > sceneColor;
  if (material->GetData()->GetTextureRawData(shell.mSceneColorId) != nullptr) {
    sceneColor.emplace(skUnknownMaterialId, TMaterialFlags(),
                       CMaterialTextureRawData(shell.mSceneColorId, renderContext.mBuffers.mColorCopy));
    instance.Append(&*sceneColor);
  }
  instance.Append(material->GetData());

  CGraphicsState previous = context.GetBoundState();
  CGraphicsState state;
  state.SetDepthMode(kDM_TestAndWrite);
  previous.SetSameStates(state);
  const CModelRenderState renderState;
  {
    const NSceneRenderGraphs::SContext pass(scene, renderContext, kMT_DepthOnly, kMP_ZPass);
    CModelRenderUtil::DisableColorWrite(context);
    context.BindState(state);
    const CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                                  &renderState, nullptr, nullptr, 1, 0);
    renderMeshes(drawContext);
    CModelRenderUtil::EnableColorWrite(context);
  }
  {
    const NSceneRenderGraphs::SContext pass(scene, renderContext, EMaterialTechnique(4), kMP_Unsorted);
    state.SetDepthMode(kDM_Test);
    state.SetBlendMode(kBM_Alpha);
    const CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                                  &renderState, nullptr, nullptr, 1, 0);
    context.BindState(state);
    renderMeshes(drawContext);
    context.BindState(previous);
  }
}

void render_skinned_silhouette(const CSkinnedModelRenderable& model, const CScene& scene,
                               CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                               const CAABox& bounds, IShellData& data) {
  render_silhouette(scene, context, renderContext, bounds, data,
                    [&](const CModelRenderableDrawContext& drawContext) {
                      model.RenderMeshesNoState(context, drawContext, kMG_4, 0, nullptr);
                    });
}

void render_model_silhouette(const CModelRenderable& model, const CScene& scene, CGraphicsDeviceContext& context,
                             CSceneRenderContext& renderContext, const CAABox& bounds, IShellData& data) {
  render_silhouette(scene, context, renderContext, bounds, data,
                    [&](const CModelRenderableDrawContext& drawContext) {
                      model.RenderMeshesNoState(context, drawContext, kMG_4, 0);
                    });
}

CShellData::~CShellData() {}

} // namespace NMaterialSilhouette

#include "MetroidPrime/CGameRenderJobMP1.hpp"

#include "Kyoto/Graphics/CBacklightContextSceneNode.hpp"
#include "Kyoto/Graphics/CBakedLightingContextSceneNode.hpp"
#include "Kyoto/Graphics/CBakedLightingFrameDataCache.hpp"
#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CDrawFilter.hpp"
#include "Kyoto/Graphics/CDrawState.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp" // for the checker: what the console's context has
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CLightGatherLightingData.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CReflectionProbeManager.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/CRenderManager.hpp"
#include "Kyoto/Graphics/CRenderPass_Bloom.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CRenderTargetStack.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneDecalManager.hpp"
#include "Kyoto/Graphics/CSceneLightCache.hpp"
#include "Kyoto/Graphics/CScenePreRenderForContextGraph.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderGraph.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneTonemapParams.hpp"
#include "Kyoto/Graphics/CScopedDepthRangeResetter.hpp"
#include "Kyoto/Graphics/CTonemapContextSceneNode.hpp"
#include "Kyoto/Graphics/NCustomRender.hpp"
#include "Kyoto/Graphics/NModelLod.hpp"
#include "Kyoto/Graphics/NReflectionProbeUtil.hpp"
#include "Kyoto/Graphics/NRenderColorAccessibility.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/NRenderTargets.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Graphics/NSceneRenderGraphs.hpp"
#include "Kyoto/Graphics/STonemapParams.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEnvFxContextSceneNodeMPT.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"
#include "MetroidPrime/CModelRenderCommandsMP1.hpp"
#include "MetroidPrime/CRenderPass_PostFX.hpp"
#include "MetroidPrime/CSceneGameDataMP1.hpp"
#include "MetroidPrime/CStreamedGeometryRenderCommandsMPT.hpp"
#include "MetroidPrime/CStreamedGeometrySceneNodeMPT.hpp"
#include "MetroidPrime/Materials/NMaterialUberPostMP1.hpp"
#include "MetroidPrime/NPostFX.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "Reprimed.hpp"

namespace {
const SGameRenderDepthRanges skDepthRanges = {{0.0390625f, 1.0f, 0.9609375f}, {0.0f, 0.0390625f, 0.0390625f}};

// By the visor: the flag of the meshes that it doesn't show. Four of them have none of their own.
constexpr int skVisorExclusions[12] = {16, 18, 16, 17, 16, 16, 16, 16, 16, 16, 16, 18};

enum { kActiveVisor_XRay = 1, kActiveVisor_Thermal = 3 }; // the names are guesses

// The numbers and letters of the messages; the names are guesses.
typedef TRenderJobMsg1<
    19, rstl::pair< rstl::ncrc_ptr< CGameRenderCommandState >, rstl::ncrc_ptr< CGuiRenderCommandState > >, 'SRCS' >
    TCommandStateMsg;
typedef TRenderJobMsg1< 20, rstl::pair< rstl::ncrc_ptr< ISceneHandle >, uchar >, 'CLFS' > TUISceneLightingMsg;

typedef CGameRenderCommandState::TCommandPtr TCommandPtr;
typedef CGuiRenderCommandState::TCommandPtr TGuiCommandPtr;
typedef rstl::growable_reserved_vector< const CGameRenderCommand*, 32 > TSortedCommands;

// The nodes of commands, for several threads. The names are guesses.
struct SCustomPreRender {
  int mNext;
  rstl::vector< CRenderSceneNode* >* mNodes;
};
struct SCustomRender {
  int mNext;
  rstl::vector< CRenderSceneNode* >* mNodes;
  const TCommandPtr* mCommands;
};
struct SCustomSorted {
  const CScene& mScene;
  CGraphicsDeviceContext& mContext;
  CSceneRenderContext& mRenderContext;
  rstl::memory_array< const TCommandPtr > mCommands;
};

inline int next_index(int& next) { return __atomic_fetch_add(&next, 1, __ATOMIC_SEQ_CST); }

void pre_render_custom(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext, void* user) {
  const SCustomPreRender& custom = *static_cast< const SCustomPreRender* >(user);
  for (CRenderSceneNode* const node : *custom.mNodes) {
    if (node != nullptr) {
      node->PreRenderForContext(scene, context, renderContext);
    }
  }
}

void pre_render_custom_concurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                  const CSceneRenderContext& renderContext, CSceneRenderBins& bins, uint, uint,
                                  void* user) {
  SCustomPreRender& custom = *static_cast< SCustomPreRender* >(user);
  for (int i = next_index(custom.mNext); i < custom.mNodes->size(); i = next_index(custom.mNext)) {
    if (CRenderSceneNode* const node = (*custom.mNodes)[i]) {
      node->PreRenderForContextConcurrent(scene, context, renderContext, bins);
    }
  }
}

void render_custom(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                   void* user) {
  const SCustomRender& custom = *static_cast< const SCustomRender* >(user);
  for (int i = 0; i < custom.mNodes->size(); ++i) {
    if (const CRenderSceneNode* const node = (*custom.mNodes)[i]) {
      node->RenderUnsortedCustom(scene, context, renderContext, custom.mCommands[i].get());
    }
  }
}

void render_custom_concurrent(const CScene& scene, CGraphicsDeviceContext& context,
                              const CSceneRenderContext& renderContext, uint, uint, void* user) {
  SCustomRender& custom = *static_cast< SCustomRender* >(user);
  for (int i = next_index(custom.mNext); i < custom.mNodes->size(); i = next_index(custom.mNext)) {
    if (const CRenderSceneNode* const node = (*custom.mNodes)[i]) {
      node->RenderUnsortedCustomConcurrent(scene, context, renderContext, custom.mCommands[i].get());
    }
  }
}

void render_sorted(void* user, uint first, uint count) {
  const SCustomSorted& custom = *static_cast< const SCustomSorted* >(user);
  for (uint i = 0; i < count; ++i) {
    CGameRenderCommand* const command = custom.mCommands[first + i].get();
    if (const CRenderSceneNode* const node = custom.mScene.GetRenderNodeByHandle(*command->GetNode())) {
      node->RenderDepthSortedCustom(custom.mScene, custom.mContext, custom.mRenderContext, command);
    }
  }
}

template < typename Ptr >
inline void render_commands_unsorted(rstl::memory_array< const Ptr > commands, const CScene& scene,
                                     CGraphicsDeviceContext& context, CSceneRenderContext& renderContext) {
  for (const Ptr& command : commands) {
    if (const CRenderSceneNode* const node = scene.GetRenderNodeByHandle(*command->GetNode())) {
      NCustomRender::render_unsorted_custom(*node, scene, context, renderContext, command.get());
    }
  }
}

template < typename Ptr >
inline void render_commands_sorted(rstl::memory_array< const Ptr > commands, const CScene& scene,
                                   CGraphicsDeviceContext& context, CSceneRenderContext& renderContext) {
  for (const Ptr& command : commands) {
    if (const CRenderSceneNode* const node = scene.GetRenderNodeByHandle(*command->GetNode())) {
      NCustomRender::render_sorted_custom(*node, scene, context, renderContext, command.get());
    }
  }
}

inline void sort_by_priority(TSortedCommands& commands) {
  rstl::sort(commands.begin(), commands.end(), [](const CGameRenderCommand* a, const CGameRenderCommand* b) {
    return a->GetPriority() < b->GetPriority();
  });
}

inline void render_by_priority(const TSortedCommands& commands, const CScene& scene, CGraphicsDeviceContext& context,
                               CSceneRenderContext& renderContext) {
  for (const CGameRenderCommand* const command : commands) {
    if (const CRenderSceneNode* const node = scene.GetRenderNodeByHandle(*command->GetNode())) {
      node->RenderPrioritySortedCustom(scene, context, renderContext, const_cast< CGameRenderCommand* >(command));
    }
  }
}
// The game's own way of the pass that clips what is too near or too far, back to what it was at the end.
class CScopedDepthClip {
public:
  inline CScopedDepthClip(CGraphicsDeviceContext& context, EDepthClipEnabled clip)
  : mContext(&context)
  , mPrevious(context.GetBoundState().GetRasterControl()) {
    Bind(SRasterControlState(clip));
  }
  inline ~CScopedDepthClip() { Bind(mPrevious); }

private:
  inline void Bind(const SRasterControlState& control) {
    CGraphicsState state;
    state.SetRasterControl(control);
    mContext->BindState(state);
  }

  CGraphicsDeviceContext* mContext;
  SRasterControlState mPrevious;
};

// The camera of what is always at the same place on the visor.
constexpr float skVisorFov = 54.43f;
constexpr float skVisorAspect = 1.375f;
constexpr float skVisorNear = 1.0f;
constexpr float skVisorFar = 4096.0f;
const SProjectionState skVisorProjection =
    SProjectionState::BuildPerspective(CAbsAngle::FromDegrees(skVisorFov), skVisorAspect, skVisorNear, skVisorFar);
const CTransform4f skVisorCamera =
    CTransform4f::LookAt(CVector3f(0.0f, 0.0f, 20.0f), CVector3f::skZeroVector, CVector3f::skUpVector, 1.9073486e-06f);
const CFrustumPlanes skVisorFrustum =
    CFrustumPlanes::BuildPerspectiveFromFOV(skVisorCamera, CAbsAngle::FromDegrees(skVisorFov), skVisorAspect,
                                            skVisorNear, skVisorFar, CFrustumPlanes::TPlaneMask(uchar(0xff)));

typedef TMaterialInstanceData_TypedSingle< CMaterialColorData > TColorMaterial;
typedef TMaterialInstanceData_TypedSingle< CMaterialTextureRawData > TTextureMaterial;
typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;

// Whether the lighting that counts has something to read it from.
inline bool has_baked_lighting(const CScene& scene) {
  if (!NRenderDebugDefaults::skEnableBakedLighting) {
    return false;
  }
  bool found = false;
  if (const auto* const nodes = scene.GetContextNodes(8)) {
    for (const CContextSceneNode* node = nodes->first(); node != nullptr; node = nodes->next(*node)) {
      if (!found && node->IsActive()) {
        found = static_cast< const CBakedLightingContextSceneNode* >(node)->GetStorage() != nullptr;
      }
    }
  }
  return found;
}

// How strong the light from behind and from above is: what the scene's nodes say on average.
inline CColor4f get_backlight(const CScene& scene) {
  float back = 0.0f;
  float top = 0.0f;
  int count = 0;
  if (const auto* const nodes = scene.GetContextNodes(13)) {
    for (const CContextSceneNode* node = nodes->first(); node != nullptr; node = nodes->next(*node)) {
      if (node->IsActive()) {
        const CBacklightContextSceneNode* const backlight = static_cast< const CBacklightContextSceneNode* >(node);
        back += backlight->GetBackCoeff();
        top += backlight->GetTopCoeff();
        ++count;
      }
    }
  }
  if (count == 0) {
    back = 1.0f;
    top = 1.0f;
  } else {
    back /= float(count);
    top /= float(count);
  }
  return CColor4f(back * NRenderDebugDefaults::skBacklightBack, top * NRenderDebugDefaults::skBacklightTop, 0.0f, 0.0f);
}

// Half the size, but not less than 4 by 1. The name is a guess.
inline void halve(NRenderTargets::SAllocDim& size) {
  const uint width = rstl::max_val(size.mWidth >> 1, 4u);
  const float height =
      width == size.mWidth ? float(size.mHeight) * 0.5f : float(width) / float(size.mWidth) * float(size.mHeight);
  size.mWidth = width;
  size.mHeight = rstl::max_val(uint(height), 1u);
}

// Half the size again and again, down to four points: one of them is drawn each time. The name is a guess.
inline bool alloc_helmet_targets(const CGraphicsTextureToken& source,
                                 rstl::growable_reserved_vector< TTexture, 10 >& textures) {
  rstl::growable_reserved_vector< NRenderTargets::SAllocRequest, 10 > requests;
  NRenderTargets::SAllocRequest request(NRenderTargets::SAllocDim::FullResolution(1),
                                        NRenderTargets::SAllocDim(source.GetWidth(), source.GetHeight(), 1),
                                        source.GetFormat(), ETextureFilter(1), NRenderTargets::kAR_0);
  while (request.mSize.mWidth != 4 || request.mSize.mHeight != 1) {
    const bool narrow = request.mSize.mWidth < 10;
    halve(request.mMaximum);
    halve(request.mSize);
    request.mResidence = NRenderTargets::EAllocResidence(narrow && request.mSize.mHeight == 1);
    rstl::reserve_by_doubling_for_push_back(requests);
    requests.push_back(request);
  }
  textures.resize(requests.size(), TTexture());
  return NRenderTargets::alloc_target_texture_2D_batched(requests.data(), requests.size(), textures.data());
}

// A command for the picture's glow, with what draws it.
struct SBloomCommand {
  inline SBloomCommand() : mCommand(nullptr), mNode(nullptr) {}
  inline SBloomCommand(const NCustomRender::CStreamedGeometryPriorityRenderCommandMPT* command,
                       const CStreamedGeometrySceneNodeMPT* node)
  : mCommand(command)
  , mNode(node) {}
  inline bool IsSet() const { return mCommand != nullptr && mNode != nullptr; }

  const NCustomRender::CStreamedGeometryPriorityRenderCommandMPT* mCommand;
  const CStreamedGeometrySceneNodeMPT* mNode;
};

// The names are guesses.
struct SBloomComposite {
  SBloomCompositeCallback mCallback;
  SBloomCommand mAdditive; // adds a color to the whole picture
  SBloomCommand mTint;     // the red edge when Samus is hit
};

// Draws the glow together with what a command of the game wants over the picture.
void composite_bloom(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target, EBlendMode mode,
                     const SScissorTestState& scissor, const TTexture& bloom, void* user) {
  const SBloomComposite& composite = *static_cast< const SBloomComposite* >(user);
  const SBloomCommand* command = &composite.mAdditive;
  if (!command->IsSet()) {
    command = &composite.mTint;
    if (!command->IsSet()) {
      return;
    }
  }
  const TTexture frame = target.GetColorAttachment(0);
  SStreamedGeometryDrawRequest request = command->mNode->GetCmdDrawRequest(*command->mCommand);
  request.mBlendMode = SBlendModeState(EBlendMode(0));

  CMaterialInstance material;
  const CMaterialInstanceData_NoData function(NMaterialUberPostMP1::get_function_desc().mTypeId, TMaterialFlags());
  const TTextureMaterial bloomTexture(skUnknownMaterialId, TMaterialFlags(),
                                      NMaterialUberPostMP1::get_bloom_texture_id(), bloom);
  const TTextureMaterial frameTexture(skUnknownMaterialId, TMaterialFlags(),
                                      NMaterialUberPostMP1::get_framebuffer_texture_id(), frame);
  material.Append(&function);
  material.Append(&bloomTexture);
  material.Append(&frameTexture);
  rstl::optional_object< CMaterialInstanceData_NoData > additive;
  if (command == &composite.mAdditive) {
    additive.emplace(skUnknownMaterialId, TMaterialFlags(1 << NMaterialUberPostMP1::get_additive_damage_signal_flag()));
    material.Append(&*additive);
  }
  rstl::optional_object< TColorMaterial > tint;
  if (command == &composite.mTint) {
    tint.emplace(skUnknownMaterialId, TMaterialFlags(), NMaterialUberPostMP1::get_radial_damage_tint_color_id(),
                 request.mTextureModColor);
    material.Append(&*tint);
  }
  CRender2D::BindStateWithScissor(context, mode, scissor);
  context.BindFrameBuffer(target);
  command->mNode->HandleExternalRequest(context, request, &material);
  context.UnBindFrameBuffer();
  context.InsertBarrier(kBT_WaitFor1);
  const_cast< NCustomRender::CStreamedGeometryPriorityRenderCommandMPT* >(command->mCommand)->x26_ = true;
}
} // namespace

CGameRenderJobMP1::CRenderZPassCustomMP1::CRenderZPassCustomMP1(CGameRenderJobMP1& job,
                                                                const CGameRenderCommandState& state,
                                                                const CGuiRenderCommandState& guiState)
: mJob(job)
, mState(state)
, mGuiState(guiState) {}

void CGameRenderJobMP1::CRenderZPassCustomMP1::RenderZPass(const CScene& scene, CGraphicsDeviceContext& context,
                                                           CSceneRenderContext& renderContext) {
  rstl::growable_reserved_vector< ushort, 128,
                                  rstl::tracked_allocator< IAllocator::ECategory(7), IAllocator::EHint(0), 8 > >
      later;
  {
    CGraphicsState state;
    state.SetColorMask(SColorMaskState::NoColorWrite(0xff));
    context.BindState(state);
  }
  if (!NReflectionProbeUtil::is_capturing()) {
    const auto helmet = mGuiState.GetSamusHelmetCommands();
    if (helmet.size() != 0) {
      const NSceneRenderGraphs::SContext pass(scene, renderContext, kMT_DepthOnly, kMP_ZPass);
      render_commands_unsorted(helmet, scene, context, renderContext);
    }
  }
  const auto prePass = mState.GetDepthPrePassCommands();
  const auto unsorted = mState.GetUnsortedCommands();
  if (prePass.size() != 0 || unsorted.size() != 0) {
    const NSceneRenderGraphs::SContext pass(scene, renderContext, kMT_DepthOnly, kMP_ZPass);
    render_commands_unsorted(prePass, scene, context, renderContext);
    for (int i = 0; i < int(unsorted.size()); ++i) {
      CGameRenderCommand* const command = unsorted[i].get();
      if (!command->GetCastsTo(NCustomRender::CNormalModelRenderCommandMP1::GetInterfaceId())) {
        continue;
      }
      const auto* const model = static_cast< const NCustomRender::CNormalModelRenderCommandMP1* >(command);
      if (!model->x45_ || model->mInstancing) {
        continue;
      }
      if (model->mFlags.GetOtherFlags().Has(EModelFlagMPT(17))) {
        later.push_back(ushort(i));
      } else if (const CRenderSceneNode* const node = scene.GetRenderNodeByHandle(*command->GetNode())) {
        NCustomRender::render_unsorted_custom(*node, scene, context, renderContext, command);
      }
    }
  }
  scene.RenderZPass(context, 0, renderContext);
  if (!later.empty()) {
    const NSceneRenderGraphs::SContext pass(scene, renderContext, kMT_DepthOnly, kMP_ZPass);
    for (const ushort index : later) {
      CGameRenderCommand* const command = mState.GetUnsortedCommands()[index].get();
      if (const CRenderSceneNode* const node = scene.GetRenderNodeByHandle(*command->GetNode())) {
        NCustomRender::render_unsorted_custom(*node, scene, context, renderContext, command);
      }
    }
  }
  {
    CGraphicsState state;
    state.SetColorMask(SColorMaskState::FullColorWrite(0xff));
    context.BindState(state);
  }
}

CGameRenderJobMP1::CGameRenderJobMP1()
: CGameRenderJob(&skDepthRanges)
, mPauseScreenTime(0.0f)
, mHelmetLightingFrame(0) {
  mDecals.AddToDecalReceiverQueryList(10);
}

CGameRenderJobMP1::~CGameRenderJobMP1() {}

CRenderJobMsg CGameRenderJobMP1::MakeSetCommandStateMsg(const rstl::ncrc_ptr< CGameRenderCommandState >& state,
                                                        const rstl::ncrc_ptr< CGuiRenderCommandState >& guiState) {
  return TCommandStateMsg::Build(
      rstl::pair< rstl::ncrc_ptr< CGameRenderCommandState >, rstl::ncrc_ptr< CGuiRenderCommandState > >(state,
                                                                                                        guiState));
}

CRenderJobMsg CGameRenderJobMP1::MakeCopyUISceneLightingMsg(const rstl::ncrc_ptr< ISceneHandle >& scene,
                                                            uchar groupId) {
  return TUISceneLightingMsg::Build(rstl::pair< rstl::ncrc_ptr< ISceneHandle >, uchar >(scene, groupId));
}

void CGameRenderJobMP1::HandleMsg(CRenderManager& manager, const CRenderJobMsg& msg) {
  switch (msg.GetMsg()) {
  case 19:
    mState = TCommandStateMsg::Get(msg).first;
    mGuiState = TCommandStateMsg::Get(msg).second;
    break;
  case 20:
    mUIScene = manager.SceneByHandle(*TUISceneLightingMsg::Get(msg).first);
    mUISceneGroup = TUISceneLightingMsg::Get(msg).second;
    break;
  default:
    CGameRenderJob::HandleMsg(manager, msg);
    break;
  }
}

CMeshDrawFilter CGameRenderJobMP1::InitMeshFilter(const CGameRenderCommandState& state) const {
  CMeshDrawFilter filter = CMeshDrawFilter::MakeIncludeExclude(state.GetInclusionMask(), state.GetExclusionMask());
  switch (const int visor = state.GetActiveVisor()) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
  case 6:
  case 8:
  case 9:
  case 11:
    filter.AppendExclusion(EMeshFlag(skVisorExclusions[visor]));
    break;
  default:
    break;
  }
  return filter;
}

void CGameRenderJobMP1::InitFrameForVisor(const CGameRenderCommandState& state, CSceneGameDataMP1& gameData,
                                          CRenderTargetStack& targets, uint& decalLists, uint& thermalDecalLists,
                                          TBakedLighting& bakedLighting) {
  gameData.mThermalData = nullptr;
  switch (state.GetActiveVisor()) {
  case kActiveVisor_XRay:
    if (mXRayData.get() == nullptr) {
      mXRayData = NRenderXRayVisor::create_render_data();
    }
    if (mXRayData.get() != nullptr) {
      const TFrameBuffer& target = targets.Top();
      targets.Push(NRenderXRayVisor::init_frame(target, state.GetXRayState(), bakedLighting, *mXRayData));
    }
    break;
  case kActiveVisor_Thermal:
    if (mThermalData.get() == nullptr) {
      mThermalData = NRenderThermalVisor::create_render_data();
    }
    if (mThermalData.get() != nullptr) {
      const SGameCommandThermalState& thermal = state.GetThermalState();
      targets.Push(NRenderThermalVisor::init_frame(targets.Top(), thermal.mTime, thermal.mScale, *mThermalData));
      gameData.mThermalData = mThermalData.get();
      decalLists = 1;
      thermalDecalLists = 2;
    }
    break;
  default:
    break;
  }
}

void CGameRenderJobMP1::InitRenderContextForVisor(const CGameRenderCommandState& state,
                                                  CSceneRenderContext& renderContext) {
  switch (state.GetActiveVisor()) {
  case kActiveVisor_XRay:
    if (mXRayData.get() != nullptr) {
      NRenderXRayVisor::init_render_context(renderContext, *mXRayData);
    }
    break;
  case kActiveVisor_Thermal:
    if (mThermalData.get() != nullptr) {
      NRenderThermalVisor::init_render_context(renderContext, *mThermalData);
    }
    break;
  default:
    break;
  }
}

void CGameRenderJobMP1::PreRenderForContextCustom(CScene& scene, CGraphicsDeviceContext& context,
                                                  CSceneRenderContext& renderContext, CGameRenderCommandState& state,
                                                  CSceneRenderBins& bins, ushort list) {
  for (const TCommandPtr& command : state.UnsortedCommands()) {
    if (CRenderSceneNode* const node = scene.RenderNodeByHandle(*command->GetNode())) {
      NCustomRender::pre_render_for_context_custom(*node, scene, context, renderContext, command.get(), bins);
    }
  }
  const auto handles = state.GetPreRenderHandles();
  mCustomNodes.clear();
  mCustomNodes.reserve(handles.size());
  for (const rstl::rc_ptr< ISceneNodeHandle >& handle : handles) {
    mCustomNodes.push_back(scene.RenderNodeByHandle(*handle));
  }
  SCustomPreRender user = {0, &mCustomNodes};
  NScene::SPreRenderForContextCustom custom(pre_render_custom, pre_render_custom_concurrent, &user);
  scene.PreRenderForContext(list, context, renderContext, user.mNodes->size() != 0 ? &custom : nullptr);
  mCustomNodes.clear();
}

void CGameRenderJobMP1::RenderSelectiveColorAttachmentClear(const CScene& scene, CGraphicsDeviceContext& context,
                                                            CSceneRenderContext& renderContext) {
  if (NReflectionProbeUtil::is_capturing()) {
    return;
  }
  const auto commands = mGuiState->GetSamusHelmetCommands();
  if (commands.size() != 0) {
    const NSceneRenderGraphs::SContext pass(scene, renderContext, kMT_DepthOnly, kMP_ZPass);
    render_commands_unsorted(commands, scene, context, renderContext);
  }
}

void CGameRenderJobMP1::RenderUnsortedCustom(CScene& scene, CGraphicsDeviceContext& context,
                                             CSceneRenderContext& renderContext, const CGameRenderCommandState& state) {
  const auto commands = state.GetUnsortedCommands();
  mCustomNodes.clear();
  mCustomNodes.reserve(commands.size());
  for (const TCommandPtr& command : commands) {
    mCustomNodes.push_back(scene.RenderNodeByHandle(*command->GetNode()));
  }
  SCustomRender user = {0, &mCustomNodes, commands.begin()};
  NScene::SRenderUnsortedCustom custom(render_custom, render_custom_concurrent, &user);
  scene.RenderUnsorted(context, renderContext, mTechnique, user.mNodes->size() != 0 ? &custom : nullptr);
}

void CGameRenderJobMP1::RenderPostOpaque(const CScene& scene, TBakedLighting& bakedLighting,
                                         CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                         const CGameRenderCommandState& state) {
  if (state.GetActiveVisor() == kActiveVisor_XRay) {
    NRenderXRayVisor::render_xray_effect(scene, bakedLighting, context, renderContext, *mXRayData,
                                         NRenderXRayVisor::EXRayPass(1));
  }
  const auto commands = state.GetPostOpaqueCommands();
  if (commands.size() == 0) {
    return;
  }
  TSortedCommands sorted;
  sorted.reserve(commands.size());
  for (const TCommandPtr& command : commands) {
    sorted.push_back(command.get());
  }
  sort_by_priority(sorted);
  render_by_priority(sorted, scene, context, renderContext);
}

void CGameRenderJobMP1::RenderDepthSortedCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                                CSceneRenderContext& renderContext,
                                                const CGameRenderCommandState& state, EMaterialTechnique technique) {
  CSceneRenderSort& sort = renderContext.mBins.Sort(kSRS_Sorted);
  if (state.GetDepthSortedCommands().size() == 0 && sort.GetEntries().empty()) {
    return;
  }
  SCustomSorted user = {scene, context, renderContext, state.GetDepthSortedCommands()};
  sort.SortFarToNear();
  const auto depths = state.GetSortedDepthInfo();
  const auto types = state.GetSortedPlaneBinInfo();
  const auto counts = state.GetSortedDepthCounts();
  scene.RenderSortedWithCustom(context, renderContext, technique, depths, types, counts, uint(user.mCommands.size()),
                               render_sorted, &user);
}

void CGameRenderJobMP1::RenderSilhouette(const CScene& scene, CGraphicsDeviceContext& context,
                                         CSceneRenderContext& renderContext, const CGameRenderCommandState& state,
                                         bool pauseScreen) {
  if (state.GetSilhouetteCommands().size() == 0) {
    return;
  }
  const NSceneRenderGraphs::SContext pass(scene, renderContext, kMT_ForwardRender, kMP_Unsorted);
  const SProjectionState& projection =
      pauseScreen ? mGuiState->GetProjectionStatePauseScreenModel() : scene.GetDrawCamera()->GetProjectionState();
  const CTransform4f& viewToWorld =
      pauseScreen ? mGuiState->GetViewToWorldPauseScreenModel() : scene.GetDrawCamera()->GetCameraToWorld();
  mSilhouettes.Render(scene, context, renderContext, projection, viewToWorld, state);
}

void CGameRenderJobMP1::RenderUnsortedThermal(const CScene& scene, CGraphicsDeviceContext& context,
                                              CSceneRenderContext& renderContext) {
  scene.RenderUnsorted(context, renderContext, EMaterialTechnique(8), nullptr);
}

void CGameRenderJobMP1::RenderUnsortedThermalCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                                    CSceneRenderContext& renderContext,
                                                    const CGameRenderCommandState& state) {
  const auto commands = state.GetUnsortedThermalCommands();
  if (commands.size() != 0) {
    const NSceneRenderGraphs::SContext pass(scene, renderContext, EMaterialTechnique(8), kMP_Unsorted);
    render_commands_unsorted(commands, scene, context, renderContext);
  }
}

void CGameRenderJobMP1::RenderDepthSortedThermalCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                                       CSceneRenderContext& renderContext,
                                                       const CGameRenderCommandState& state) {
  const auto commands = state.GetDepthSortedThermalCommands();
  if (commands.size() != 0) {
    const NSceneRenderGraphs::SContext pass(scene, renderContext, EMaterialTechnique(8), kMP_Sorted);
    render_commands_sorted(commands, scene, context, renderContext);
  }
}

void CGameRenderJobMP1::RenderVisorEffectsThermalHot(CScene& scene, CGraphicsDeviceContext& context,
                                                     CSceneRenderContext& renderContext, const TFrameBuffer& target) {
  if (mGuiState->GetVisorEffectCommands().size() == 0) {
    return;
  }
  const bool readsColor = renderContext.mBins.Flags().Has(NSceneRenderContext::kF_ReadsColor);
  NRenderUtil::CScopedFrameBufferCopyOverride copies(renderContext, scene.GetDrawCamera()->GetProjectionState().mNear);
  PreRenderVisorEffectsCustom(scene, context, renderContext, *mGuiState, target, copies);
  RenderVisorEffectsCustom(scene, context, renderContext, *mGuiState);
  renderContext.mBins.Flags().Set(NSceneRenderContext::kF_ReadsColor, readsColor);
}

void CGameRenderJobMP1::RenderAfterPostFX(CScene& scene, CGraphicsDeviceContext& context,
                                          CSceneRenderContext& renderContext, const TFrameBuffer& target,
                                          bool pauseScreen, bool xray) {
  context.BindFrameBuffer(*target);
  RenderPrioritySortedCustom(scene, context, renderContext, *mState, 0, 4);
  if (!pauseScreen) {
    RenderVisorEffects(scene, context, renderContext, target);
  }
  if (xray) {
    context.BindFrameBuffer(*target);
    TBakedLighting bakedLighting(context, scene, scene.GetDrawCamera()->GetCameraToWorld(), mRoom);
    NRenderXRayVisor::render_xray_effect(scene, bakedLighting, context, renderContext, *mXRayData,
                                         NRenderXRayVisor::EXRayPass(0));
    context.BindFrameBuffer(*target);
    RenderPrioritySortedCustom(scene, context, renderContext, *mState, 0, 0);
  }
  context.BindFrameBuffer(*target);
  mMaps.RenderToScreen(scene, context, renderContext, CGuiMapRenderManager::kMRP_Game, 19);
  if (!mHelmetLighting.valid()) {
    UpdateHelmetLighting(context);
  }
  const CMaterialInstance* const previous = renderContext.mMaterialInstance;
  CMaterialInstance instance(*previous);
  instance.Append(&*mHelmetLighting);
  renderContext.mMaterialInstance = &instance;
  RenderSamusHelmetCustom(scene, context, renderContext);
  RenderFaceReflection(scene, context, renderContext, *mState);
  renderContext.mMaterialInstance = previous;
}

void CGameRenderJobMP1::EndFrameForVisor(const CGameRenderCommandState& state, TBakedLighting& bakedLighting) {
  if (state.GetActiveVisor() == kActiveVisor_XRay) {
    NRenderXRayVisor::end_frame(bakedLighting);
  }
}

void CGameRenderJobMP1::RenderPrioritySortedCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                                   CSceneRenderContext& renderContext,
                                                   const CGameRenderCommandState& state, int firstPriority,
                                                   int lastPriority) {
  const auto commands = state.GetPrioritySortedCommands();
  if (commands.size() == 0) {
    return;
  }
  TSortedCommands sorted;
  sorted.reserve(commands.size());
  for (const TCommandPtr& command : commands) {
    if (command->GetPriority() >= firstPriority && command->GetPriority() <= lastPriority) {
      sorted.push_back(command.get());
    }
  }
  if (!sorted.empty()) {
    sort_by_priority(sorted);
    render_by_priority(sorted, scene, context, renderContext);
  }
}

void CGameRenderJobMP1::RenderVisorEffects(CScene& scene, CGraphicsDeviceContext& context,
                                           CSceneRenderContext& renderContext, const TFrameBuffer& target) {
  if (mGuiState->GetVisorEffectCommands().size() == 0) {
    return;
  }
  NRenderUtil::CScopedFrameBufferCopyOverride copies(renderContext, scene.GetDrawCamera()->GetProjectionState().mNear);
  PreRenderVisorEffectsCustom(scene, context, renderContext, *mGuiState, target, copies);
  context.BindFrameBuffer(*target);
  RenderVisorEffectsCustom(scene, context, renderContext, *mGuiState);
}

void CGameRenderJobMP1::RenderSamusHelmetCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                                CSceneRenderContext& renderContext) {
  if (NReflectionProbeUtil::is_capturing()) {
    return;
  }
  const auto commands = mGuiState->GetSamusHelmetCommands();
  if (commands.size() != 0) {
    const NSceneRenderGraphs::SContext pass(scene, renderContext, kMT_ForwardRender, kMP_Unsorted);
    render_commands_unsorted(commands, scene, context, renderContext);
  }
}

void CGameRenderJobMP1::RenderFaceReflection(const CScene& scene, CGraphicsDeviceContext& context,
                                             CSceneRenderContext& renderContext, const CGameRenderCommandState& state) {
  const auto commands = state.GetSamusFaceReflectionCommands();
  if (commands.size() != 0) {
    const NSceneRenderGraphs::SContext pass(scene, renderContext, kMT_ForwardRender, kMP_Unsorted);
    render_commands_unsorted(commands, scene, context, renderContext);
  }
}

void CGameRenderJobMP1::RenderPreVisorWorldGUICustom(const CScene& scene, CGraphicsDeviceContext& context,
                                                     CSceneRenderContext& renderContext,
                                                     const CGuiRenderCommandState& state) {
  const auto commands = state.GetPreVisorGUICommands();
  if (commands.size() != 0) {
    const NSceneRenderGraphs::SContext pass(scene, renderContext, kMT_ForwardRender, kMP_Unsorted);
    render_commands_unsorted(commands, scene, context, renderContext);
  }
}

void CGameRenderJobMP1::RenderVisorHUDCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                             CSceneRenderContext& renderContext, const CGuiRenderCommandState& state) {
  const auto commands = state.GetVisorHUDCommands();
  if (commands.size() != 0) {
    const NSceneRenderGraphs::SContext pass(scene, renderContext, kMT_ForwardRender, kMP_Unsorted);
    render_commands_unsorted(commands, scene, context, renderContext);
  }
}

void CGameRenderJobMP1::RenderPostGUI(const CScene& scene, CGraphicsDeviceContext& context,
                                      CSceneRenderContext& renderContext, const CGameRenderCommandState& state) {
  const auto commands = state.GetPostGUICommands();
  if (commands.size() == 0) {
    return;
  }
  TSortedCommands sorted;
  sorted.reserve(commands.size());
  for (const TCommandPtr& command : commands) {
    sorted.push_back(command.get());
  }
  sort_by_priority(sorted);
  render_by_priority(sorted, scene, context, renderContext);
}

void CGameRenderJobMP1::RenderPauseScreenModel(CScene& scene, CGraphicsDeviceContext& context,
                                               CSceneRenderContext& renderContext,
                                               const CGameRenderCommandState& state) {
  const auto commands = state.GetPauseScreenModelCommands();
  if (commands.size() == 0) {
    return;
  }
  context.TransformCache().BindProjectionState(mGuiState->GetProjectionStatePauseScreenModel());
  context.TransformCache().BindRetroViewToWorld(mGuiState->GetViewToWorldPauseScreenModel());
  const NSceneRenderGraphs::SContext pass(scene, renderContext, kMT_ForwardRender, kMP_Unsorted);
  render_commands_unsorted(commands, scene, context, renderContext);
}

void CGameRenderJobMP1::PreRenderVisorEffectsCustom(CScene& scene, CGraphicsDeviceContext& context,
                                                    CSceneRenderContext& renderContext,
                                                    const CGuiRenderCommandState& state, const TFrameBuffer& target,
                                                    NRenderUtil::CScopedFrameBufferCopyOverride& copies) {
  if (state.GetPreRenderHandles().size() == 0) {
    return;
  }
  const SProjectionState& projection = state.GetProjectionStateHUD();
  if (projection.mType == SProjectionState::kT_None || state.GetPreRenderHandles().size() == 0) {
    return;
  }
  CGraphicsTransformCache& transforms = context.TransformCache();
  const CTransform4f viewToWorld = transforms.GetRetroViewToWorld();
  const CMatrix4f viewToClip = transforms.GetViewToClip();
  renderContext.mBins.Flags().Set(NSceneRenderContext::kF_0, false);
  renderContext.mBins.Flags().Set(NSceneRenderContext::kF_ReadsDepth, false);
  renderContext.mBins.Flags().Set(NSceneRenderContext::kF_ReadsColor, false);
  transforms.BindProjectionState(projection);
  transforms.BindRetroViewToWorld(state.GetViewToWorldHUD());
  for (const rstl::rc_ptr< ISceneNodeHandle >& handle : state.GetPreRenderHandles()) {
    if (CRenderSceneNode* const node = scene.RenderNodeByHandle(*handle)) {
      node->PreRenderForContext(scene, context, renderContext);
      node->PreRenderForContextConcurrent(scene, context, renderContext, renderContext.mBins);
    }
  }
  transforms.BindProjection(viewToClip);
  transforms.BindRetroViewToWorld(viewToWorld);
  CopyOpaqueColorBuffer(context, renderContext, target, &mVariableRateShading, x540_, &copies,
                        NRenderUtil::TOpaqueColorBufferCopyFlags(1));
}

void CGameRenderJobMP1::RenderVisorEffectsCustom(CScene& scene, CGraphicsDeviceContext& context,
                                                 CSceneRenderContext& renderContext,
                                                 const CGuiRenderCommandState& state) {
  const auto commands = state.GetVisorEffectCommands();
  if (commands.size() == 0) {
    return;
  }
  const SProjectionState& projection = state.GetProjectionStateHUD();
  if (projection.mType == SProjectionState::kT_None) {
    return;
  }
  context.TransformCache().BindProjection(CGraphicsMath::BuildProjectionMatrix(projection));
  context.TransformCache().BindRetroViewToWorld(state.GetViewToWorldHUD());
  const NSceneRenderGraphs::SContext pass(scene, renderContext, kMT_ForwardRender, kMP_Sorted);
  const CGraphicsState& previous = context.GetBoundState();
  CGraphicsState graphicsState;
  graphicsState.SetDepthMode(SDepthModeState(kDM_Always));
  graphicsState.SetBlendMode(SBlendModeState(kBM_Alpha));
  context.BindState(graphicsState);
  const CScopedDepthRangeResetter depthRange(context, 0.0048828106f, 0.009765623f);
  render_commands_sorted(commands, scene, context, renderContext);
  context.BindExplicitState(previous);
}

void CGameRenderJobMP1::RenderEnvironmentFX(CScene& scene, CGraphicsDeviceContext& context,
                                            CSceneRenderContext& renderContext, const CCameraSceneNode& camera,
                                            const CSceneTonemapParams& tonemapParams) {
  if (CContextSceneNode* const node = scene.FirstActiveContextNodeByListId(9)) {
    static_cast< CEnvFxContextSceneNodeMPT* >(node)->Render(context, renderContext, camera, tonemapParams);
  }
}

void CGameRenderJobMP1::RenderPrimaryPass(CScene& scene, CGraphicsDeviceContext& context, const TFrameBuffer& hdr,
                                          const TFrameBuffer& content, TClearFlags clearFlags) {
  const EDepthClipEnabled depthClip = EDepthClipEnabled(!NRenderDebugDefaults::skEnableDepthClamp);
  SRasterControlState::SetDefaultDepthClip(depthClip);
  const CScopedDepthClip scopedDepthClip(context, depthClip);
  const CTonemapContextSceneNode* const tonemap = NPostFX::get_tonemap_node(scene, 2);
  const CSceneTonemapParams tonemapParams = SetupTonemapParams(context, tonemap);
  const CGameRenderCommandState& state = *mState;
  const CMeshDrawFilter meshFilter = InitMeshFilter(state);
  CSceneGameDataMP1* const gameData =
      const_cast< CSceneGameDataMP1* >(static_cast< const CSceneGameDataMP1* >(scene.GetSceneGameDataInterfacePtr()));
  if (gameData == nullptr) {
    return;
  }
  const CCameraSceneNode& cullCamera = *scene.GetCullCamera();
  const CCameraSceneNode& drawCamera = *scene.GetDrawCamera();
  const bool thermal = NRenderDebugDefaults::skAllowThermalVisor & (state.GetActiveVisor() == kActiveVisor_Thermal);
  const bool xray = state.GetActiveVisor() == kActiveVisor_XRay;
  mTechnique = EMaterialTechnique(xray ? 9 : 4);
  const NSceneRenderContext::TFlags contextFlags(xray ? 0x1100 : 0x100);

  CRenderTargetStack targets;
  targets.Push(content);
  targets.Push(hdr);
  const bool shadingAllowed = NVariableRateShading::get_support_tier() != 0 && !thermal && !xray;
  const NRenderDebugDefaults::EVariableRateShadingContent shading =
      shadingAllowed ? NRenderDebugDefaults::skVariableShadingRateContent : NRenderDebugDefaults::kVRC_Off;
  if (shading == NRenderDebugDefaults::kVRC_All) {
    NVariableRateShading::init_frame_for_content_option(mVariableRateShading, context, targets,
                                                        NRenderDebugDefaults::kVRC_All);
  }
  TBakedLighting bakedLighting(context, scene, drawCamera.GetCameraToWorld(), mRoom);
  uint decalLists = 0xffffffff;
  uint thermalDecalLists = 0;
  InitFrameForVisor(state, *gameData, targets, decalLists, thermalDecalLists, bakedLighting);
  BindCameraTransforms(context.TransformCache(), drawCamera);
  BindDefaultGraphicsState(context);

  CSceneRenderQuery query;
  if (NReflectionProbeUtil::is_capturing() || !state.CanUsePortalFrustums()) {
    query.SetFrustum(cullCamera.GetFrustum());
  } else {
    query.SetFrustums(state.GetGroupIdToFrustumIndexArray(), state.GetFrustumArray());
  }
  query.SetDrawFilter(CDrawFilter::MakeExclude(TDrawFlags(uchar(1 << 2))));
  query.SetMeshDrawFilter(meshFilter);
  if (thermal) {
    NRenderThermalVisor::init_render_query_for_cold_pass(query);
  }
  const bool autoExposure = tonemap != nullptr && tonemap->GetEnableAutoExposure();
  const bool hasTonemap = tonemap != nullptr;
  const CAABox2i viewport = targets.GetTopEffectiveViewport();
  NModelLod::CPickParams lodParams = NModelLod::BuildParamsFromCameraAndViewport(cullCamera, viewport);
  lodParams.mDistanceScale = cullCamera.GetProjectionState().mFovY.AsDegrees() / state.GetDefaultCameraVerticalFOV();
  CSceneRenderContext renderContext(scene, cullCamera.GetCameraToWorld(), viewport, nullptr, query, lodParams,
                                    tonemapParams, CSceneRenderContext::kRP_Color, contextFlags);
  if (xray) {
    renderContext.mFallbackTechnique = EMaterialTechnique(4);
    renderContext.x9a8_ = 10;
    renderContext.x9ac_ = 11;
    renderContext.x9b0_ = 12;
  }
  if (thermal) {
    renderContext.mFallbackTechnique = EMaterialTechnique(4);
    renderContext.x9a8_ = 7;
    renderContext.x9ac_ = 5;
    renderContext.x9b0_ = 6;
  }
  const TColorMaterial backlight(skUnknownMaterialId, TMaterialFlags(), kMDI_BKGL, get_backlight(scene));
  const NRenderUtil::CScopedContextOverride backlightOverride(renderContext, &backlight,
                                                              NRenderUtil::CScopedContextOverride::kOM_Before);
  renderContext.mBins.Flags().Set(NSceneRenderContext::kF_DelayedSorting, EnableDelayedSorting(scene));
  InitRenderContextForVisor(state, renderContext);
  if (autoExposure) {
    renderContext.mBins.Flags().Set(NSceneRenderContext::kF_ReadsColor, true);
  }
  NReflectionProbeUtil::SReflectionProbeOverride probeOverride;
  NReflectionProbeUtil::resolve(probeOverride, scene.ReflectionProbeManager(), context, renderContext,
                                cullCamera.GetCameraToWorld().GetTranslation());
  renderContext.mBakedLighting = bakedLighting.GetManager();
  NRenderUtil::CScopedFrameBufferCopyOverride copies(renderContext, drawCamera.GetProjectionState().mNear);
  mOcclusionQueries.Update(context);
  renderContext.mOcclusionQueries = &mOcclusionQueries;
  PreRenderForContextCustom(scene, context, renderContext, *mState, renderContext.mBins, 0);
  mMaps.RenderGame(scene, context, renderContext, 19);
  CRenderZPassCustomMP1 zPass(*this, state, *mGuiState);
  const bool hasDepth =
      InitDepthBuffer(scene, context, *targets.Top(), clearFlags, renderContext, query, drawCamera, &zPass);
  context.BindFrameBuffer(*targets.Top());
  RenderOcclusionQueries(context, renderContext, drawCamera);
  mLightGather->SetGatherMode(CRenderPass_LightGather::kGM_All);
  const CLightGatherLightingData lighting = mLightGather->Build(
      context, scene, renderContext, drawCamera, targets.Top()->GetViewportDimensions(),
      hasDepth ? targets.Top()->GetDepthAttachment() : TTexture(), CRenderPass_LightGather::kALP_No);
  const NRenderUtil::CScopedContextOverride lightingOverride(renderContext, &lighting,
                                                             NRenderUtil::CScopedContextOverride::kOM_Before);
  context.BindFrameBuffer(*targets.Top());
  RenderSelectiveColorAttachmentClear(scene, context, renderContext);
  BindDefaultGraphicsState(context);
  const TClearFlags colorFlags(uchar((clearFlags.GetBits() & ~6) | (thermal ? 1 : 0)));
  if (colorFlags.GetBits() != 0) {
    context.ClearTarget(colorFlags);
  }

  mDecals.UpdatePendingData(scene, context);
  scene.DecalManager().PrepareForFrame(context, scene, renderContext);
  mShadowDecals.clear();
  NRenderDecal::CShadowDecalManager& shadowDecals = *scene.GetShadowDecalManager();
  shadowDecals.AddToShadowReceiverQueryList(10);
  shadowDecals.ResolveAndAppendShadowNodeHandles(scene, state.GetShadowNodeHandles(), mShadowDecals);
  shadowDecals.PrepareRenderData(context, scene, renderContext, mShadowDecals);
  BindCameraTransforms(context.TransformCache(), drawCamera);
  RenderUnsortedCustom(scene, context, renderContext, state);
  {
    const NSceneRenderGraphs::SContext pass(scene, renderContext, kMT_ForwardRender, EMaterialPass(5));
    render_commands_unsorted(mState->GetUnsortedDecalCommands(), scene, context, renderContext);
    render_commands_sorted(mState->GetDepthSortedDecalCommands(), scene, context, renderContext);
  }
  mDecals.GenerateDecalGeometry(scene, context, renderContext);
  scene.DecalManager().AddToGeometryDecalReceiverList(scene, 10);
  scene.DecalManager().GenerateGeometryDecals(context, scene, renderContext);
  mDecals.RenderDecalGeometry(scene, context, renderContext, NRenderDecalMPT::SDecalRenderParams(decalLists));
  scene.DecalManager().RenderGeometryDecals(context, scene, renderContext);
  shadowDecals.RenderGeometryShadowDecals(context, scene, renderContext, mShadowDecals);
  RenderPostUnsorted(scene, context, renderContext, drawCamera, targets.GetTopEffectiveViewport());
  {
    CGraphicsState skyState;
    skyState.SetStencilMode(SStencilModeState(kStM_Mode1));
    skyState.SetStencilMask(SStencilReadWriteMask(1, 1, 1));
    const NRenderUtil::CScopedGraphicsStateOverride skyOverride(context, skyState,
                                                                NRenderUtil::CScopedGraphicsStateOverride::kBM_State);
    NCustomRender::render_skybox(scene, context, renderContext, 9, GetMaxWorldDepthRange());
  }
  CopyOpaqueDepthBuffer(context, renderContext, targets.Top(), &mVariableRateShading, &copies);
  shadowDecals.RenderScreenSpaceShadowDecals(context, scene, renderContext, mShadowDecals);
  RenderOpaqueDepthFx(scene, context, renderContext);
  RenderPostDepthFx(scene, context, renderContext, drawCamera, targets.GetTopEffectiveViewport());
  CopyOpaqueColorBuffer(
      context, renderContext, targets.Top(), &mVariableRateShading, mColorCopy, &copies,
      NRenderUtil::TOpaqueColorBufferCopyFlags(uchar(1 << NRenderUtil::kOCF_Half | 1 << NRenderUtil::kOCF_Mips)));
  if (autoExposure) {
    FeedLastFrameAverageRadianceBackToGame(context, scene);
  }
  NTonemap::set_inverse_exposure_system_value(context, renderContext.mTonemapParams, kEU_Auto);
  if (shading == NRenderDebugDefaults::kVRC_Transparent) {
    NVariableRateShading::init_frame_for_content_option(mVariableRateShading, context, targets,
                                                        NRenderDebugDefaults::kVRC_Transparent);
  }
  RenderPostOpaque(scene, bakedLighting, context, renderContext, *mState);
  PrepareTransparentDepthFx(scene, context, renderContext);
  BindDepthFxToContext(renderContext);
  BindDefaultGraphicsState(context);
  RenderDepthSortedCustom(scene, context, renderContext, state, mTechnique);
  RenderEnvironmentFX(scene, context, renderContext, drawCamera, renderContext.mTonemapParams);
  mSilhouettes.InitializeForFrame(state, renderContext, *gameData, false);

  if (thermal && mThermalData.get() != nullptr) {
    CopyOpaqueColorBuffer(context, renderContext, targets.Top(), &mVariableRateShading, mColorCopy, &copies,
                          NRenderUtil::TOpaqueColorBufferCopyFlags());
    RenderSilhouette(scene, context, renderContext, state, false);
    NRenderThermalVisor::thermal_blend_cold(scene, context, renderContext, *mThermalData);
    query.SetMeshDrawFilter(meshFilter);
    {
      NRenderThermalVisor::SModelOverrideMtrlData overrideData;
      CMaterialInstance fallback;
      CMaterialInstance instance;
      rstl::optional_object< NRenderUtil::CScopedContextOverride > hotOverride;
      rstl::optional_object< NRenderUtil::CScopedContextFallback > hotFallback;
      const CSceneGameDataMP1* const data =
          static_cast< const CSceneGameDataMP1* >(scene.GetSceneGameDataInterfacePtr());
      if (data != nullptr && data->mThermalData != nullptr) {
        NRenderThermalVisor::append_model_override_and_fallback_mtrl(
            instance, fallback, overrideData, 1.0f, 64.0f / 255.0f,
            renderContext.mTonemapParams.GetInverseExposure(kEU_Auto), rstl::optional_object< CVector4f >(),
            *data->mThermalData);
        hotOverride.emplace(renderContext, &instance, NRenderUtil::CScopedContextOverride::kOM_Before);
        hotFallback.emplace(renderContext, &fallback);
      }
      const CMeshDrawFilter savedFilter = meshFilter;
      NRenderThermalVisor::init_render_query_for_hot_pass(query);
      RenderUnsortedThermal(scene, context, renderContext);
      query.SetMeshDrawFilter(savedFilter);
      RenderUnsortedThermalCustom(scene, context, renderContext, state);
      mDecals.RenderDecalGeometry(scene, context, renderContext,
                                  NRenderDecalMPT::SDecalRenderParams(thermalDecalLists));
      RenderDepthSortedThermalCustom(scene, context, renderContext, state);
      NRenderThermalVisor::init_render_query_for_hot_pass(query);
      RenderDepthSortedCustom(scene, context, renderContext, state, EMaterialTechnique(8));
      query.SetMeshDrawFilter(savedFilter);
      RenderVisorEffectsThermalHot(scene, context, renderContext, targets.Top());
    }
    context.UnBindFrameBuffer();
  } else {
    if (mSilhouettes.HasSilhouettes()) {
      CopyOpaqueColorBuffer(context, renderContext, targets.Top(), &mVariableRateShading, mColorCopy, &copies,
                            NRenderUtil::TOpaqueColorBufferCopyFlags(uchar(1 << NRenderUtil::kOCF_Half)));
    }
    RenderSilhouette(scene, context, renderContext, state, false);
    context.UnBindFrameBuffer();
  }

  if (renderContext.mBins.GetFlags().Has(NSceneRenderContext::kF_DelayedSorting) &&
      renderContext.mBins.GetSort(kSRS_DelayedSorted).GetEntries().size() != 0) {
    BindCameraTransforms(context.TransformCache(), drawCamera);
    BindDefaultGraphicsState(context);
    context.BindFrameBuffer(*targets.Top());
    RenderDelayedSorted(scene, context, renderContext);
    context.UnBindFrameBuffer();
  }
  if (NRenderDebugDefaults::skEnableScreenSpaceLightShafts) {
    RenderScreenSpaceLightShafts(context, scene, drawCamera, targets.Top());
  }
  if (thermal && mThermalData.get() != nullptr) {
    CopyOpaqueColorBuffer(context, renderContext, targets.Top(), &mVariableRateShading, mColorCopy, &copies,
                          NRenderUtil::TOpaqueColorBufferCopyFlags());
    context.BindFrameBuffer(*targets.Top());
    NRenderThermalVisor::thermal_blend_hot(scene, context, renderContext, *mThermalData);
    context.UnBindFrameBuffer();
    context.InsertBarrier(kBT_WaitFor1);
    const TFrameBuffer drawn = targets.Pop();
    copies.ChangeData(targets.GetTopEffectiveResolution(), drawn->GetColorAttachment(0), renderContext.mBuffers.x30_);
    context.BindFrameBuffer(*targets.Top());
    NRenderThermalVisor::thermal_blend_upscale(scene, context, renderContext, *mThermalData);
  }
  if (xray) {
    context.InsertBarrier(kBT_WaitFor1);
    const TFrameBuffer drawn = targets.Pop();
    copies.ChangeData(targets.GetTopEffectiveResolution(), drawn->GetColorAttachment(0), renderContext.mBuffers.x30_);
    context.BindFrameBuffer(*targets.Top());
    NRenderXRayVisor::xray_blend_upscale(context, *mXRayData);
  }

  // With a tonemap, the picture is put together from its two sizes only by the effects on the whole of it.
  const bool finalizeInPost = hasTonemap && shadingAllowed;
  if (shading != NRenderDebugDefaults::kVRC_Off && !finalizeInPost) {
    targets.Pop();
    NVariableRateShading::finalize_for_frame(mVariableRateShading, context, &targets.Top());
  }
  if (!NReflectionProbeUtil::is_capturing()) {
    const TFrameBuffer source = targets.Pop();
    if (shading != NRenderDebugDefaults::kVRC_Off && finalizeInPost) {
      NVariableRateShading::finalize_for_frame(mVariableRateShading, context, nullptr);
      targets.Pop();
    }
    const TFrameBuffer target = targets.Top();
    RenderUberPostMP1(scene, context, renderContext, source, target,
                      TPostFxFlags(thermal || xray ? 1 << kPFF_NoColorGrade | 1 << kPFF_NoColorBlindLut : 0), *mState);
    if (source->GetViewportDimensions() != target->GetViewportDimensions()) {
      context.BindFrameBuffer(*target);
      CGraphicsState clearState;
      clearState.SetClearDepth(1.0f);
      context.BindState(clearState);
      context.ClearTarget(TClearFlags(uchar(2)));
    }
    renderContext.mAllowDepthFx = false;
    renderContext.mBufferMaterial = rstl::rc_ptr< CMaterialInstanceData >();
    RenderAfterPostFX(scene, context, renderContext, target, thermal, xray);
    targets.Pop();
  }
  EndFrameForVisor(state, bakedLighting);
  renderContext.mBufferMaterial = rstl::rc_ptr< CMaterialInstanceData >();
  renderContext.mBuffers.Clear();
}

void CGameRenderJobMP1::RenderUberPostMP1(const CScene& scene, CGraphicsDeviceContext& context,
                                          const CSceneRenderContext& renderContext, const TFrameBuffer& source,
                                          const TFrameBuffer& target, TPostFxFlags flags,
                                          const CGameRenderCommandState& state) {
  SPostFXData data = {};
  SetupUberPost(data, scene, renderContext, flags);
  SBloomComposite composite;
  if (data.mBloom != nullptr) {
    for (const TCommandPtr& command : state.GetPrioritySortedCommands()) {
      if (!command->GetCastsTo(NCustomRender::CStreamedGeometryPriorityRenderCommandMPT::GetInterfaceId())) {
        continue;
      }
      const auto& priority = static_cast< const NCustomRender::CStreamedGeometryPriorityRenderCommandMPT& >(*command);
      const auto* const node =
          static_cast< const CStreamedGeometrySceneNodeMPT* >(scene.GetRenderNodeByHandle(*command->GetNode()));
      if (node == nullptr) {
        continue;
      }
      if (priority.mUseDamageTint) {
        composite.mTint = SBloomCommand(&priority, node);
        break;
      }
      // One that adds its color to the whole picture.
      const SStreamedGeometryDrawRequest& request = node->GetCmdDrawRequest(priority);
      if (request.mRequestedBy == 1 && !request.mTexture.valid() && request.mVertexCount == 4 &&
          request.mBlendMode.mTargetMask == uint(-1) &&
          request.mBlendMode.mTargets[0].mColorEquation == EBlendEquation(0) &&
          request.mBlendMode.mTargets[0].mColorSource == EBlendFactor(6) &&
          request.mBlendMode.mTargets[0].mColorDestination == EBlendFactor(1)) {
        composite.mAdditive = SBloomCommand(&priority, node);
      }
    }
    if (composite.mAdditive.IsSet() != composite.mTint.IsSet()) {
      composite.mCallback.mFunction = composite_bloom;
      composite.mCallback.mUser = &composite;
      data.mBloomComposite = &composite.mCallback;
    }
  }
  const NRenderColorAccessibility::CScopedColorBlindRenderState colorBlind(
      flags.Has(kPFF_NoColorBlindLut) ? NRenderColorAccessibility::kCBR_Off : NRenderColorAccessibility::kCBR_On);
  mPostFX->Render(context, data, mScissor, source, target);
}

void CGameRenderJobMP1::UpdateHelmetLighting(CGraphicsDeviceContext& context) {
  mHelmetLighting.clear();
  TTexture source = context.GetBoundFrameBuffer()->GetColorAttachment(0);
  if (mHelmetMaterial.get() == nullptr) {
    mHelmetMaterial = NMaterialSimpleTexture::build_texture_sample_instance(TTexture());
  }
  if (mHelmetFrameBuffer.get() == nullptr) {
    mHelmetFrameBuffer = CGraphicsUtil::BuildEmptyFrameBuffer();
  }
  const CGraphicsState state = context.GetBoundState();
  const CGraphicsTransformCache transforms = context.TransformCache();
  CGraphicsFrameBufferToken* const bound = context.GetBoundFrameBuffer();
  CRender2D::SetupTransforms(context.TransformCache());
  context.InsertBarrier(kBT_WaitFor1);

  rstl::growable_reserved_vector< TTexture, 10 > textures;
  if (!alloc_helmet_targets(*source, textures)) {
    return;
  }
  const int frame = mHelmetLightingFrame;
  mHelmetLightingFrame = (frame + 1) % 0x7fffffff;
  static constexpr int skColumns[4] = {0, 2, 1, 3};
  const int column = skColumns[frame & 3];
  for (const TTexture& texture : textures) {
    const CVector2i size = texture->GetDimensions2D();
    const int width = int(CMath::CeilingF(float(size.GetX()) * 0.25f));
    // The first time all four.
    const SScissorTestState scissor = mHelmetLightingFrame == 1
                                          ? SScissorTestState::Disabled()
                                          : SScissorTestState(rstl::reserved_vector< CAABox2i, 4 >(
                                                1, CAABox2i(column * width, 0, column * width + width, size.GetY())));
    CRender2D::BindStateWithScissor(context, EBlendMode(0), scissor);
    mHelmetMaterial->BindTextureData(NMaterialSimpleTexture::get_texture_sample_data_id(), source);
    mHelmetFrameBuffer->ReplaceAttachments(texture, TTexture());
    context.BindFrameBuffer(*mHelmetFrameBuffer);
    CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly(context, *mHelmetMaterial);
    context.UnBindFrameBuffer();
    context.InsertBarrier(kBT_WaitFor1);
    source = texture;
  }
  context.TransformCache() = transforms;
  context.BindExplicitState(state);
  context.BindFrameBuffer(*bound);
  mHelmetMaterial->BindTextureData(NMaterialSimpleTexture::get_texture_sample_data_id(), TTexture());
  mHelmetFrameBuffer->ClearAttachments();
  mHelmetLighting.emplace(skUnknownMaterialId, TMaterialFlags(), kMDI_TCH1, source);
}

void CGameRenderJobMP1::RenderHUD(CScene& scene, CGraphicsDeviceContext& context, const TFrameBuffer& content,
                                  TClearFlags clearFlags) {
  BindDefaultGraphicsState(context);
  context.BindFrameBuffer(*content);
  const CCameraSceneNode& cullCamera = *scene.GetCullCamera();
  const CCameraSceneNode& drawCamera = *scene.GetDrawCamera();
  CSceneRenderQuery query;
  query.SetFrustum(cullCamera.GetFrustum());
  const CSceneTonemapParams tonemapParams =
      SetupTonemapParams(context, static_cast< const CTonemapContextSceneNode* >(nullptr));
  BindDefaultGraphicsState(context);
  const CColor4f backlightColor(NRenderDebugDefaults::skBacklightBack, NRenderDebugDefaults::skBacklightTop, 0.0f,
                                0.0f);
  const NSceneRenderContext::TFlags contextFlags(1 << NSceneRenderContext::kF_Jobs);
  {
    CSceneRenderContext renderContext(scene, cullCamera.GetCameraToWorld(), content->GetViewport(), nullptr, query,
                                      NModelLod::BuildParamsFromCameraAndViewport(cullCamera, content->GetViewport()),
                                      tonemapParams, CSceneRenderContext::kRP_Color, contextFlags);
    const TColorMaterial backlight(skUnknownMaterialId, TMaterialFlags(), kMDI_BKGL, backlightColor);
    const NRenderUtil::CScopedContextOverride backlightOverride(renderContext, &backlight,
                                                                NRenderUtil::CScopedContextOverride::kOM_Before);
    RenderPauseScreenElements(scene, context, renderContext, content, *mState);
    BindCameraTransforms(context.TransformCache(), drawCamera);
    RenderPreVisorWorldGUICustom(scene, context, renderContext, *mGuiState);
  }
  {
    CSceneRenderQuery visorQuery;
    visorQuery.SetFrustum(skVisorFrustum);
    CSceneRenderContext renderContext(
        scene, skVisorCamera, content->GetViewport(), nullptr, visorQuery,
        NModelLod::BuildParamsFromProjectionAndViewport(skVisorCamera, skVisorProjection, content->GetViewport()),
        tonemapParams, CSceneRenderContext::kRP_Color, contextFlags);
    const TColorMaterial backlight(skUnknownMaterialId, TMaterialFlags(), kMDI_BKGL, backlightColor);
    const NRenderUtil::CScopedContextOverride backlightOverride(renderContext, &backlight,
                                                                NRenderUtil::CScopedContextOverride::kOM_Before);
    context.BindFrameBuffer(*content);
    const float strength = mGuiState->GetStaticStrength();
    const TColorMaterial staticLines(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x3e),
                                     CColor4f(strength, mGuiState->GetStaticRandom(), 0.0f, 0.0f));
    const CMaterialInstance* const previous = renderContext.mMaterialInstance;
    CMaterialInstance material;
    if (strength > 0.0f) {
      if (previous != nullptr) {
        material = *renderContext.mMaterialInstance;
      }
      material.Append(&staticLines);
      renderContext.mMaterialInstance = &material;
      RenderVisorHUDCustom(scene, context, renderContext, *mGuiState);
      renderContext.mMaterialInstance = previous;
    } else {
      RenderVisorHUDCustom(scene, context, renderContext, *mGuiState);
    }
  }
  BindCameraTransforms(context.TransformCache(), drawCamera);
  BindDefaultGraphicsState(context);
  {
    CSceneRenderContext renderContext(scene, cullCamera.GetCameraToWorld(), content->GetViewport(), nullptr, query,
                                      NModelLod::BuildParamsFromCameraAndViewport(cullCamera, content->GetViewport()),
                                      tonemapParams, CSceneRenderContext::kRP_Color, contextFlags);
    const TColorMaterial backlight(skUnknownMaterialId, TMaterialFlags(), kMDI_BKGL, backlightColor);
    const NRenderUtil::CScopedContextOverride backlightOverride(renderContext, &backlight,
                                                                NRenderUtil::CScopedContextOverride::kOM_Before);
    RenderPostGUI(scene, context, renderContext, *mState);
    if (mGuiState->GetSamusHelmetCommands().size() != 0) {
      UpdateHelmetLighting(context);
    }
  }
  context.InsertBarrier(kBT_WaitFor1);
  context.UnBindFrameBuffer();
}

void CGameRenderJobMP1::RenderPauseScreenElements(CScene& scene, CGraphicsDeviceContext& context,
                                                  CSceneRenderContext& renderContext, const TFrameBuffer& target,
                                                  const CGameRenderCommandState& state) {
  const int pauseScreen = state.GetPauseScreen();
  if (pauseScreen == 0) {
    mPauseScreenTime = 0.0f;
    return;
  }
  constexpr float skPauseScreenPeriod = 15120.0f;
  mPauseScreenTime += PORT_TIME_STEP;
  if (mPauseScreenTime >= skPauseScreenPeriod) {
    mPauseScreenTime -= skPauseScreenPeriod;
  }
  context.SystemValues().SetAbsoluteModularTime(mPauseScreenTime);
  const bool hasUIScene = (pauseScreen | 1) == 3 && mUIScene.get() != nullptr;
  const bool postFX = hasUIScene && mPostFX.get() != nullptr;
  CRenderTargetStack targets;
  targets.Push(target);
  if (postFX) {
    const TFrameBuffer hdr = ResolveContentFrameBuffer(target->GetDepthAttachment(), GetHDRTextureFormat());
    targets.Push(hdr);
    context.BindFrameBuffer(*targets.Top());
  }
  if (pauseScreen == 1) {
    mMaps.RenderHUD(scene, context, renderContext, 19);
  }
  const CCameraSceneNode& cullCamera = *scene.GetCullCamera();
  const CCameraSceneNode& drawCamera = *scene.GetDrawCamera();
  context.ClearTarget(TClearFlags(uchar(2)));
  RenderPrioritySortedCustom(scene, context, renderContext, state, 0, 4);
  {
    NRenderUtil::CScopedFrameBufferCopyOverride copies(renderContext, drawCamera.GetProjectionState().mNear);
    const bool hasModel =
        (pauseScreen | 1) == 3 && mUIScene.get() != nullptr && mState->GetPauseScreenModelCommands().size() != 0;
    if (hasUIScene && mUIScene.get() != nullptr) {
      mUIScene->LightCache().SetHasBakedLightingData(has_baked_lighting(*mUIScene));
      const CCameraSceneNode& uiDrawCamera = *mUIScene->GetDrawCamera();
      const CCameraSceneNode& uiCullCamera = *mUIScene->GetCullCamera();
      const rstl::optional_object< uchar, true > zone = mZone;
      const rstl::optional_object< uchar, true > room = mRoom;
      if (mUISceneGroup.valid()) {
        mZone = mUISceneGroup;
        mRoom = mUISceneGroup;
      }
      NReflectionProbeUtil::SReflectionProbeOverride probeOverride;
      NReflectionProbeUtil::resolve(probeOverride, mUIScene->ReflectionProbeManager(), context, renderContext,
                                    uiCullCamera.GetCameraToWorld().GetTranslation());
      SProjectionState projection = uiDrawCamera.GetProjectionState();
      CTransform4f camera = uiDrawCamera.GetCameraToWorld();
      if (state.GetPauseScreenModelCommands().size() != 0 && mGuiState.get() != nullptr) {
        projection = mGuiState->GetProjectionStatePauseScreenModel();
        camera = mGuiState->GetViewToWorldPauseScreenModel();
      }
      context.TransformCache().BindProjectionState(projection);
      context.TransformCache().BindRetroViewToWorld(camera);
      const TBakedLighting bakedLighting(context, *mUIScene, camera, mRoom);
      renderContext.mBakedLighting = bakedLighting.GetManager();
      for (const TCommandPtr& command : state.GetPauseScreenModelCommands()) {
        if (CRenderSceneNode* const node = scene.RenderNodeByHandle(*command->GetNode())) {
          node->Simulate(scene, PORT_TIME_STEP);
        }
      }
      {
        NModelLod::CPickParams lodParams = NModelLod::BuildParamsFromCameraAndContext(uiCullCamera);
        lodParams.mDistanceScale = 0.0f;
        CSceneRenderContext modelContext(scene, camera, targets.GetTopEffectiveViewport(), nullptr,
                                         *renderContext.mQuery, lodParams, renderContext.mTonemapParams,
                                         CSceneRenderContext::kRP_Color,
                                         NSceneRenderContext::TFlags(1 << NSceneRenderContext::kF_Jobs));
        PreRenderForContextCustom(scene, context, modelContext, *mState, renderContext.mBins, 1000);
      }
      const CLightGatherLightingData lighting =
          mLightGather->Build(context, *mUIScene, renderContext, uiDrawCamera, targets.GetTopEffectiveResolution(),
                              TTexture(), CRenderPass_LightGather::kALP_No);
      const NRenderUtil::CScopedContextOverride lightingOverride(renderContext, &lighting,
                                                                 NRenderUtil::CScopedContextOverride::kOM_Before);
      context.BindFrameBuffer(*targets.Top());
      RenderPauseScreenModel(scene, context, renderContext, state);
      mZone = zone;
      mRoom = room;
    }

    const TBakedLighting bakedLighting(context, scene, drawCamera.GetCameraToWorld(), mRoom);
    renderContext.mBakedLighting = bakedLighting.GetManager();
    NReflectionProbeUtil::SReflectionProbeOverride probeOverride;
    NReflectionProbeUtil::resolve(probeOverride, scene.ReflectionProbeManager(), context, renderContext,
                                  cullCamera.GetCameraToWorld().GetTranslation());
    context.BindFrameBuffer(*targets.Top());
    RenderDepthSortedCustom(scene, context, renderContext, state, EMaterialTechnique(4));
    if (CSceneGameDataMP1* const gameData = const_cast< CSceneGameDataMP1* >(
            static_cast< const CSceneGameDataMP1* >(scene.GetSceneGameDataInterfacePtr()))) {
      mSilhouettes.InitializeForFrame(state, renderContext, *gameData, true);
      if (mSilhouettes.HasSilhouettes()) {
        CopyOpaqueColorBuffer(context, renderContext, targets.Top(), &mVariableRateShading, mColorCopy, &copies,
                              NRenderUtil::TOpaqueColorBufferCopyFlags(uchar(1 << NRenderUtil::kOCF_Half)));
      }
      RenderSilhouette(scene, context, renderContext, state, true);
    }
    if (postFX) {
      SPostFXData data = {};
      data.mTonemap = NPostFX::get_tonemap_data(*mUIScene, 2);
      data.mBloom = NPostFX::get_bloom_data(*mUIScene, 1);
      data.mColorGrade = NPostFX::get_color_grade_data(*mUIScene, 12);
      mPostFX->Render(context, data, SScissorTestState::Disabled(), targets.Top(), target);
      targets.Pop();
      context.BindFrameBuffer(*targets.Top());
    } else if (hasModel) {
      NRenderColorAccessibility::apply_color_blind_lut(NRenderColorAccessibility::kCRM_IfColorBlind,
                                                       NRenderColorAccessibility::kFBT_Bound);
    }
    {
      CMaterialInstance material(*renderContext.mMaterialInstance);
      material.Append(&*mHelmetLighting);
      const CMaterialInstance* const previous = renderContext.mMaterialInstance;
      renderContext.mMaterialInstance = &material;
      RenderSamusHelmetCustom(scene, context, renderContext);
      renderContext.mMaterialInstance = previous;
    }
    RenderFXAA(context, NFXAA::EQuality(0));
    context.BindFrameBuffer(*target);
    if (pauseScreen == 1) {
      mMaps.RenderToScreen(scene, context, renderContext, CGuiMapRenderManager::kMRP_HUD, 19);
    }
    context.BindFrameBuffer(*target);
  }
}

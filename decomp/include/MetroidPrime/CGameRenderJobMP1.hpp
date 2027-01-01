#pragma once

#include "Kyoto/Graphics/CMeshDrawFilter.hpp"
#include "Kyoto/Graphics/CShadowDecalManager.hpp"
#include "Kyoto/Graphics/NVariableRateShading.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "MetroidPrime/CGameRenderJob.hpp"
#include "MetroidPrime/CGuiMapRenderManager.hpp"
#include "MetroidPrime/CSilhouetteRenderManager.hpp"
#include "MetroidPrime/NRenderDecalMPT.hpp"
#include "MetroidPrime/NRenderThermalVisor.hpp"
#include "MetroidPrime/NRenderXRayVisor.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameRenderCommandState;
class CGuiRenderCommandState;
class CRenderSceneNode;
class CRenderTargetStack;
class CSceneGameDataMP1;
class CSceneRenderBins;
class ISceneHandle;

// Draws Prime 1: its world with what the visors make of it, Samus' helmet and face, and the interface. The names of
// the fields are guesses.
class CGameRenderJobMP1 final : public CGameRenderJob {
public:
  // Draws the depth buffer along with what the game has asked for.
  class CRenderZPassCustomMP1 : public IRenderZPassCustom {
  public:
    CRenderZPassCustomMP1(CGameRenderJobMP1& job, const CGameRenderCommandState& state,
                          const CGuiRenderCommandState& guiState);
    void RenderZPass(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext) override;

  private:
    CGameRenderJobMP1& mJob;
    const CGameRenderCommandState& mState;
    const CGuiRenderCommandState& mGuiState;
  };
  CHECK_SIZEOF(CRenderZPassCustomMP1, 0x20);

  CGameRenderJobMP1();
  ~CGameRenderJobMP1() override;
  void HandleMsg(CRenderManager& manager, const CRenderJobMsg& msg) override;

  static CRenderJobMsg MakeSetCommandStateMsg(const rstl::ncrc_ptr< CGameRenderCommandState >& state,
                                              const rstl::ncrc_ptr< CGuiRenderCommandState >& guiState);
  // The interface's scene is lit as the room with that group is.
  static CRenderJobMsg MakeCopyUISceneLightingMsg(const rstl::ncrc_ptr< ISceneHandle >& scene, uchar groupId);

protected:
  typedef NBakedLighting::CBakedLightingFrameDataCache TBakedLighting;

  void RenderPrimaryPass(CScene& scene, CGraphicsDeviceContext& context, const TFrameBuffer& hdr,
                         const TFrameBuffer& content, TClearFlags clearFlags) override;
  void RenderHUD(CScene& scene, CGraphicsDeviceContext& context, const TFrameBuffer& content,
                 TClearFlags clearFlags) override;

  CMeshDrawFilter InitMeshFilter(const CGameRenderCommandState& state) const;
  // Through the Thermal Visor, only decals of these two lists are drawn.
  void InitFrameForVisor(const CGameRenderCommandState& state, CSceneGameDataMP1& gameData, CRenderTargetStack& targets,
                         uint& decalLists, uint& thermalDecalLists, TBakedLighting& bakedLighting);
  void InitRenderContextForVisor(const CGameRenderCommandState& state, CSceneRenderContext& renderContext);
  void PreRenderForContextCustom(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                 CGameRenderCommandState& state, CSceneRenderBins& bins, ushort list);
  // What is behind Samus' helmet needn't be cleared.
  void RenderSelectiveColorAttachmentClear(const CScene& scene, CGraphicsDeviceContext& context,
                                           CSceneRenderContext& renderContext);
  void RenderUnsortedCustom(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                            const CGameRenderCommandState& state);
  void RenderPostOpaque(const CScene& scene, TBakedLighting& bakedLighting, CGraphicsDeviceContext& context,
                        CSceneRenderContext& renderContext, const CGameRenderCommandState& state);
  void RenderDepthSortedCustom(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                               const CGameRenderCommandState& state, EMaterialTechnique technique);
  void RenderEnvironmentFX(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                           const CCameraSceneNode& camera, const CSceneTonemapParams& tonemapParams);
  void RenderSilhouette(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                        const CGameRenderCommandState& state, bool pauseScreen);
  void RenderUnsortedThermal(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext);
  void RenderUnsortedThermalCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                   CSceneRenderContext& renderContext, const CGameRenderCommandState& state);
  void RenderDepthSortedThermalCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                      CSceneRenderContext& renderContext, const CGameRenderCommandState& state);
  void RenderVisorEffectsThermalHot(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                    const TFrameBuffer& target);
  void RenderUberPostMP1(const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                         const TFrameBuffer& source, const TFrameBuffer& target, TPostFxFlags flags,
                         const CGameRenderCommandState& state);
  void RenderAfterPostFX(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                         const TFrameBuffer& target, bool pauseScreen, bool xray);
  void EndFrameForVisor(const CGameRenderCommandState& state, TBakedLighting& bakedLighting);
  void UpdateHelmetLighting(CGraphicsDeviceContext& context);
  void RenderPrioritySortedCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                  CSceneRenderContext& renderContext, const CGameRenderCommandState& state,
                                  int firstPriority, int lastPriority);
  void RenderVisorEffects(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                          const TFrameBuffer& target);
  void RenderSamusHelmetCustom(const CScene& scene, CGraphicsDeviceContext& context,
                               CSceneRenderContext& renderContext);
  void RenderFaceReflection(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                            const CGameRenderCommandState& state);
  void RenderPauseScreenElements(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                 const TFrameBuffer& target, const CGameRenderCommandState& state);
  void RenderPreVisorWorldGUICustom(const CScene& scene, CGraphicsDeviceContext& context,
                                    CSceneRenderContext& renderContext, const CGuiRenderCommandState& state);
  void RenderVisorHUDCustom(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                            const CGuiRenderCommandState& state);
  void RenderPostGUI(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                     const CGameRenderCommandState& state);
  void RenderPauseScreenModel(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                              const CGameRenderCommandState& state);
  void PreRenderVisorEffectsCustom(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                   const CGuiRenderCommandState& state, const TFrameBuffer& target,
                                   NRenderUtil::CScopedFrameBufferCopyOverride& copies);
  void RenderVisorEffectsCustom(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                const CGuiRenderCommandState& state);

private:
  typedef rstl::vector< CRenderSceneNode* > TNodes;
  typedef TMaterialInstanceData_TypedSingle< CMaterialTextureRawData > TTextureMaterial;

  rstl::ncrc_ptr< CGameRenderCommandState > mState;
  rstl::ncrc_ptr< CGuiRenderCommandState > mGuiState;
  rstl::single_ptr< NRenderThermalVisor::IData > mThermalData; // made when first needed, like the next one
  rstl::single_ptr< NRenderXRayVisor::IData > mXRayData;
  CGuiMapRenderManager mMaps;
  CSilhouetteRenderManager mSilhouettes;
  NRenderDecalMPT::CDecalRenderGen mDecals;
  float mPauseScreenTime;
  rstl::ncrc_ptr< CScene > mUIScene;
  rstl::optional_object< uchar, true > mUISceneGroup;
  NRenderDecal::CShadowDecalManager::TNodes mShadowDecals;
  rstl::optional_object< TTextureMaterial > mHelmetLighting; // the picture that Samus' helmet is lit by
  TFrameBuffer mHelmetFrameBuffer;
  rstl::single_ptr< CMaterialInstanceData > mHelmetMaterial;
  TNodes mCustomNodes; // those of the commands at hand
  NVariableRateShading::SData mVariableRateShading;
  int mHelmetLightingFrame;

  friend struct SGameRenderJobMP1Layout;
};
CHECK_SIZEOF(CGameRenderJobMP1, 0x1810);

struct SGameRenderJobMP1Layout {
  CHECK_OFFSETOF(CGameRenderJobMP1, mThermalData, 0xca8);
  CHECK_OFFSETOF(CGameRenderJobMP1, mMaps, 0xcb8);
  CHECK_OFFSETOF(CGameRenderJobMP1, mSilhouettes, 0x14b8);
  CHECK_OFFSETOF(CGameRenderJobMP1, mDecals, 0x14d8);
  CHECK_OFFSETOF(CGameRenderJobMP1, mUIScene, 0x1730);
  CHECK_OFFSETOF(CGameRenderJobMP1, mShadowDecals, 0x1748);
  CHECK_OFFSETOF(CGameRenderJobMP1, mHelmetLighting, 0x1758);
  CHECK_OFFSETOF(CGameRenderJobMP1, mHelmetFrameBuffer, 0x17b8);
  CHECK_OFFSETOF(CGameRenderJobMP1, mCustomNodes, 0x17d0);
  CHECK_OFFSETOF(CGameRenderJobMP1, mVariableRateShading, 0x17e0);
};

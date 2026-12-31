#pragma once

#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "MetroidPrime/CGuiMapRenderManager.hpp"
#include "types.h"

class CCameraSceneNode;
class CGraphicsDeviceContext;
class CScene;
class CSceneRenderQuery;

// Draws the user interface with its maps.
class CGameUIRenderJob : public IRenderJob {
public:
  CGameUIRenderJob();
  ~CGameUIRenderJob() override;
  void Execute(CRenderManager& manager, CScene* scene) override;
  void HandleMsg(CRenderManager& manager, const CRenderJobMsg& msg) override;

private:
  void RenderPrimaryPass(CGraphicsDeviceContext& context, CScene& scene);
  void BindCameraTransforms(CGraphicsDeviceContext& context, const CCameraSceneNode& camera);
  void RenderZPass(CGraphicsDeviceContext& context, CScene& scene, const CSceneRenderQuery& query,
                   const CCameraSceneNode& camera);

  CGuiMapRenderManager mMaps; // the name is a guess
};
CHECK_SIZEOF(CGameUIRenderJob, 0x808);

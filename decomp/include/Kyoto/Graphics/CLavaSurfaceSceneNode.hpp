#pragma once

#include "Kyoto/Graphics/CFluidSurfaceDynamicsSim.hpp"
#include "Kyoto/Graphics/CLavaSurfaceSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CModelRenderable.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CMaterialInstance;

// The surface of lava, which flows around what is in it. The names of the fields are guesses.
class CLavaSurfaceSceneNode : public CRenderSceneNode {
public:
  CLavaSurfaceSceneNode(CScene& scene, TNodeId id, const CLavaSurfaceSceneNodeCreateData& createData,
                        const rstl::ncrc_ptr< CLavaSurfaceSceneNodeData >& data);
  ~CLavaSurfaceSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void PreRenderForScene(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderUnsortedEntryConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext,
                                     const SSceneRenderSortEntry& entry) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

  void SetTime(float time);

protected:
  void UpdateSurfaceDynamics(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext);
  // The instance gets the surface's material too.
  void RenderAllNoState(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                        CMaterialInstance& instance, const CMaterialInstance* fallback) const;
  inline bool IsMaterialReady() const { return mMaterialReady; } // the name is a guess

private:
  void UpdateModelReadiness(CScene& scene);
  void UpdateMaterialReadiness();
  void SetupMaterialData();
  void UpdateSurfaceMaterial(CMaterialInstanceData& material, const SLavaSurfaceDynamicData& surface) const;
  float ColliderFlowImpulse(const CVector4f& collider);
  // Both ways from 0 to 1 over the model, and the radius.
  CVector4f PlaceColliderInFlowSpace(const CVector4f& collider);

  CModelRenderable mModel;
  CAABox mBounds;
  float mTime;
  CFluidSurfaceDynamicsSim mSimulation;
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
  bool mMaterialReady : 1;
  CLavaSurfaceSceneNodeCreateData mCreateData;
};
CHECK_SIZEOF(CLavaSurfaceSceneNode, 0x5c8);

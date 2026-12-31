#pragma once

#include "Kyoto/Graphics/CGraphicsConstantBufferToken.hpp"
#include "Kyoto/Graphics/CSceneBufferCache.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneTonemapParams.hpp"
#include "Kyoto/Graphics/NModelLod.hpp"
#include "Kyoto/Graphics/NRenderMemory.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

class CBakedLightingManager;
class CGraphicsDeviceContext;
class CMaterialInstance;
class CReflectionProbeManager;
class CScene;
class CSceneRenderQuery;

// What a scene is being drawn for: its camera and pass, and everything that is in the picture. The names of the fields
// are guesses.
class CSceneRenderContext {
public:
  enum ERenderPass : int { kRP_Color, kRP_1, kRP_2, kRP_3 }; // the names are guesses

  // Draws with another technique for as long as it lives.
  class CScopedMaterialPass {
  public:
    CScopedMaterialPass(CSceneRenderContext& context, EMaterialTechnique technique, EMaterialPass pass);
    ~CScopedMaterialPass();

  private:
    CSceneRenderContext& mContext;
    EMaterialTechnique mTechnique;
    EMaterialPass mPass;
  };

  CSceneRenderContext(CScene& scene, const CTransform4f& camera, const CAABox2i& viewport,
                      const CMaterialInstance* instance, const CSceneRenderQuery& query,
                      const NModelLod::CPickParams& lodParams, const CSceneTonemapParams& tonemapParams,
                      ERenderPass pass, NSceneRenderContext::TFlags flags);
  ~CSceneRenderContext();

  bool AllowInstancedRender() const;
  void SetAllowInstancedRender(bool allow);
  void FinalizeInstancedBin(CScene& scene, CGraphicsDeviceContext& context);
  bool IsColorPass() const;

  // What everything in the scene is drawn with besides its own material.
  inline const CMaterialInstance* GetMaterialInstance() const { return mMaterialInstance; }
  inline EMaterialTechnique GetTechnique() const { return mTechnique; }
  inline EMaterialPass GetPass() const { return mPass; }

  NRenderMemory::TAllocator mAllocator;
  const CMaterialInstance* mMaterialInstance;
  const CMaterialInstance* mFallbackMaterialInstance; // when something can't be drawn with the other
  const CSceneRenderQuery* mQuery;
  CTransform4f mCamera;
  CAABox2i mViewport;
  CSceneRenderBins mBins;
  CSceneBufferCache mBuffers;
  rstl::rc_ptr< CMaterialInstanceData > mBufferMaterial; // the copies of what was drawn so far, for the shaders
  ERenderPass mRenderPass;
  EMaterialTechnique mTechnique;
  EMaterialPass mPass;
  NModelLod::CPickParams mLodParams;
  CSceneTonemapParams mTonemapParams;
  rstl::rc_ptr< CMaterialInstanceData > mVertexPaintMaterial;
  const NHardwareOcclusion::CQueryStore* mOcclusionQueries;
  const CBakedLightingManager* mBakedLighting;
  const void* x998_;
  bool mAllowInstancedRender;
  bool mAllowDepthFx;
  EMaterialTechnique mFallbackTechnique;
  int x9a8_;
  int x9ac_;
  int x9b0_;
};
CHECK_SIZEOF(CSceneRenderContext, 0x9b8);
CHECK_OFFSETOF(CSceneRenderContext, mBins, 0x70);
CHECK_OFFSETOF(CSceneRenderContext, mBufferMaterial, 0x900);
CHECK_OFFSETOF(CSceneRenderContext, mTechnique, 0x914);
CHECK_OFFSETOF(CSceneRenderContext, mLodParams, 0x91c);
CHECK_OFFSETOF(CSceneRenderContext, mTonemapParams, 0x968);
CHECK_OFFSETOF(CSceneRenderContext, mVertexPaintMaterial, 0x978);
CHECK_OFFSETOF(CSceneRenderContext, mOcclusionQueries, 0x988);
CHECK_OFFSETOF(CSceneRenderContext, mFallbackTechnique, 0x9a4);

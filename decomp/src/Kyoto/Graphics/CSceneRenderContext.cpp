#include "Kyoto/Graphics/CSceneRenderContext.hpp"

#include "Kyoto/Graphics/CScene.hpp"
#include "Reprimed.hpp"

CSceneRenderContext::CSceneRenderContext(CScene& scene, const CTransform4f& camera, const CAABox2i& viewport,
                                         const CMaterialInstance* instance, const CSceneRenderQuery& query,
                                         const NModelLod::CPickParams& lodParams,
                                         const CSceneTonemapParams& tonemapParams, ERenderPass pass,
                                         NSceneRenderContext::TFlags flags)
: mAllocator(0x10000)
, mMaterialInstance(instance)
, mFallbackMaterialInstance(nullptr)
, mQuery(&query)
, mCamera(camera)
, mViewport(viewport)
, mBins(mAllocator, mCamera, flags)
, mRenderPass(pass)
, mTechnique(kMT_Invalid)
, mPass(kMP_Invalid)
, mLodParams(lodParams)
, mTonemapParams(tonemapParams)
, mVertexPaintMaterial(scene.GetVertexPaintMaterial())
, mOcclusionQueries(nullptr)
, mBakedLighting(nullptr)
, x998_(nullptr)
, mAllowInstancedRender(true)
, mAllowDepthFx(true)
, mFallbackTechnique(kMT_Invalid)
, x9a8_(7)
, x9ac_(5)
, x9b0_(6) {
  mBins.Flags() = NSceneRenderContext::TFlags(mBins.GetFlags().GetBits() | 0xc0);
#ifdef REPRIMED
  reprimed_lod_params(&mLodParams);
#endif
}

CSceneRenderContext::~CSceneRenderContext() {}

bool CSceneRenderContext::AllowInstancedRender() const { return mAllowInstancedRender; }

void CSceneRenderContext::SetAllowInstancedRender(bool allow) { mAllowInstancedRender = allow; }

void CSceneRenderContext::FinalizeInstancedBin(CScene& scene, CGraphicsDeviceContext& context) {
  mBins.Instanced().SetRenderInstancedManager(scene.GetRenderInstancedManager());
  mBins.Instanced().FinalizeInstanceBuffers(context);
}

bool CSceneRenderContext::IsColorPass() const { return uint(mRenderPass) < 2; }

CSceneRenderContext::CScopedMaterialPass::CScopedMaterialPass(CSceneRenderContext& context,
                                                              EMaterialTechnique technique, EMaterialPass pass)
: mContext(context), mTechnique(context.mTechnique), mPass(context.mPass) {
  context.mTechnique = technique;
  context.mPass = pass;
}

CSceneRenderContext::CScopedMaterialPass::~CScopedMaterialPass() {
  mContext.mTechnique = mTechnique;
  mContext.mPass = mPass;
}

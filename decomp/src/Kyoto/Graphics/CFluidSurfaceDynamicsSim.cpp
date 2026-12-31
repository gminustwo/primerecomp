#include "Kyoto/Graphics/CFluidSurfaceDynamicsSim.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/NMaterialWaterSurfaceDynamics.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "Kyoto/Materials/TPODMaterialData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

static const int kUpdatesUntilReset = 432000; // two hours at 60 a second
static const CColor4f kClearColor(0.f, 0.f, 0.f, 1.f);

void NFluidSurfaceDynamicsSim::SFluidDynamicsCollisionInfo::Clear() {
  for (SFluidDynamicsCollider& collider : mColliders) {
    collider.mPosition = CVector4f::skZeroVector;
    collider.mImpulse = CVector4f::skZeroVector;
  }
}

CFluidSurfaceDynamicsSim::CDynamicsMaterialInstanceData::CDynamicsMaterialInstanceData(
    const rstl::ncrc_ptr< CMaterialInstanceData >& data, const CMaterialTextureData* flowBoundary)
: CMaterialInstanceData_PassThrough(NMaterialWaterSurfaceDynamics::get_function_desc().mTypeId, TMaterialFlags(), data)
, mFlowBoundary(flowBoundary) {
  mDataMask.Add(TMaterialDataMask(NMaterialWaterSurfaceDynamics::get_flow_boundary_texture_id()));
}

bool CFluidSurfaceDynamicsSim::CDynamicsMaterialInstanceData::IsReady() const {
  return CMaterialInstanceData_PassThrough::IsReady() && mFlowBoundary != nullptr && mFlowBoundary->IsReady();
}

const CMaterialTextureData*
CFluidSurfaceDynamicsSim::CDynamicsMaterialInstanceData::GetTextureData(EMaterialDataId id) const {
  if (id == NMaterialWaterSurfaceDynamics::get_flow_boundary_texture_id()) {
    return mFlowBoundary;
  }
  return CMaterialInstanceData_PassThrough::GetTextureData(id);
}

CFluidSurfaceDynamicsSim::CFluidSurfaceDynamicsSim()
: xd8_(0.5f)
, xdc_(0.2f)
, mStepsPerSecond(60.f)
, mSteps(0.f)
, mTime(-1.f)
, mTimeStep(0.f)
, mStepCount(0)
, mWidth(1)
, mHeight(1)
, mColliderCount(0)
, mUpdatesUntilReset(kUpdatesUntilReset)
, mReset(false) {
  InitSimulationScissorState(mScissors, rstl::reserved_vector< CAABox2i, 8 >(), CVector2i::skZeroVector);
}

void CFluidSurfaceDynamicsSim::InitSimulationScissorState(rstl::reserved_vector< SScissorTestState, 8 >& scissors,
                                                          const rstl::reserved_vector< CAABox2i, 8 >& rects,
                                                          const CVector2i& size) {
  scissors.clear();
  if (rects.empty()) {
    scissors.push_back(SScissorTestState::Disabled());
    return;
  }
  const CAABox2i whole(0, 0, size.GetX(), size.GetY());
  for (const CAABox2i& rect : rects) {
    scissors.push_back(SScissorTestState::Enabled(CGraphicsMath::ConvertTopLeftViewportBoxToRetroI(
        CAABox2i::GetBooleanIntersection(whole, rect), size.GetY())));
  }
}

void CFluidSurfaceDynamicsSim::BuildDynamicsMaterial(const CMaterialTextureData* flowBoundary, float x0xd8,
                                                     float x0xdc, float stepsPerSecond, bool keepInitialDensity) {
  rstl::ncrc_ptr< CMaterialInstanceData > material;
  {
    CMaterialInstanceDataBuilder builder;
    builder.AddInt(NMaterialWaterSurfaceDynamics::get_shader_mode_id(), 0)
        .AddTextureRaw(NMaterialWaterSurfaceDynamics::get_current_state_texture_id0(), TTexture())
        .AddTextureRaw(NMaterialWaterSurfaceDynamics::get_current_state_texture_id1(), TTexture())
        .AddTextureRaw(NMaterialWaterSurfaceDynamics::get_current_state_texture_id2(), TTexture())
        .EmplaceComplexData< TPODMaterialData< SFluidDynamicsParams > >(NMaterialWaterSurfaceDynamics::get_params_id(),
                                                                        SFluidDynamicsParams());
    material = rstl::ncrc_ptr< CMaterialInstanceData >(
        builder.Finalize(NMaterialWaterSurfaceDynamics::get_function_desc().mTypeId, TMaterialFlags()).release());
  }

  mWidth = flowBoundary->GetTexture()->GetWidth();
  mHeight = flowBoundary->GetTexture()->GetHeight();
  for (SSurfaceDynamicsTarget& target : mTargets) {
    target.mState0 = CGraphicsUtil::BuildTextureForRenderTarget(mWidth, mHeight, kTFmt_Rgba32Float, ETextureFilter(1),
                                                                ETextureWrap(4), ETextureBorder(0));
    target.mState1 = CGraphicsUtil::BuildTextureForRenderTarget(mWidth, mHeight, kTFmt_Rgba32Float, ETextureFilter(1),
                                                                ETextureWrap(4), ETextureBorder(0));
    target.mState2 = CGraphicsUtil::BuildTextureForRenderTarget(mWidth, mHeight, kTFmt_R32Float, ETextureFilter(1),
                                                                ETextureWrap(4), ETextureBorder(0));
    target.mDensity = CGraphicsUtil::BuildTextureForRenderTarget(mWidth, mHeight, kTFmt_R16Float, ETextureFilter(1),
                                                                 ETextureWrap(4), ETextureBorder(0));
    const TFrameBuffer frameBuffer = CGraphicsUtil::BuildFrameBufferFromTextures(
        {target.mState0, target.mState1, target.mState2, target.mDensity});
    target.mFrameBuffer = frameBuffer;
  }
  mBlendedDensity = CGraphicsUtil::BuildTextureForRenderTarget(mWidth, mHeight, kTFmt_R16Float, ETextureFilter(1),
                                                               ETextureWrap(4), ETextureBorder(0));
  mBlendFrameBuffer = CGraphicsUtil::BuildFrameBufferFromTexture<>(mBlendedDensity);
  if (keepInitialDensity) {
    mInitialDensity = CGraphicsUtil::BuildTextureForRenderTarget(mWidth, mHeight, kTFmt_R16Float, ETextureFilter(1),
                                                                 ETextureWrap(4), ETextureBorder(0));
  }
  mMaterial.reset(new ("NA", nullptr) CDynamicsMaterialInstanceData(material, flowBoundary));
  xd8_ = x0xd8;
  xdc_ = x0xdc;
  mStepsPerSecond = stepsPerSecond;
}

void CFluidSurfaceDynamicsSim::UpdateDynamicsMaterial(const CMaterialTextureData* flowBoundary, float x0xdc,
                                                      float stepsPerSecond) {
  if (flowBoundary == nullptr || mMaterial.get() == nullptr) {
    return;
  }
  const CGraphicsTextureToken* texture = flowBoundary->GetTexture();
  if (texture == nullptr || texture->GetWidth() != mWidth || texture->GetHeight() != mHeight) {
    return;
  }
  mMaterial->mFlowBoundary = flowBoundary;
  mReset = true;
  mUpdatesUntilReset = kUpdatesUntilReset;
  xdc_ = x0xdc;
  mStepsPerSecond = stepsPerSecond;
}

void CFluidSurfaceDynamicsSim::SetSimulationRects(const rstl::reserved_vector< CAABox2i, 8 >& rects,
                                                  const CVector2i& size) {
  InitSimulationScissorState(mScissors, rects, size);
}

void CFluidSurfaceDynamicsSim::StoreCollision(const CVector4f& position, const CVector4f& impulse) {
  if (mColliderCount >= 2) {
    return;
  }
  NFluidSurfaceDynamicsSim::SFluidDynamicsCollider& collider = mParams.mCollision.mColliders[mColliderCount];
  collider.mPosition = position;
  collider.mImpulse = impulse;
  ++mColliderCount;
}

void CFluidSurfaceDynamicsSim::SetTime(float time) {
  const float last = mTime;
  mTime = time;
  const float step = last > 0.f ? CMath::FastMax(0.f, time - last) : 0.f;
  mTimeStep = CMath::FastMin(step, 1.f / 30.f);
}

void CFluidSurfaceDynamicsSim::DrawSimulationRects(CGraphicsDeviceContext& context) {
  for (const SScissorTestState& scissor : mScissors) {
    CRender2D::BindStateWithScissor(context, kBM_Opaque, scissor);
    CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, *mMaterial);
  }
}

void CFluidSurfaceDynamicsSim::BindState(const SSurfaceDynamicsTarget& target) {
  mMaterial->BindTextureData(NMaterialWaterSurfaceDynamics::get_current_state_texture_id0(), target.mState0);
  mMaterial->BindTextureData(NMaterialWaterSurfaceDynamics::get_current_state_texture_id1(), target.mState1);
  mMaterial->BindTextureData(NMaterialWaterSurfaceDynamics::get_current_state_texture_id2(), target.mState2);
}

CVector4f CFluidSurfaceDynamicsSim::GetSimulationParams() const { return CVector4f(xd8_, mTimeStep, xdc_, 0.f); }

const CFluidSurfaceDynamicsSim::TTexture
CFluidSurfaceDynamicsSim::Update(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                 bool initial) {
  if (mMaterial.get() == nullptr) {
    return TTexture();
  }
  CMaterialData* data = mMaterial->ComplexData(NMaterialWaterSurfaceDynamics::get_params_id());
  if (data == nullptr) {
    return TTexture();
  }
  SFluidDynamicsParams& params = static_cast< TPODMaterialData< SFluidDynamicsParams >* >(data)->Get();

  --mUpdatesUntilReset;
  if (mStepCount < 2 || mUpdatesUntilReset == 0 || mReset) {
    InitializeSurfaceDynamics(context);
    mReset = false;
    mUpdatesUntilReset = kUpdatesUntilReset;
  }
  if (initial && mInitialDensity.get() != nullptr) {
    return mInitialDensity;
  }

  mMaterial->BindIntData(NMaterialWaterSurfaceDynamics::get_shader_mode_id(), 1);
  uint last = mStepCount & 1;
  uint next = last ^ 1;
  mSteps += mStepsPerSecond * mTimeStep;
  bool collided = false;
  while (mSteps >= 1.f) {
    params.mTexelStep = ComputeTexelStepSizes(mTargets[0]);
    params.mSimulation = GetSimulationParams();
    if (!collided) {
      params.mCollision = mParams.mCollision;
    }
    BindState(mTargets[last]);
    context.BindFrameBuffer(*mTargets[next].mFrameBuffer);
    DrawSimulationRects(context);
    context.InsertBarrier(EBarrierType(0));
    CRender2D::BindStateWithScissor(context, kBM_Opaque, SScissorTestState::Disabled());
    if (!collided) {
      mParams.mCollision.Clear();
      params.mCollision.Clear();
      mColliderCount = 0;
    }
    collided = true;
    mSteps -= 1.f;
    ++mStepCount;
    last = mStepCount & 1;
    next = last ^ 1;
  }
  if (__builtin_fabsf(mSteps) < 1e-05f) {
    return mTargets[next].mDensity;
  }

  mMaterial->BindIntData(NMaterialWaterSurfaceDynamics::get_shader_mode_id(), 2);
  params.mSimulation = CVector4f(0.f, mSteps, 0.f, 0.f);
  mMaterial->BindTextureData(NMaterialWaterSurfaceDynamics::get_current_state_texture_id0(), mTargets[next].mDensity);
  mMaterial->BindTextureData(NMaterialWaterSurfaceDynamics::get_current_state_texture_id1(), mTargets[last].mDensity);
  context.BindFrameBuffer(*mBlendFrameBuffer);
  DrawSimulationRects(context);
  context.InsertBarrier(EBarrierType(0));
  CRender2D::BindStateWithScissor(context, kBM_Opaque, SScissorTestState::Disabled());
  return mBlendedDensity;
}

void CFluidSurfaceDynamicsSim::InitializeSurfaceDynamics(CGraphicsDeviceContext& context) {
  mMaterial->BindIntData(NMaterialWaterSurfaceDynamics::get_shader_mode_id(), 0);
  SFluidDynamicsParams& params =
      static_cast< TPODMaterialData< SFluidDynamicsParams >* >(
          mMaterial->ComplexData(NMaterialWaterSurfaceDynamics::get_params_id()))
          ->Get();
  const uint first = mStepCount;
  // Only where something is simulated: the rest has to be cleared.
  const bool clear = !(mScissors.size() == 1 && mScissors[0].mBoxes.empty());
  if (clear) {
    CGraphicsState state;
    state.SetClearColor(kClearColor);
    context.BindState(state);
  }
  for (int i = 0; i < 2; ++i) {
    const uint last = mStepCount & 1;
    params.mTexelStep = ComputeTexelStepSizes(mTargets[0]);
    params.mSimulation = GetSimulationParams();
    BindState(mTargets[last]);
    context.BindFrameBuffer(*mTargets[last ^ 1].mFrameBuffer);
    if (clear) {
      context.ClearTarget(CClearTargets(1 << kCT_Color));
    }
    DrawSimulationRects(context);
    context.InsertBarrier(EBarrierType(1));
    CRender2D::BindStateWithScissor(context, kBM_Opaque, SScissorTestState::Disabled());
    ++mStepCount;
  }
  if (mInitialDensity.get() != nullptr) {
    context.CopyTexture(*mTargets[~first & 1].mDensity, 0, 0, *mInitialDensity, 0, 0);
    context.InsertBarrier(EBarrierType(0));
  }
  if (clear && mBlendFrameBuffer.get() != nullptr) {
    context.BindFrameBuffer(*mBlendFrameBuffer);
    context.ClearTarget(CClearTargets(1 << kCT_Color));
  }
}

CVector4f CFluidSurfaceDynamicsSim::ComputeTexelStepSizes(const SSurfaceDynamicsTarget& target) {
  const float x = FastReciprocalF(float(uint(target.mFrameBuffer->GetWidth())));
  const float y = FastReciprocalF(float(uint(target.mFrameBuffer->GetHeight())));
  return CVector4f(x, y, x, y);
}

const CFluidSurfaceDynamicsSim::TTexture& CFluidSurfaceDynamicsSim::GetNeutralDensityTexture() {
  return CGraphicsUtilCache::Get()->GetBlackTexture();
}

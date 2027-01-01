#include "Kyoto/Particles/CParticleDynamicRenderState.hpp"

#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/CCustomMaterialDataDescription.hpp"
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "Kyoto/Particles/SSwooshParticleRenderData.hpp"

SParticleDynamicCustomMaterialData::SParticleDynamicCustomMaterialData() {}

void SParticleDynamicCustomMaterialData::Update(NEvaluator::CVarContext& ctx, int count, float* vars,
                                                const CCustomMaterialDataDescription* system,
                                                const CCustomMaterialDataDescription* particle,
                                                const CTextureTransformCustomMaterialDataDescription* transforms) {
  if (system != nullptr) {
    UpdateCustomMaterialVariables_System(ctx, system);
  }
  if (particle != nullptr) {
    const CParticleDescription& description = **ctx.mSystem->mDescription;
    particle->FillInInstanceMaterialData(ctx, count,
                                         description.mStaticRenderState->GetCustomMaterialData()->mInstancingSlotCount,
                                         description.mParticleVars->GetVarCount(), vars, mParticleVars);
  }
  if (transforms != nullptr) {
    UpdateCustomMaterialVariables_TextureTransform(ctx, nullptr, count, vars, transforms);
  }
}

void SParticleDynamicCustomMaterialData::UpdateCustomMaterialVariables_System(
    const NEvaluator::CVarContext& ctx, const CCustomMaterialDataDescription* description) {
  if (mSystemVars.get() == nullptr) {
    const CMaterialInstanceData* material = nullptr;
    const TToken< NMaterialInstance::CMaterialInstanceResource >* const token =
        (**ctx.mSystem->mDescription).mStaticRenderState->GetMaterialInstanceResourceToken();
    if (token != nullptr && token->HasReference() && token->HasLoaded()) {
      const TLockedToken< NMaterialInstance::CMaterialInstanceResource > resource(*token);
      if (resource->IsLoadedAndReady()) {
        material = resource->GetData();
      }
    }
    mSystemVars = description->BuildUniformMaterialData(ctx, material);
  }
  description->FillInUniformMaterialData(ctx, *mSystemVars);
}

void SParticleDynamicCustomMaterialData::UpdateCustomMaterialVariables_TextureTransform(
    NEvaluator::CVarContext& ctx, const uint* indices, int count, float* vars,
    const CTextureTransformCustomMaterialDataDescription* description) {
  const int varCount = (**ctx.mSystem->mDescription).mParticleVars->GetVarCount();
  const int vectors = description->GetPerElementStorageSizeInVector4fs() * count;
  mTransforms.resize(vectors * 4);
  rstl::memory_array< CVector4f > out(reinterpret_cast< CVector4f* >(mTransforms.data()), vectors);
  if (indices != nullptr) {
    description->FillInParticleTextureTransformMaterialData_WithParticleIndices(ctx, vars, indices, count, varCount, out);
  } else {
    description->FillInParticleTextureTransformMaterialData(ctx, vars, count, varCount, out);
  }
}

void SParticleDynamicCustomMaterialData::Update_Electric2(
    NEvaluator::CVarContext& ctx, const uint* bolts, int boltCount, int nodeCount, float* boltVars, float* nodeVars,
    uint nodeVarCount, const CCustomMaterialDataDescription* system, const CCustomMaterialDataDescription* particle,
    const CTextureTransformCustomMaterialDataDescription* transforms) {
  if (system != nullptr) {
    UpdateCustomMaterialVariables_System(ctx, system);
  }
  if (particle != nullptr) {
    particle->FillInInstanceMaterialData_Electric2(
        ctx, bolts, boltCount, nodeCount,
        (**ctx.mSystem->mDescription).mStaticRenderState->GetCustomMaterialData()->mInstancingSlotCount, nodeVarCount,
        nodeVars, mParticleVars);
  }
  if (transforms != nullptr) {
    UpdateCustomMaterialVariables_TextureTransform(ctx, bolts, boltCount, boltVars, transforms);
  }
}

SModelParticleRenderData::SModelParticleRenderData()
: mPosition(CVector3f::skZeroVector)
, mModelLifetime(0.f)
, mColor(CColor4f16::Black())
, mIntensity(1.f)
, mAlphaSlice(0.f)
, mFadeIn(0.f)
, mColorRow(0.f)
, mOpacityRow(0.f)
, mStartTime(0)
, mTransform(CTransform4f::skIdentity)
, mModel(-1)
, mUV(SUVElementSet::Default())
, mIndUV(SUVElementSet::Default()) {
  mDiffuseTransform.mValid = false;
  mAlphaTransform.mValid = false;
  mThresholdTransform.mValid = false;
  mColorTransform.mValid = false;
  mOpacityTransform.mValid = false;
}

SSwooshParticleRenderData::SSwooshParticleRenderData()
: mIntensity(1.f)
, mCurrentNode(-1)
, mAliveCount(0)
, mAllowGaps(false)
, mUV(SUVElementSet::Default())
, mTextureSpan(0)
, mDiffuseSlice(0.f)
, mAlphaSlice(0.f)
, mModulationColor(uchar(0), uchar(0), uchar(0), uchar(255)) {
  mDiffuseTransform.mValid = false;
  mAlphaTransform.mValid = false;
  mThresholdTransform.mValid = false;
  mColorTransform.mValid = false;
  mOpacityTransform.mValid = false;
}

CParticleDynamicRenderState::CParticleDynamicRenderState()
: mRefCount(0)
, mModelCount(0)
, mModelCapacity(0)
, mGlobalOffset(CVector3f::skZeroVector)
, mBounds(CAABox::skZeroBox)
, mUpdateTimeOffset(0.f)
, mOpacity(1.f)
, xd8_(1.f)
, xdc_(0.f)
, mFadeIn(0.f)
, mSoftness(0.f)
, mColorRow(0.f)
, mOpacityRow(0.f)
, mMaxParticles(1) {}

CParticleDynamicRenderState::~CParticleDynamicRenderState() {}

void CParticleDynamicRenderState::intrusive_dec_ref(CParticleDynamicRenderState* state) {
  const int count = __atomic_sub_fetch(&state->mRefCount, 1, __ATOMIC_ACQ_REL);
  if (state != nullptr && count <= 0) {
    delete state;
  }
}

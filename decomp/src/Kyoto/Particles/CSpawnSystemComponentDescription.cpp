#include "Kyoto/Particles/CSpawnSystemComponentDescription.hpp"

#include "Kyoto/Particles/CAddVarBuilder.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CMoverElement.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"

CSpawnSystemComponentDescription::CSpawnSystemComponentDescription(CBuildContext& ctx,
                                                                   CInputStream& in)
: mMover(nullptr) {
  CParticleDataFactory::GetClassID(in);
  VarBuilder(ctx);
  mMover = CParticleDataFactory::GetMoverElement(ctx, in, NEvaluator::kVC_Component, mIndex);
}

CSpawnSystemComponentDescription::~CSpawnSystemComponentDescription() {}

bool CSpawnSystemComponentDescription::Compile(CBuildContext& ctx) {
  CAddVarBuilder* const builder = VarBuilder(ctx);
  InitAddlVarAddresses(builder);
  mVars.reset(builder->Compile(ctx));
  return true;
}

bool CSpawnSystemComponentDescription::InitAddlVarAddresses(CAddVarBuilder* builder) {
  if (mMover.get() != nullptr) {
    mPositionVar =
        builder->AddDefinedVar(NEvaluator::kVC_Component, NEvaluator::kVT_Mover, 0, mMover.get());
  }
  return true;
}

void CSpawnSystemComponentDescription::FinalizeRef(CBuildContext& ctx) {
  CAddVarBuilder* const builder = VarBuilder(ctx);
  if (mPositionVar.mHasId) {
    mPositionVar = builder->FinalizeRef(ctx, mPositionVar);
  }
}

bool CSpawnSystemComponentDescription::ClearCompile() {
  if (mVars.get() != nullptr) {
    mVars->ClearCompile();
  }
  return true;
}

void CSpawnSystemComponentDescription::PostCompileAndFinalize(
    const CGenDescription::SChildSystems& systems) {
  NEvaluator::SAddVarAddress& rotation = mMover.get()->RotationAddlVarAddr();
  NEvaluator::SAddVarAddress& position = mMover.get()->PositionAddlVarAddr();
  NEvaluator::SAddVarAddress& scale = mMover.get()->ScaleAddlVarAddr();
  if (!rotation.mHasId) {
    rotation = systems.mRotationVar;
  }
  if (!position.mHasId) {
    position = systems.mTranslationVar;
  }
  if (!scale.mHasId) {
    scale = systems.mScaleVar;
  }
}

#include "Kyoto/Particles/CAddVarSystem.hpp"

CAddVarSystem::CAddVarSystem(int initCount, int updateCount, CAdditionalEval* evals, int varCount)
: IElement(NEvaluator::kVT_Description, NEvaluator::kET_AddVarSystem)
, mInitEvals(evals)
, mUpdateEvals(evals + initCount)
, mInitCount(short(initCount))
, mUpdateCount(short(updateCount))
, mVarCount(varCount) {}

CAddVarSystem::~CAddVarSystem() {
  if (mInitEvals != nullptr) {
    // The updates' are the same elements.
    for (int i = 0; i < mInitCount; ++i) {
      delete mInitEvals[i].GetElement();
    }
    CMemory::Free(mInitEvals);
    mInitEvals = nullptr;
  }
}

void CAddVarSystem::GatherInputs() {
  ReserveInputs(mInitCount);
  for (int i = 0; i < mInitCount; ++i) {
    AddInput(mInitEvals[i].GetElement());
  }
  IElement::GatherInputs();
}

bool CAddVarSystem::ClearCompile() {
  for (int i = 0; i < mInitCount; ++i) {
    if (IElement* const element = mInitEvals[i].GetElement()) {
      element->ClearCompile();
    }
  }
  return IElement::ClearCompile();
}

void CAddVarSystem::Init(const NEvaluator::CVarContext& ctx, float* vars) const {
  for (int i = 0; i < mInitCount; ++i) {
    mInitEvals[i].Evaluate(ctx, ctx.mTimes[NEvaluator::kVCT_System].mTime, vars);
  }
}

void CAddVarSystem::_Init_Particle(const NEvaluator::CVarContext& ctx, int frame,
                                   float* vars) const {
  for (int i = 0; i < mInitCount; ++i) {
    mInitEvals[i].Evaluate(ctx, frame, vars);
  }
}

void CAddVarSystem::_Init_Component(const NEvaluator::CVarContext& ctx, int frame,
                                    float* vars) const {
  for (int i = 0; i < mInitCount; ++i) {
    mInitEvals[i].Evaluate(ctx, frame, vars);
  }
}

void CAddVarSystem::_Init_SubParticle(const NEvaluator::CVarContext& ctx, int frame,
                                      float* vars) const {
  for (int i = 0; i < mInitCount; ++i) {
    mInitEvals[i].Evaluate(ctx, frame, vars);
  }
}

void CAddVarSystem::Update(const NEvaluator::CVarContext& ctx, float* vars) const {
  for (int i = 0; i < mUpdateCount; ++i) {
    mUpdateEvals[i].Evaluate(ctx, ctx.mTimes[NEvaluator::kVCT_System].mTime, vars);
  }
}

void CAddVarSystem::_Update_Particle(const NEvaluator::CVarContext& ctx, int frame,
                                     float* vars) const {
  for (int i = 0; i < mUpdateCount; ++i) {
    mUpdateEvals[i].Evaluate(ctx, frame, vars);
  }
}

void CAddVarSystem::_Update_Component(const NEvaluator::CVarContext& ctx, int frame,
                                      float* vars) const {
  for (int i = 0; i < mUpdateCount; ++i) {
    mUpdateEvals[i].Evaluate(ctx, frame, vars);
  }
}

void CAddVarSystem::_Update_SubParticle(const NEvaluator::CVarContext& ctx, int frame,
                                        float* vars) const {
  for (int i = 0; i < mUpdateCount; ++i) {
    mUpdateEvals[i].Evaluate(ctx, frame, vars);
  }
}

void CAddVarSystem::HACK_ForceUpdateSysAndEmitter(const NEvaluator::CVarContext& ctx,
                                                  float* vars) const {
  for (int i = 0; i < mUpdateCount; ++i) {
    mUpdateEvals[i].Evaluate(ctx, ctx.mTimes[NEvaluator::kVCT_System].mTime, vars);
  }
}

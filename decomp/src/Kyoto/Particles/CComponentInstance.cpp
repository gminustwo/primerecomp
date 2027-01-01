#include "Kyoto/Particles/CComponentInstance.hpp"

#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/CComponentDescription.hpp"

CComponentInstance::CComponentInstance(const CComponentDescription& description,
                                       NEvaluator::CVarContext& ctx)
: mDescription(description), mFrame(0) {
  if (const CAddVarSystem* vars = mDescription.GetVars()) {
    mVars.Alloc(vars->GetVarCount());
    ctx.mVars[NEvaluator::kVC_Component] = mVars.get();
    vars->_Init_Component(ctx, 0, mVars.get());
  }
}

void CComponentInstance::Update(NEvaluator::CVarContext& ctx) {
  ++mFrame;
  HACK_ForceUpdate(ctx);
}

void CComponentInstance::HACK_ForceUpdate(NEvaluator::CVarContext& ctx) {
  if (const CAddVarSystem* vars = mDescription.GetVars()) {
    ctx.mVars[NEvaluator::kVC_Component] = mVars.get();
    vars->_Update_Component(ctx, mFrame, mVars.get());
  }
}

CComponentInstance::~CComponentInstance() {}

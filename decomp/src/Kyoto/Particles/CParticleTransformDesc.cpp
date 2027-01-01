#include "Kyoto/Particles/CParticleTransformDesc.hpp"

#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"

CParticleTransformDesc::CParticleTransformDesc()
: CParticleDescription(NParticle::kPT_Transform) {}

CParticleTransformDesc::~CParticleTransformDesc() = default;

bool CParticleTransformDesc::Compile(CBuildContext& ctx) {
  CParticleDescription::Compile(ctx);
  ctx.VarBuilder(NEvaluator::kVC_System, 0xffff)->AddOp(CAdditionalEval::kAO_CopySharedPtrData);
  mSystemVars.reset(ctx.CompileAddVars(NEvaluator::kVC_System));
  FinalizeRef(ctx);
  ClearCompile();
  IElement::StatView();
  return true;
}

uint CParticleTransformDesc::ResType() { return 'XFRM'; }

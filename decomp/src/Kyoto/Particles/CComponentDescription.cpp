#include "Kyoto/Particles/CComponentDescription.hpp"

#include "Kyoto/Particles/CBuildContext.hpp"

CComponentDescription::~CComponentDescription() {}

bool CComponentDescription::Compile(CBuildContext& ctx) { return true; }

void CComponentDescription::FinalizeRef(CBuildContext& ctx) {}

bool CComponentDescription::ClearCompile() { return true; }

CComponentDescription::CComponentDescription() : mIndex(0xffff) {}

CAddVarBuilder* CComponentDescription::VarBuilder(CBuildContext& ctx) {
  return ctx.IndexedVarBuilder(NEvaluator::kVC_Component, mIndex);
}

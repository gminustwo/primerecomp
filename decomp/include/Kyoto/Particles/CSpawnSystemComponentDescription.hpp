#pragma once

#include "Kyoto/Particles/CComponentDescription.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "types.h"

class CAddVarBuilder;
class CBuildContext;
class CInputStream;

// How the effects that another one starts move from there. The names of the members are guesses.
class CSpawnSystemComponentDescription : public CComponentDescription {
public:
  CSpawnSystemComponentDescription(CBuildContext& ctx, CInputStream& in);
  ~CSpawnSystemComponentDescription() override;

  bool Compile(CBuildContext& ctx) override;
  void FinalizeRef(CBuildContext& ctx) override;
  bool ClearCompile() override;

  bool InitAddlVarAddresses(CAddVarBuilder* builder);
  // What the mover doesn't have of its own comes from the system that starts them.
  void PostCompileAndFinalize(const CGenDescription::SChildSystems& systems);

  inline const CMoverElement* GetMover() const { return mMover.get(); } // guess

private:
  NEvaluator::SAddVarAddress mPositionVar;
  CElementTypeMover mMover;
};
CHECK_SIZEOF(CSpawnSystemComponentDescription, 0x20);

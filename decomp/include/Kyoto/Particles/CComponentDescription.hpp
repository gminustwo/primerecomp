#pragma once

#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAddVarBuilder;
class CBuildContext;

// A part of an effect that has variables of its own.
class CComponentDescription {
public:
  CComponentDescription();
  virtual ~CComponentDescription();
  virtual bool Compile(CBuildContext& ctx);
  virtual void FinalizeRef(CBuildContext& ctx);
  virtual bool ClearCompile();

  CAddVarBuilder* VarBuilder(CBuildContext& ctx);

  inline const CAddVarSystem* GetVars() const { return mVars.get(); }

protected:
  rstl::single_ptr< CAddVarSystem > mVars;
  ushort mIndex; // of its variables in the build context, 0xffff: not known yet
};
CHECK_SIZEOF(CComponentDescription, 0x18);

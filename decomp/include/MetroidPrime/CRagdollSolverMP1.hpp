#pragma once

#include "Kyoto/Animation/CCharSolver.hpp"
#include "Kyoto/Animation/NRagdoll.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "types.h"

// Poses a character by its ragdoll.
class CRagdollSolverMP1 : public CCharSolver {
public:
  CRagdollSolverMP1(const CStringHashedCase& name);
  ~CRagdollSolverMP1() override;
  virtual void Prime(CChar& chr) = 0; // the name is a guess

  inline NRagdoll::SRagdollInst* GetInst() const { return mInst.get(); }

protected:
  rstl::intrusive_ptr< NRagdoll::SRagdollInst > mInst;
};
CHECK_SIZEOF(CRagdollSolverMP1, 0x40);

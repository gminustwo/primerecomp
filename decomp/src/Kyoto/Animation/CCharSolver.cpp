#include "Kyoto/Animation/CCharSolver.hpp"

CCharSolver::CCharSolver(const CStringHashedCase& name)
: mName(name), mRefCount(0), mEnabled(true), mIsIK(false), mNext(nullptr) {}

CCharSolver::~CCharSolver() {}

void CCharSolver::intrusive_dec_ref(CCharSolver* solver) {
  if (__atomic_sub_fetch(&solver->mRefCount, 1, __ATOMIC_ACQ_REL) == 0) {
    delete solver;
  }
}

void CCharSolver::Enable(bool enable) { mEnabled = enable; }

void CCharSolver::AddNext(const rstl::intrusive_ptr< CCharSolver >& solver) { mNext = solver; }

bool CCharSolver::Start() {
  Enable(true);
  return true;
}

bool CCharSolver::Stop(bool) {
  Enable(false);
  return true;
}

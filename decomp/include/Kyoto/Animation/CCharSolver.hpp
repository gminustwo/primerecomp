#pragma once

#include "Kyoto/CStringHashedCase.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "types.h"

class CChar;

// Changes a character's finished pose. They are in a list. The names of the fields are guesses.
class CCharSolver {
public:
  CCharSolver(const CStringHashedCase& name);
  virtual ~CCharSolver();
  virtual bool Process(CChar& chr) = 0;
  virtual bool Start();
  virtual bool Stop(bool now);
  virtual void Enable(bool enable);
  virtual void AddNext(const rstl::intrusive_ptr< CCharSolver >& solver);

  static inline void intrusive_add_ref(CCharSolver* solver) {
    __atomic_fetch_add(&solver->mRefCount, 1, __ATOMIC_ACQ_REL);
  }
  static void intrusive_dec_ref(CCharSolver* solver);

  inline const CStringHashedCase& GetName() const { return mName; }
  inline CCharSolver* GetNext() const { return mNext.get(); }
  inline bool IsEnabled() const { return mEnabled; }
  inline void SetIsEnabled(bool enabled) { mEnabled = enabled; } // without the call
  inline void SetIsIK(bool ik) { mIsIK = ik; }
  inline bool IsIK() const { return mIsIK; }

private:
  CStringHashedCase mName;
  int mRefCount;
  bool mEnabled;
  bool mIsIK; // it came with the character
  rstl::intrusive_ptr< CCharSolver > mNext;
};
CHECK_SIZEOF(CCharSolver, 0x38);

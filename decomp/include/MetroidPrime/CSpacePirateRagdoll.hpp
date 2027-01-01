#pragma once
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "MetroidPrime/CRagdollSolverMP1.hpp"

// Poses the space pirate by its ragdoll.
class CSpacePirateRagdoll : public CRagdollSolverMP1 {
public:
  static const CStringHashedCase skStaticName;

  CSpacePirateRagdoll();
  ~CSpacePirateRagdoll() override;
  static rstl::intrusive_ptr< CCharSolver > Create(const CChar* chr);
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }
  bool Process(CChar& chr) override;
  void Prime(CChar& chr) override;

private:
  bool Init(const CChar* chr);
};
CHECK_SIZEOF(CSpacePirateRagdoll, 0x40);

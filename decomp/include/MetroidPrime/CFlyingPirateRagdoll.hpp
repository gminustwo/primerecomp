#pragma once
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "MetroidPrime/CRagdollSolverMP1.hpp"

// Poses the flying pirate by its ragdoll.
class CFlyingPirateRagdoll : public CRagdollSolverMP1 {
public:
  static const CStringHashedCase skStaticName;

  CFlyingPirateRagdoll();
  ~CFlyingPirateRagdoll() override;
  static rstl::intrusive_ptr< CCharSolver > Create(const CChar* chr);
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }
  bool Process(CChar& chr) override;
  void Prime(CChar& chr) override;

private:
  bool Init(const CChar* chr);
};
CHECK_SIZEOF(CFlyingPirateRagdoll, 0x40);

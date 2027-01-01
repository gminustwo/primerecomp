#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "rstl/pair.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Leaves energy, missiles or power bombs behind, by chance and by what the player needs.
class CScriptPickupGeneratorMP1 : public CEntityMP1 {
public:
  CScriptPickupGeneratorMP1(const CEntityInfoMP1& info, const CVector3f& offset, float frequency);
  ~CScriptPickupGeneratorMP1() override;

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

private:
  void ResetSpawnNothingCounter();
  void GetTargets(CStateManager& mgr, TUniqueId sender, rstl::vector< TUniqueId >& targets) const;
  float GetSpawnablePickups(CStateManager& mgr, rstl::vector< rstl::pair< float, CGuid > >& pickups);
  void SpawnPickup(CStateManager& mgr, CGuid pickupId, TUniqueId targetId, TUniqueId sender);
  float GetNothingPossibility() const;

  CVector3f mOffset;
  float mFrequency;
  float mCounter;
  ushort mNumLoaded; // new: the pickups it has made

  friend struct SScriptPickupGeneratorMP1Layout;
};
struct SScriptPickupGeneratorMP1Layout {
  CHECK_OFFSETOF(CScriptPickupGeneratorMP1, mOffset, 0x1c);
  CHECK_OFFSETOF(CScriptPickupGeneratorMP1, mNumLoaded, 0x30);
};
CHECK_SIZEOF(CScriptPickupGeneratorMP1, 0x38);

#pragma once
#include "MetroidPrime/CActorMP1.hpp"
#include "types.h"

class CVector3f;

// Draws the fish of the clouds that it is connected to, or drives them away.
class CFishCloudModifierMP1 : public CActorMP1 {
public:
  CFishCloudModifierMP1(const CEntityInfoMP1& info, const CVector3f& pos, bool isRepulsor,
                        bool swirl, float radius, float priority);
  ~CFishCloudModifierMP1() override = default;

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  void AddSelf(CStateManager& mgr);
  void RemoveSelf(CStateManager& mgr);

private:
  float mRadius;
  float mPriority;
  bool mIsRepulsor;
  bool mSwirl;

  friend struct SFishCloudModifierMP1Layout;
};
CHECK_SIZEOF(CFishCloudModifierMP1, 0x200);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SFishCloudModifierMP1Layout {
  CHECK_OFFSETOF(CFishCloudModifierMP1, mRadius, 0x1e8);
};
#pragma clang diagnostic pop

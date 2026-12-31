#pragma once

#include "MetroidPrime/CActorMP1.hpp"
#include "types.h"

// Where a creature jumps from, and where to: its waypoint and the one after that.
class CScriptAiJumpPointMP1 : public CActorMP1 {
public:
  CScriptAiJumpPointMP1(const CEntityInfoMP1& info, const CTransform4f& xf, float apex);
  ~CScriptAiJumpPointMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;

  bool GetInUse(TUniqueId id) const;
  void SetInUse(bool inUse);

  // The names are the GameCube game's.
  inline float GetJumpApex() const { return mApex; }
  inline TUniqueId GetJumpPoint() const { return mCurrentWaypoint; }
  inline TUniqueId GetJumpTarget() const { return mNextWaypoint; }

private:
  float mApex;
  rstl::optional_object< CAABox > mTouchBounds;
  TUniqueId mOccupant;
  TUniqueId mCurrentWaypoint;
  TUniqueId mNextWaypoint;
  float mTimeRemaining;
  bool mInUse : 1;

  friend struct SScriptAiJumpPointMP1Layout;
};
CHECK_SIZEOF(CScriptAiJumpPointMP1, 0x240);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptAiJumpPointMP1Layout {
  CHECK_OFFSETOF(CScriptAiJumpPointMP1, mApex, 0x1e8);
  CHECK_OFFSETOF(CScriptAiJumpPointMP1, mTouchBounds, 0x1ec);
  CHECK_OFFSETOF(CScriptAiJumpPointMP1, mOccupant, 0x208);
  CHECK_OFFSETOF(CScriptAiJumpPointMP1, mTimeRemaining, 0x214);
};
#pragma clang diagnostic pop

#pragma once

#include "MetroidPrime/CActorMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// Where a space pirate can take cover, for one of them at a time.
class CScriptCoverPointMP1 : public CActorMP1 {
public:
  CScriptCoverPointMP1(const CEntityInfoMP1& info, const CTransform4f& xf, uint flags, bool crouch,
                       float horizontalAngle, float verticalAngle, float coverTime);
  ~CScriptCoverPointMP1() override {}

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;

  uint GetAttackDirection() const; // a pas::ECoverDirection's bits, with the others below
  bool ShouldCrouch() const;
  bool ShouldStay() const;
  bool ShouldWallHang() const;
  bool ShouldLandHere() const;
  float GetCosHorizontalAngle() const;
  float GetSinSqVerticalAngle() const;
  bool Blown(const CVector3f& a, const CVector3f& b, float c, CStateManager& mgr) const;
  bool Blown(const CVector3f& pos) const;
  bool GetInUse(TUniqueId id) const;
  void SetInUse(bool inUse);

  // The names are the GameCube game's.
  inline void Reserve(TUniqueId id) { mOccupant = id; }
  inline TUniqueId GetRetreating() const { return mRetreating; }

private:
  uint mFlags;
  float mCosHorizontalAngle;
  float mSinVerticalAngle;
  float mCoverTime;
  bool mCrouch : 1;
  bool mInUse : 1;
  TUniqueId mOccupant;
  TUniqueId mRetreating;
  rstl::optional_object< CAABox > mTouchBounds;
  float mTimeLeft;

  friend struct SScriptCoverPointMP1Layout;
};
CHECK_SIZEOF(CScriptCoverPointMP1, 0x240);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptCoverPointMP1Layout {
  CHECK_OFFSETOF(CScriptCoverPointMP1, mFlags, 0x1e8);
  CHECK_OFFSETOF(CScriptCoverPointMP1, mOccupant, 0x1fc);
  CHECK_OFFSETOF(CScriptCoverPointMP1, mTimeLeft, 0x220);
};
#pragma clang diagnostic pop

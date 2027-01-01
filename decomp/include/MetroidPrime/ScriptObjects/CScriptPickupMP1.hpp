#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CGenDescription;
class CQuaternion;

class CScriptPickupMP1 : public CActorMP1 {
public:
  CScriptPickupMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                   const CActorParametersMP1& actor, const CAABox& box, int itemType, int amount, int capacity,
                   float possibility, float lifeTime, float fadeInTime, float startDelay, CObjectId pickupEffect,
                   CVector3f effectOffset, bool writeDepthFirst, bool generated);
  ~CScriptPickupMP1() override;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;
  CVector3f GetOrbitPosition(const CStateManager& mgr) const override;

  void Stop();
  void MoveToOR(const CVector3f& offset);
  void RotateToOR(const CQuaternion& rotation);
  void SetVelocityWR(const CVector3f& velocity);
  CAABox GetBoundingBox() const;
  CPlayerStateMP1::EItemType GetItem() const;
  float GetPossibility() const;
  void SetWasGenerated();

private:
  void CheckItemForGalleryUnlock(CPlayerStateMP1::EItemType type, CStateManager& mgr);

  static const float kFadeTime;
  static float sSuckDistance;

  CPlayerStateMP1::EItemType mItemType;
  int mAmount;
  int mCapacity;
  float mPossibility;
  float mFadeInTime;
  float mLifeTime; // 0: for ever
  float mCurTime;
  float mTractorTime;
  float mDelayTimer;
  rstl::optional_object< TCachedToken< CGenDescription > > mPickupEffect;
  CAABox mBounds;
  CVector3f mVelocity;
  CVector3f mEffectOffset;
  bool mGenerated : 1;
  bool mInTractor : 1;
  bool mTractorTest : 1;
  bool mWriteDepthFirst; // guess

  friend struct SScriptPickupMP1Layout;
};
struct SScriptPickupMP1Layout {
  CHECK_OFFSETOF(CScriptPickupMP1, mItemType, 0x1e8);
  CHECK_OFFSETOF(CScriptPickupMP1, mPickupEffect, 0x20c);
  CHECK_OFFSETOF(CScriptPickupMP1, mBounds, 0x228);
  CHECK_OFFSETOF(CScriptPickupMP1, mWriteDepthFirst, 0x259);
};
CHECK_SIZEOF(CScriptPickupMP1, 0x280);

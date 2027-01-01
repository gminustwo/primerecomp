#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CElectricDescription;
class CGenDescription;
class CParticleElectric2Description;

// Something that splashes on the visor if it happens near enough and in view.
class CScriptVisorGooMP1 : public CActorMP1 {
public:
  CScriptVisorGooMP1(const CEntityInfoMP1& info, const CTransform4f& xf, CObjectId particle,
                     CObjectId electric, float minRange, float maxRange, float chanceMinRange,
                     float chanceMaxRange, const CColor4f& color, CObjectId sfx, bool noViewCheck);
  ~CScriptVisorGooMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;

  bool IsElectricValid() const;
  bool IsElectricLoaded() const;
  bool CanAddVisorGooSplat(const CStateManager& mgr, const CVector3f& pos) const;

private:
  TToken< CGenDescription > mParticle;
  rstl::optional_object< TToken< CElectricDescription > > mElectric;
  rstl::optional_object< TToken< CParticleElectric2Description > > mElectric2;
  CObjectId mSfx;
  CObjectId mParticleId;
  CObjectId mElectricId; // never set
  float mMinRange;
  float mMaxRange;
  float mChanceMinRange;
  float mChanceMaxRange;
  CColor4f mColor;
  bool mViewCheck : 1;

  friend struct SScriptVisorGooMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptVisorGooMP1Layout {
  CHECK_OFFSETOF(CScriptVisorGooMP1, mParticle, 0x1e8);
  CHECK_OFFSETOF(CScriptVisorGooMP1, mElectric2, 0x20c);
  CHECK_OFFSETOF(CScriptVisorGooMP1, mSfx, 0x220);
  CHECK_OFFSETOF(CScriptVisorGooMP1, mMinRange, 0x250);
  CHECK_OFFSETOF(CScriptVisorGooMP1, mColor, 0x260);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CScriptVisorGooMP1, 0x280);

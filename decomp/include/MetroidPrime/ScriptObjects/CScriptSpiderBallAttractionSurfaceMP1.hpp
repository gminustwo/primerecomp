#pragma once

#include "MetroidPrime/CActorMP1.hpp"
#include "types.h"

// Pulls the spider ball in.
class CScriptSpiderBallAttractionSurfaceMP1 : public CActorMP1 {
public:
  CScriptSpiderBallAttractionSurfaceMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                                        const CVector3f& scale);
  ~CScriptSpiderBallAttractionSurfaceMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;

  inline const CVector3f& GetScale() const { return mScale; }

private:
  CVector3f mScale;
  CAABox mBounds; // turned, around the origin

  friend struct SScriptSpiderBallAttractionSurfaceMP1Layout;
};
CHECK_SIZEOF(CScriptSpiderBallAttractionSurfaceMP1, 0x240);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptSpiderBallAttractionSurfaceMP1Layout {
  CHECK_OFFSETOF(CScriptSpiderBallAttractionSurfaceMP1, mScale, 0x1e8);
  CHECK_OFFSETOF(CScriptSpiderBallAttractionSurfaceMP1, mBounds, 0x1f4);
};
#pragma clang diagnostic pop

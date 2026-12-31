#pragma once

#include "Collision/COBBox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "types.h"

// A turned box that notices the player. The names are the GameCube game's.
class CCameraHintTriggerMP1 : public CActorMP1 {
public:
  CCameraHintTriggerMP1(const CEntityInfoMP1& info, const CVector3f& scale, const CTransform4f& xf,
                        bool deactivateOnEnter, bool deactivateOnExit);

  void Think(float dt, CStateManager& mgr) override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;

private:
  COBBox mBox;
  CVector3f mScale;
  bool mDeactivateOnEnter : 1;
  bool mDeactivateOnExit : 1;
  bool mPlayerInside : 1;
  bool mPlayerWasInside : 1;
};
CHECK_SIZEOF(CCameraHintTriggerMP1, 0x240);

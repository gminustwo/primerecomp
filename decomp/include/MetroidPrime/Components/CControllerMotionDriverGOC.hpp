#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CControllerMotionDriverGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CControllerMotionDriverGOC);

  CControllerMotionDriverGOC(SGOComponentInfo& info);
  ~CControllerMotionDriverGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void AfterPhysics(CStateManager& mgr, float dt);

private:
  TFrameSignal::slot mAfterPhysicsSlot;
  // The names are guesses.
  CVector3f mCenter;          // where it is with the stick let go
  CVector3f mLastTranslation;
  CVector3f mOffset;          // from there; x to the left, y up
  CVector3f mVelocity;
  CVector3f mReturnFrom;      // where it was when the player let go
  float mReturnTime;
};
CHECK_SIZEOF(CControllerMotionDriverGOC, 0xc0);

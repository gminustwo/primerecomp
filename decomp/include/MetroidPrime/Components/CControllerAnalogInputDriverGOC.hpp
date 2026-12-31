#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Moves an object as the sticks say, and drives the phases of others with where it is.
class CControllerAnalogInputDriverGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CControllerAnalogInputDriverGOC);

  CControllerAnalogInputDriverGOC(SGOComponentInfo& info);
  ~CControllerAnalogInputDriverGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_DisableControllerInput(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableControllerInput(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void AfterPhysics(CStateManager& mgr, float dt);

private:
  void RebuildScriptDataCache(CStateManager& mgr);
  void RebuildPhaseUtils(CStateManager& mgr);
  void RebuildPhaseUtil(CStateManager& mgr, rstl::single_ptr< CPhaseDriverUtil >& util, NScriptMsg::EScriptLink link,
                        float phase);
  void UpdatePhase(CStateManager& mgr);
  inline bool SetPhases(float x, float y, float magnitude);

  TFrameSignal::slot mAfterPhysicsSlot;
  TUniqueId mOriginId; // instead of the camera
  TUniqueId mTargetId; // it moves
  CVector3f mPosition;
  CVector3f mVelocity;
  CVector3f mReleasePosition; // when the stick was let go
  CVector3f mReleaseVelocity;
  float mPhaseX;
  float mPhaseY;
  float mPhaseMagnitude;
  float mTimeSinceInput;
  bool mInputEnabled;
  rstl::single_ptr< CPhaseDriverUtil > mUtilX;
  rstl::single_ptr< CPhaseDriverUtil > mUtilY;
  rstl::single_ptr< CPhaseDriverUtil > mUtilMagnitude;
};
CHECK_SIZEOF(CControllerAnalogInputDriverGOC, 0x100);

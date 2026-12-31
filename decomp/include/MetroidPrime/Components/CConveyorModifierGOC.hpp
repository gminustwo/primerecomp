#pragma once

#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Gives what stands on a conveyor its speed, slowly at the start and at the end, and turns the belt's texture and its rollers.
class CConveyorModifierGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CConveyorModifierGOC);

  enum EConveyorState { kCS_Stopped, kCS_Starting, kCS_Running, kCS_Stopping }; // the values' names are guesses

  CConveyorModifierGOC(SGOComponentInfo& info);
  ~CConveyorModifierGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_FullStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_FullStop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void CacheConveyorVelocity();
  void SetupAnimationStates(CStateManager& mgr);
  void SetupDefaultRotations(CStateManager& mgr);
  void ChangeConveyorState(CStateManager& mgr, EConveyorState state);
  void SetConveyorVelocity(CStateManager& mgr, const CVector3f& velocity, float dt);
  void UpdateRotations(CStateManager& mgr, const CVector3f& velocity, float dt);

private:
  // The names of these are guesses.
  struct SRoller {
    inline SRoller(int node, float radius)
    : mNode(node)
    , mRadius(radius)
    , mRotation(CAxisAngle::ZeroRotation()) {}

    int mNode;
    float mRadius;
    CAxisAngle mRotation;
  };
  struct SAnimationState {
    inline SAnimationState()
    : mUvPhase(0.f) {}

    float mUvPhase;
    rstl::vector< SRoller > mRollers;
  };

  TFrameSignal::slot mThinkSlot;
  float mTime; // since it began to start or stop
  CVector3f mVelocity;
  EConveyorState mState;
  rstl::vector< SAnimationState > mAnimationStates; // one for each linked object
};
CHECK_SIZEOF(CConveyorModifierGOC, 0xc0);

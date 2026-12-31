#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "types.h"

// Tells others when the player uses a control.
class CScriptControllerActionMP1 : public CEntityMP1 {
public:
  // The GameCube game's ControlMapper::ECommands.
  enum ECommands : int {
    kC_Forward,
    kC_Backward,
    kC_TurnLeft,
    kC_TurnRight,
    kC_StrafeLeft,
    kC_StrafeRight,
    kC_LookLeft,
    kC_LookRight,
    kC_LookUp,
    kC_LookDown,
    kC_JumpOrBoost,
    kC_FireOrBomb,
    kC_MissileOrPowerBomb,
    kC_Morph,
    kC_AimUp,
    kC_AimDown,
    kC_CycleBeamUp,
    kC_CycleBeamDown,
    kC_CycleItem,
    kC_PowerBeam,
    kC_IceBeam,
    kC_WaveBeam,
    kC_PlasmaBeam,
    kC_ToggleHolster,
    kC_OrbitClose,
    kC_OrbitFar,
    kC_OrbitObject,
    kC_OrbitSelect,
    kC_OrbitConfirm,
    kC_OrbitLeft,
    kC_OrbitRight,
    kC_OrbitUp,
    kC_OrbitDown,
    kC_LookHold1,
    kC_LookHold2,
    kC_LookZoomIn,
    kC_LookZoomOut,
    kC_AimHold,
    kC_MapCircleUp,
    kC_MapCircleDown,
    kC_MapCircleLeft,
    kC_MapCircleRight,
    kC_MapMoveForward,
    kC_MapMoveBack,
    kC_MapMoveLeft,
    kC_MapMoveRight,
    kC_MapZoomIn,
    kC_MapZoomOut,
    kC_SpiderBall,
    kC_ChaseCamera,
    kC_XrayVisor,
    kC_ThermoVisor,
    kC_EnviroVisor,
    kC_NoVisor,
    kC_VisorMenu,
    kC_VisorUp,
    kC_VisorDown,
    kC_ShowCrosshairs,
    kC_UseShield = 59
  };
  enum ESecondaryCommands : int { kSC_MapScreen }; // what is looked at instead of a control

  CScriptControllerActionMP1(const CEntityInfoMP1& info, ECommands command, bool mapScreenResponse,
                             ESecondaryCommands mapScreenSubaction, bool deactivateOnClose);
  ~CScriptControllerActionMP1() override = default;

  void Think(float dt, CStateManager& mgr) override;

  static NControlCommands::ECommand RemapCommand(ECommands command);

private:
  NControlCommands::ECommand mCommand;
  ESecondaryCommands mMapScreenSubaction;
  bool mMapScreenResponse : 1;
  bool mDeactivateOnClose : 1;
  bool mPressed : 1;
};
CHECK_SIZEOF(CScriptControllerActionMP1, 0x28);

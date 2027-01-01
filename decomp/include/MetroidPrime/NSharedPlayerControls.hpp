#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "types.h"

class CFinalInput;
class CRelAngle;
class CSharedAimingCursor;
class CVector3f;
class IFilter;

// What the controls do in the same way in all games: only sticks, gyro and time.
namespace NSharedPlayerControls {
struct SFreeLookGyroState { // names are guesses
  int x0_;
  float x4_;
  bool x8_;
};

// Which of its two commands is held; the names are guesses.
enum EAutoPitch { kAP_Off, kAP_First, kAP_Second };
enum FreeLookState { kFLS_None, kFLS_AutoPitch, kFLS_Grapple, kFLS_Orbit }; // guesses

void UpdateBeamAndVisorSelectModes(const CStateManager& mgr, bool& beam, bool& visor); // guesses
bool GetVisorSelectCommandPressed(const CStateManager& mgr, NControlCommands::ECommand command, bool beam, bool visor);
bool GetBeamSelectCommandPressed(const CStateManager& mgr, NControlCommands::ECommand command, bool beam, bool visor);
float GetAnalogInput(const CStateManager& mgr, const CSharedAimingCursor& cursor, NControlCommands::ECommand command,
                     const CFinalInput& input, CCommandFrame::EFilterMode mode);
bool GetGameCubeFreelookControl(const CStateManager& mgr);
bool GetGyroFreelookControl(const CStateManager& mgr);
float GetTurnInput(const CStateManager& mgr, const CSharedAimingCursor& cursor,
                   const CFinalInput& input, const SFreeLookGyroState& state);
// Where the look goes to, up or down.
void UpdateFreeLookDesiredUp(const CStateManager& mgr, const CSharedAimingCursor& cursor, const CFinalInput& input,
                             CTransform4f camera, CRelAngle& target, float speed, IFilter& filter,
                             const CVector3f& orbitDir, FreeLookState lookState, const SFreeLookGyroState& state,
                             bool& x);
void UpdateFreeLookDesiredUp_Gyro(const CStateManager& mgr, const CSharedAimingCursor& cursor,
                                  const CFinalInput& input, CTransform4f camera, CRelAngle& target, float speed,
                                  IFilter& filter, const CVector3f& orbitDir, FreeLookState lookState);
void UpdateFreeLookDesiredUp_AutoLevel(const CStateManager& mgr, const CSharedAimingCursor& cursor,
                                       const CFinalInput& input, CRelAngle& target, float& time, bool level);
void UpdateDisabledFreeLookDesiredUp(CTransform4f camera, float pitch, CRelAngle& target, IFilter& filter);
void UpdateLookUp(const CStateManager& mgr, CRelAngle& angle, CRelAngle& velocity, CRelAngle& target, float speed,
                  float dt);
void UpdateLookUp_Gyro(CRelAngle& angle, const CRelAngle& target);
void UpdateDisabledLookUp(CRelAngle& velocity, CRelAngle& angle, CRelAngle& target); // names are guesses
void UpdateFreeLookGyroState(const CStateManager& mgr, const CSharedAimingCursor& cursor, const CFinalInput& input,
                             float dt, SFreeLookGyroState& state);
EAutoPitch GetDoJumpAutoPitch(const CStateManager& mgr);
EAutoPitch GetDoMovementAutoPitch(const CStateManager& mgr);
bool ShouldLevelToTerrain(const CStateManager& mgr);
bool DisableTriggerPitchHints(const CStateManager& mgr);
bool GetUseShortFreeLookLeftArmDelay(const CStateManager& mgr);
bool GetGunFollowsPointer(const CStateManager& mgr);
float GetFreeLookSpeed(const CStateManager& mgr, float speed);
} // namespace NSharedPlayerControls

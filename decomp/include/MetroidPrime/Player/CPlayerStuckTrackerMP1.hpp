#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/reserved_circular_buffer.hpp"
#include "types.h"

// Notices that the player can't get away from where they are, although they try to.
class CPlayerStuckTrackerMP1 {
public:
  enum EPlayerState { kPS_Jump, kPS_StartingJump, kPS_Moving, kPS_Grappling }; // the last name is a guess

  CPlayerStuckTrackerMP1();

  void AddState(EPlayerState state, const CVector3f& position, const CVector3f& velocity,
                const CVector2f& input);
  bool IsPlayerStuck() const;
  void ResetStats();

private:
  // The newest one comes first.
  rstl::reserved_circular_buffer< EPlayerState, 20 > mStates;
  rstl::reserved_circular_buffer< CVector3f, 20 > mPositions;
  rstl::reserved_circular_buffer< CVector3f, 20 > mVelocities;
  rstl::reserved_circular_buffer< CVector2f, 20 > mInputs;
};
CHECK_SIZEOF(CPlayerStuckTrackerMP1, 0x330);

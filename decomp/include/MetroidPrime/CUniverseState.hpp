#pragma once

#include "Kyoto/CGuid.hpp"
#include "MetroidPrime/CUniverseStateManager.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CAreaInfo;
class CInputBitStream;
class CObjectId;
class COutputBitStream;

// What a saved game remembers of all areas. The names of the fields are guesses.
class CUniverseState {
public:
  CUniverseState();
  CUniverseState(CInputBitStream& in, uint version);
  ~CUniverseState();

  void ResetFromStream(CInputBitStream& in, uint version);
  void PutTo(COutputBitStream& out) const;

  const CAreaState* GetAreaState(const CGuid& area) const; // null when there is none
  CAreaState* AreaState(const CGuid& area);
  // The area's state if there is one already.
  CAreaState& AddStateForArea(const CAreaInfo& area);
  CAreaState& AddStateForArea(const CObjectId& area);

  bool HasViewedCinematic(const CGuid& id) const;
  void MarkCinematicAsViewed(const CGuid& id);
  void ResetEnvironmentVariablesToDefault();
  void RemoveEnvironmentVariables();

private:
  rstl::reserved_vector< CAreaState, 300 > mAreas;
  rstl::reserved_vector< CGuid, 300 > mViewedCinematics; // in order
};
CHECK_SIZEOF(CUniverseState, 0x41b0);

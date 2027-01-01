#include "MetroidPrime/ScriptObjects/CScriptDebugCameraWaypointMP1.hpp"

#include "MetroidPrime/TCastTo.hpp"

void* CScriptDebugCameraWaypointMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptDebugCameraWaypointMP1) {
    return const_cast< CScriptDebugCameraWaypointMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

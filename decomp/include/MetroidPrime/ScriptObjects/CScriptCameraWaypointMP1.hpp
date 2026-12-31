#pragma once

#include "MetroidPrime/CActorMP1.hpp"
#include "types.h"

// A point of a camera's path. The names are the GameCube game's.
class CScriptCameraWaypointMP1 : public CActorMP1 {
public:
  CScriptCameraWaypointMP1(const CEntityInfoMP1& info, const CTransform4f& xf, float fov, uint x);
  ~CScriptCameraWaypointMP1() override;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;

  TUniqueId NextWaypoint(CStateManager& mgr); // one of them, by chance

  inline float GetHFov() const { return mHFov; }

private:
  float mHFov;
  uint x1ec_;
};
CHECK_SIZEOF(CScriptCameraWaypointMP1, 0x200);

#pragma once

#include "MetroidPrime/Cameras/NCameraData.hpp"
#include "MetroidPrime/Cameras/SCameraState.hpp"
#include "types.h"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"

class CFinalInput;
class CGameCamera;
class CStateManager;

// One of the things that move a camera. They come one after the other, each changing the state.
class CCameraBehavior {
public:
  typedef rstl::vector< rstl::ncrc_ptr< CCameraBehavior > > TBehaviors;

  CCameraBehavior(NCameraData::ECameraBehaviorType type);
  virtual ~CCameraBehavior();
  virtual void Initialize(CStateManager& mgr, const CGameCamera& camera);
  virtual void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) = 0;
  // Goes on from another camera.
  virtual void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                         SCameraState& state) = 0;
  virtual void ProcessInput(CStateManager& mgr, const CFinalInput& input, const CGameCamera& camera);
  virtual void Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                      SCameraState& state) = 0;
  virtual void AfterUpdate(CStateManager& mgr, float dt, const CGameCamera& camera);
  virtual void Cleanup(CStateManager& mgr, const CGameCamera& camera);

  inline NCameraData::ECameraBehaviorType GetType() const { return mType; }

private:
  NCameraData::ECameraBehaviorType mType;
};
CHECK_SIZEOF(CCameraBehavior, 0x10);

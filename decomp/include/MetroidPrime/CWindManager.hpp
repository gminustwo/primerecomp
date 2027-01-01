#pragma once

#include "Kyoto/Graphics/CWindContextSceneNodeProxy.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CStateManager;
class CWindWakerGOC;

namespace NWind {
enum EWindImpulseChannel : int;
}

// Collects the winds of a frame. The strongest counts. The names of the fields are guesses.
class CWindManager {
public:
  typedef TFunctorR< void, CStateManager&, const CVector3f > TNotifyWindVelocityCallback;

  CWindManager(CStateManager& mgr);

  void Update(CStateManager& mgr, float dt);
  void AfterAllUpdates(CStateManager& mgr, float dt);
  void Shutdown();
  void PushWindState(const CWindWakerGOC& waker);
  void PushWindImpulse(const CWindWakerGOC& waker, NWind::EWindImpulseChannel channel);
  rstl::single_ptr< ISlot > ConnectNotifyWindVelocitySignal(TNotifyWindVelocityCallback callback);

private:
  struct SRequest {
    inline SRequest() : mWaker(kInvalidUniqueId), mPriority(-3.4028235e38f) {}

    TUniqueId mWaker;
    float mPriority;
  };

  void DoWindStateAnimation(CStateManager& mgr, SWindExternalData& wind, float dt);
  void DoWindImpulseAnimation(CStateManager& mgr, SWindExternalData& wind);

  TSignalR< void, CStateManager&, const CVector3f > mNotifyWindVelocity;
  SRequest mState;
  rstl::reserved_vector< SRequest, 2 > mImpulses; // one for each channel
  rstl::ncrc_ptr< CWindContextSceneNodeProxy > mNode;
  float mStateTime;
};
CHECK_SIZEOF(CWindManager, 0x60);

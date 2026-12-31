#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrStringActionPayload;
class CAnimUserNotify;
class CChar;
class ISlot;
struct SLdrPeriodicAdditiveAnimation;

class CPeriodicAdditiveAnimationDriverGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPeriodicAdditiveAnimationDriverGOC);

  CPeriodicAdditiveAnimationDriverGOC(SGOComponentInfo& info);
  ~CPeriodicAdditiveAnimationDriverGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_DisableAdditive(CStateManager& mgr, const CScriptMsg& msg, const SLdrStringActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableAdditive(CStateManager& mgr, const CScriptMsg& msg, const SLdrStringActionPayload& payload);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void OnUserAnimEventCallback(CStateManager& mgr, const CAnimUserNotify& notify);

  void Reset(CStateManager& mgr);

private:
  // The name is a guess.
  struct SAnimation {
    int mAnim;
    uint mEventCRC; // of the event that lets it play or keeps it from playing
    float mTime;    // until it plays again
    bool mEnabled;
    bool mAllowed;
    const SLdrPeriodicAdditiveAnimation* mData;
  };

  inline CChar* Character(CStateManager& mgr) const;

  TFrameSignal::slot mThinkSlot;
  rstl::vector< SAnimation > mAnimations;
  TUniqueId mAnimated;
  rstl::single_ptr< ISlot > mUserEventSlot;
};
CHECK_SIZEOF(CPeriodicAdditiveAnimationDriverGOC, 0xc0);

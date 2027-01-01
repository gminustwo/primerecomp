#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NResetObject {
class SResetContext;
}

class CAnimationControllerGOC;
class CAnimUserNotify;
class CCharacterPrimitivesGOC;
class CObjectFollowGOC;
class ISlot;
class ITouchableGOC;

class CCreatureGrabTargetGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureGrabTargetGOC);

  CCreatureGrabTargetGOC(SGOComponentInfo& info);
  ~CCreatureGrabTargetGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ReleaseGrabbedObject(CStateManager& mgr, const CScriptMsg& msg);

  inline TUniqueId GetGrabbedId() const { return mGrabbedId; } // the name is a guess
  enum EGrabbedProjectile { kGP_No, kGP_Yes };                 // the names of the values are guesses
  bool CacheRequiredComponents(const CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void Reset(CStateManager& mgr);
  void AddAnimationUserEventHandlers(CStateManager& mgr);
  void ConnectToTouch(CStateManager& mgr);
  void FindLinkedObjectFollow(CStateManager& mgr);
  void ReleaseGrabbedObject(CStateManager& mgr, const CAnimUserNotify& notify);
  void ReleaseGrabbedObject(CStateManager& mgr);
  void GrabObject(CStateManager& mgr, TUniqueId id, EGrabbedProjectile projectile);
  void OnTouch(CStateManager& mgr, ITouchableGOC& own, ITouchableGOC& other);
  const CCharacterPrimitivesGOC* GetCharacterPrimitivesGOC(const CStateManager& mgr) const;
  const CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  const CObjectFollowGOC* GetLinkedObjectFollowGOC(const CStateManager& mgr) const;

private:
  rstl::single_ptr< ISlot > mTouchSlot;
  TUniqueId mCharacterPrimitivesId;
  TUniqueId mAnimationControllerId;
  TUniqueId mGrabbedId;
  TUniqueId mObjectFollowId;
  bool mGrabbedProjectile;
};
CHECK_SIZEOF(CCreatureGrabTargetGOC, 0x80);

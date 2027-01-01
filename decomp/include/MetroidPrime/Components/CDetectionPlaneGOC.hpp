#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CTouchableTriggerGOC;
class CVector3f;

class CDetectionPlaneGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CDetectionPlaneGOC);

  CDetectionPlaneGOC(SGOComponentInfo& info);
  ~CDetectionPlaneGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void ObjectAddedCallback(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger);
  void ObjectRemovedCallback(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger);
  void ObjectIdleCallback(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger,
                          float time);
  void ObjectChangedCallback(CStateManager& mgr, TUniqueId from, TUniqueId to);
  void UpdateTouchableTrigger(CTouchableTriggerGOC& touchableTriggerGOC);
  void UpdateOcclusionBounds(CStateManager& mgr);
  bool IsPlaneFacingPoint(const CVector3f& vector3f) const;

private:
  struct SObject { // near the plane; the names of the fields are guesses
    TUniqueId mId;
    bool mInFront;
  };

  inline rstl::vector< SObject >::iterator FindObject(TUniqueId id);
  inline bool IsInFront(const CVector3f& point) const;

  rstl::vector< SObject > mObjects;
  rstl::single_ptr< ISlot > mObjectAddedSlot;
  rstl::single_ptr< ISlot > mObjectRemovedSlot;
  rstl::single_ptr< ISlot > mObjectIdleSlot;
  rstl::single_ptr< ISlot > mObjectChangedSlot;
};
CHECK_SIZEOF(CDetectionPlaneGOC, 0x80);

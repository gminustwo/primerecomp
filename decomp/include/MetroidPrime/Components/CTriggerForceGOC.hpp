#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Typedefs/ForceField/IForceField.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CEntityGOC;
class CTouchableTriggerGOC;
class CVector3f;
class ISlot;

class CTriggerForceGOC : public CGameObjectComponent {
public:
  enum EForceFieldTargetLogic { kFTL_Nearest, kFTL_Random }; // the names of the values are guesses

  COMPONENT_CASTS(CTriggerForceGOC);

  CTriggerForceGOC(SGOComponentInfo& info);
  ~CTriggerForceGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void UpdateObject(CStateManager& mgr, const TUniqueId& id);

  void ObjectAddedInTrigger(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger);
  void UpdateObjectInTrigger(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger, float dt);
  void UpdateObjectAndApplyForce(CStateManager& mgr, TUniqueId id, const CEntityGOC& entity);
  void ApplyForce(CEntityGOC& entity, CStateManager& mgr, CVector3f force, float dt);
  rstl::optional_object< CVector3f > GetForceFieldTarget(CStateManager& mgr, const CVector3f& position, EForceFieldTargetLogic logic) const;

private:
  rstl::auto_ptr< IForceField > mForceField;
  rstl::single_ptr< ISlot > mObjectAddedSlot;
  rstl::single_ptr< ISlot > mObjectIdleSlot;
  rstl::single_ptr< ISlot > mForceObjectSlot;
};
CHECK_SIZEOF(CTriggerForceGOC, 0x80);

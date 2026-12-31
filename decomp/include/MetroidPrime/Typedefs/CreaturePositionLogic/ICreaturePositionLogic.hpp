#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreaturePositionLogic.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"
#include "rstl/optional_object.hpp"

class CCreatureNavigateBehaviorGOC;
class CCreaturePositioningGOC;
class CStateManager;
struct SLdrCommonPositioningData;
struct SLdrLocomotionModeControl;

// Where a creature wants to be.
class ICreaturePositionLogic : public ITypedefInterface {
public:
  ICreaturePositionLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ICreaturePositionLogic() override;

  TYPEDEF_INTERFACE(CreaturePositionLogic);

  virtual bool EntityLoaded(CStateManager& mgr, TUniqueId owner) = 0; // false when it can't work
  virtual bool AreaEntitiesLoaded(CStateManager& mgr) = 0;
  virtual void Update(CStateManager& mgr, float dt) = 0;
  virtual const rstl::optional_object< CVector3f >& GetDesiredPosition() const = 0;
  virtual const rstl::optional_object< CVector3f >& GetWaypointPosition() const = 0;
  virtual void SetDesiredPosition(CStateManager& mgr, const CVector3f& position) = 0;
  virtual float GetMinimumDistanceFromTarget(const CStateManager& mgr) const = 0;
  virtual bool IsDesiredPositionValid(const CStateManager& mgr) const = 0;
  virtual void ResetPosition(CStateManager& mgr) = 0;
  virtual void Activate(CStateManager& mgr) = 0;
  virtual void Deactivate(CStateManager& mgr) = 0;
  virtual void SetInitialLocomotionMode(CStateManager& mgr, CCreatureNavigateBehaviorGOC& behavior) = 0;
  virtual void UpdateLocomotionMode(CStateManager& mgr, CCreatureNavigateBehaviorGOC& behavior) = 0;
  virtual const SLdrLocomotionModeControl* GetLocomotionModeControl() const = 0; // null for the creature's own
  virtual const SLdrCommonPositioningData& GetCommonData() const = 0;
  virtual const CCreaturePositioningGOC* GetOwner(const CStateManager& mgr) const = 0;
  virtual CCreaturePositioningGOC* Owner(const CStateManager& mgr) const = 0;
};
CHECK_SIZEOF(ICreaturePositionLogic, 0x18);

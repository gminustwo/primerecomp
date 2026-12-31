#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreaturePositionLogic_HoldPosition.hpp"
#include "MetroidPrime/Typedefs/CreaturePositionLogic/ICreaturePositionLogic.hpp"
#include "rstl/optional_object.hpp"

// Where it was at first.
class CCreaturePositionLogic_HoldPosition : public ICreaturePositionLogic {
public:
  CCreaturePositionLogic_HoldPosition(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreaturePositionLogic_HoldPosition() override;

  TYPEDEF_CLASS(CreaturePositionLogic_HoldPosition);

  bool EntityLoaded(CStateManager& mgr, TUniqueId owner) override;
  bool AreaEntitiesLoaded(CStateManager& mgr) override;
  void Update(CStateManager& mgr, float dt) override;
  const rstl::optional_object< CVector3f >& GetDesiredPosition() const override;
  const rstl::optional_object< CVector3f >& GetWaypointPosition() const override;
  void SetDesiredPosition(CStateManager& mgr, const CVector3f& position) override;
  float GetMinimumDistanceFromTarget(const CStateManager& mgr) const override;
  bool IsDesiredPositionValid(const CStateManager& mgr) const override;
  void ResetPosition(CStateManager& mgr) override;
  void Activate(CStateManager& mgr) override;
  void Deactivate(CStateManager& mgr) override;
  void SetInitialLocomotionMode(CStateManager& mgr, CCreatureNavigateBehaviorGOC& behavior) override;
  void UpdateLocomotionMode(CStateManager& mgr, CCreatureNavigateBehaviorGOC& behavior) override;
  const SLdrLocomotionModeControl* GetLocomotionModeControl() const override;
  const SLdrCommonPositioningData& GetCommonData() const override;
  const CCreaturePositioningGOC* GetOwner(const CStateManager& mgr) const override;
  CCreaturePositioningGOC* Owner(const CStateManager& mgr) const override;

  const CEntityGOC* GetEntityGOC(const CStateManager& mgr) const;

private:
  const SLdrCreaturePositionLogic_HoldPosition& GetData() const {
    return static_cast< const SLdrCreaturePositionLogic_HoldPosition& >(*mProperties);
  }

  // The game inlines these; the names are guesses.
  inline CCreaturePositioningGOC* FindOwner(const CStateManager& mgr) const {
    return const_cast< CCreaturePositioningGOC* >(
        CCreaturePositioningGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mOwnerId)));
  }

  TUniqueId mOwnerId;
  rstl::optional_object< CVector3f > mDesiredPosition;
};
CHECK_SIZEOF(CCreaturePositionLogic_HoldPosition, 0x30);

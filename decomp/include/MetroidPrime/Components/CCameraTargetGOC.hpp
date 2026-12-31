#pragma once

#include "MetroidPrime/Components/CCameraTargetBaseGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CChar;

// Anything that a level wants cameras to look at. The names of the fields are guesses.
class CCameraTargetGOC : public CCameraTargetBaseGOC {
public:
  COMPONENT_CASTS(CCameraTargetGOC);

  CCameraTargetGOC(SGOComponentInfo& info);
  ~CCameraTargetGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  CVector3f GetLookAtPosition(const CStateManager& mgr, const CGameCamera& camera) const override;
  ETargetPriority GetTargetPriority(const CStateManager& mgr) const override;
  CVector3f GetDesiredCameraHeading(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox >
  GetLocalSpaceBounds_Internal(const CStateManager& mgr) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

private:
  const CChar* GetLocatorCharacter(const CStateManager& mgr) const;

  int mLocatorNode; // -1 without one
  TUniqueId mLocatorObjectId;
};
CHECK_SIZEOF(CCameraTargetGOC, 0x280);

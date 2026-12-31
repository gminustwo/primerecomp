#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CPFArea;
class ISlot;

// Shapes that tell path finding about the regions within them: they can be obstructed as a whole.
class CNavigationMeshHintGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CNavigationMeshHintGOC);

  CNavigationMeshHintGOC(SGOComponentInfo& info);
  ~CNavigationMeshHintGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetObstructed(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearObstructed(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetNewRegionOwnerEntity(CStateManager& mgr, const CScriptMsg& msg);

  static NScriptMsg::EScriptAction GetSetObstructedAction();
  static NScriptMsg::EScriptAction GetClearObstructedAction();

  void OnPathFindAreaUnload(CStateManager& mgr, const CPFArea& area);
  void InitializeContainedRegions(CStateManager& mgr);
  void SetObstructed();
  void ClearObstructed();
  void ModifyObstructionCount(signed char delta);
  bool IsPointInside(const CVector3f& point) const;
  TUniqueId GetObstructingEntityUniqueId() const;
  void SetPrimitiveShapeList(const TPrimitiveShapeList& shapes);

private:
  uint mRegionFlags;
  rstl::growable_reserved_vector< int, 32 > mRegions; // those within the shapes
  TPrimitiveShapeList mShapes;
  CPFArea* mPathFindArea;
  rstl::single_ptr< ISlot > mAreaUnloadSlot;
  TUniqueId mOwnerId; // the entity that obstructs them; this one if it isn't set
  bool mObstructed;
  bool mShouldBeObstructed;
  bool mShapesReplaced;
};
CHECK_SIZEOF(CNavigationMeshHintGOC, 0x140);

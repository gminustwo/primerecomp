#pragma once

#include "Kyoto/Audio/CAudioManager.hpp"
#include "MetroidPrime/NComponentSpatialLookup.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Changes audio busses while a CAudioBusDriverInteractorGOC is near, by how far away it is. The names of the fields and of
// what has no name in the game are guesses.
class CAudioBusDriverGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAudioBusDriverGOC);

  CAudioBusDriverGOC(SGOComponentInfo& info);
  ~CAudioBusDriverGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Disable(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Enable(CStateManager& mgr, const CScriptMsg& msg);

  void TransformChangedCallback(const CEntityGOC& entity);

  // For the interactors.
  void EnterRegion(CStateManager& mgr, TUniqueId interactor);
  void LeaveRegion(CStateManager& mgr, TUniqueId interactor);
  void DriveValue(const CStateManager& mgr, float value, TUniqueId interactor);

  void BuildBoundingSphere();
  void LoadAudioBusSets();
  void AddToSpatialLookup(CStateManager& mgr);
  void RemoveFromSpatialLookup();
  void InstallOverrides();
  void RemoveOverrides();

private:
  int mInteractorCount;
  int mEnableCount;
  int mFrame; // of the last value; within one frame the smallest counts
  float mValue;
  TPrimitiveShapeList mShapes;
  rstl::optional_object< NComponentSpatialLookup::CComponentHandle > mLookupHandle;
  TTransformSignal::slot mTransformChangedCallbackSlot;
  rstl::vector< CAudioManager::TBusses > mBusses; // what each of the settings reaches
  rstl::vector< CAudioManager::TBusses > mOwnBusses;
};
CHECK_SIZEOF(CAudioBusDriverGOC, 0x140);

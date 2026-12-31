#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameSplineTimeData.hpp"
#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CPathControlGOC;
class ICollisionFilter;

// Lets others generate objects along a path: all at once, one a frame, or bit by bit as a spline over the time says.
class CPathGeneratorGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPathGeneratorGOC);

  CPathGeneratorGOC(SGOComponentInfo& info);
  ~CPathGeneratorGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Beat(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_GenerateAlongSpline(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void AfterPhysicsVariableGeneration(CStateManager& mgr, float dt);
  void CachePhaseDrivenObjects(CStateManager& mgr);
  CPathControlGOC* PathControl(const CStateManager& mgr) const;
  const CPathControlGOC* GetPathControl(const CStateManager& mgr) const;
  void RegeneratePath(CStateManager& mgr);
  void GenerateAlongSpline(CStateManager& mgr);
  void CalculateAmountToGenerate(CStateManager& mgr);
  void AfterPhysicsConstantGeneration(CStateManager& mgr, float dt);
  void GenerateNext(CStateManager& mgr);

private:
  // The game inlines this one; the name is a guess.
  inline void StartVariableGeneration(CStateManager& mgr);

  // The names of the fields are guesses.
  TFrameSignal::slot mAfterPhysicsVariableGenerationSlot; // or constant
  rstl::rc_ptr< ICollisionFilter > mFilter;               // what the ground is
  rstl::single_ptr< ISlot > mRebuildPathSlot;
  rstl::single_ptr< ISlot > mSplineTransformUpdatedSlot;
  int mAmount;
  int mGenerated;
  float mPathTime;
  float mTime;
  rstl::single_ptr< CGameSplineTimeData > mSplineTimeData;
  CPhaseDriverUtil mPhaseUtil;
  bool mGeneratingByTime;
};
CHECK_SIZEOF(CPathGeneratorGOC, 0x140);

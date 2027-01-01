#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/GameSurface/IGameSurface.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

class CSurfaceGeneratorGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CSurfaceGeneratorGOC);

  CSurfaceGeneratorGOC(SGOComponentInfo& info);
  ~CSurfaceGeneratorGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Generate(CStateManager& mgr, const CScriptMsg& msg);

  void AfterPhysicsConstantGeneration(CStateManager& mgr, float dt);

  void Generate(CStateManager& mgr);
  void GenerateNext(CStateManager& mgr);

private:
  TFrameSignal::slot mAfterPhysicsConstantGenerationSlot;
  rstl::auto_ptr< IGameSurface > mSurface;
  rstl::rc_ptr< ICollisionFilter > mFilter;
  int mCount;
  int mNext;
  CAABox mBounds; // around the points so far
};
CHECK_SIZEOF(CSurfaceGeneratorGOC, 0xc0);

#pragma once

#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CNavigationMeshGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CNavigationMeshGOC);

  CNavigationMeshGOC(SGOComponentInfo& info);
  ~CNavigationMeshGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void TransformChanged(const CEntityGOC& entity);
  void UpdateNavigationMeshData(CStateManager& mgr, float dt);

  CPFArea* PFAreaInstance();

  const CPFArea* GetPFAreaInstance() const;

private:
  inline CPFArea* GetArea() const;
  inline void ConnectBeginFrame(CStateManager& mgr); // the name is a guess

  rstl::optional_object< TLockedToken< CPFArea > > mArea;
  rstl::ncrc_ptr< CPFArea > mOwnArea; // a copy, for one that isn't its room's
  rstl::single_ptr< ISlot > mBeginFrameSlot;
  TTransformSignal::slot mTransformChangedSlot;
};
CHECK_SIZEOF(CNavigationMeshGOC, 0xc0);

#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Typedefs/GameSurface/IGameSurface.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

// A surface, such as one a camera moves on.
class CSurfaceControlGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CSurfaceControlGOC);

  CSurfaceControlGOC(SGOComponentInfo& info);
  ~CSurfaceControlGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  // In the world. Each first moves the surface to where the entity is; zero without one.
  CVector3f GetClosestPoint(const CVector3f& point) const;
  CVector3f GetClosestPointWithNormalizedOffset(const CVector3f& point,
                                                const CVector2f& offset) const;
  CVector3f GetWorldSpacePoint(const CVector2f& at) const;
  bool IsFacing(const CVector3f& point) const;

private:
  void UpdateSurfacePosition() const;

  rstl::auto_ptr< IGameSurface > mSurface;
  char x50_[0x30]; // nothing sets it
};
CHECK_SIZEOF(CSurfaceControlGOC, 0x80);

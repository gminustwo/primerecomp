#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class ISlot;

class CSnapToPathGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CSnapToPathGOC);

  CSnapToPathGOC(SGOComponentInfo& info);
  ~CSnapToPathGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SnapToPath(CStateManager& mgr);
  void UnsnapFromPath(CStateManager& mgr);

private:
  rstl::single_ptr< ISlot > mRebuildPathSlot;
  rstl::single_ptr< ISlot > mSplineTransformUpdatedSlot;
  TUniqueId mPathId;
  float mLength;
  float mTime;
};
CHECK_SIZEOF(CSnapToPathGOC, 0x80);

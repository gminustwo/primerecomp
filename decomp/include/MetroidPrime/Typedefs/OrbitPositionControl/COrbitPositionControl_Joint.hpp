#pragma once

#include "MetroidPrime/ScriptLoader/SLdrOrbitPositionControl_Joint.hpp"
#include "MetroidPrime/Typedefs/OrbitPositionControl/IOrbitPositionControl.hpp"

class COrbitPositionControl_Joint : public IOrbitPositionControl {
public:
  COrbitPositionControl_Joint(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~COrbitPositionControl_Joint() override;

  TYPEDEF_CLASS(OrbitPositionControl_Joint);

  CVector3f GetAdjustedOrbitPosition(const CStateManager& mgr, const CEntityGOC& entity, int index) override;
  int GetIndexHintFromPosition(const CStateManager& mgr, const CEntityGOC& entity, const CVector3f& position) override;
  void OverrideOrbitPosition(const CAnimUserNotify& notify) override;
  void RevertOrbitPosition() override;

private:
  const SLdrOrbitPositionControl_Joint& GetData() const {
    return static_cast< const SLdrOrbitPositionControl_Joint& >(*mProperties);
  }

  int mNodeId; // -2 until it is looked up
  int mOverrideNodeId;
};
CHECK_SIZEOF(COrbitPositionControl_Joint, 0x20);

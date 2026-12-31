#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIOrbitPositionControl.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CAnimUserNotify;
class CEntityGOC;
class CStateManager;

// The place on an object that the view orbits around.
class IOrbitPositionControl : public ITypedefInterface {
public:
  IOrbitPositionControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IOrbitPositionControl() override;

  TYPEDEF_INTERFACE(OrbitPositionControl);

  virtual CVector3f GetAdjustedOrbitPosition(const CStateManager& mgr, const CEntityGOC& entity, int index) = 0;
  virtual int GetIndexHintFromPosition(const CStateManager& mgr, const CEntityGOC& entity,
                                       const CVector3f& position) = 0;
  virtual void OverrideOrbitPosition(const CAnimUserNotify& notify);
  virtual void RevertOrbitPosition();
};
CHECK_SIZEOF(IOrbitPositionControl, 0x18);

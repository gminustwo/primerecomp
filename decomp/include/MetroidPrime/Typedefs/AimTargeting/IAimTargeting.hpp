#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIAimTargeting.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CEntityGOC;
class CStateManager;
struct SLdrCommonAimTargetingData;

// Where to aim at a target.
class IAimTargeting : public ITypedefInterface {
public:
  IAimTargeting(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IAimTargeting() override;

  TYPEDEF_INTERFACE(AimTargeting);

  // The name and the fields are guesses.
  struct SAimTargetData {
    CVector3f mPosition;
    CVector3f mVelocity;
    CVector3f mAcceleration; // always zero here
  };

  virtual const SLdrCommonAimTargetingData& GetCommonData() const = 0;
  virtual IAimTargeting::SAimTargetData CalculateAimTargetData(const CStateManager& mgr, const CEntityGOC& shooter,
                                                               const CEntityGOC& target, int index, float time) = 0;
};
CHECK_SIZEOF(IAimTargeting, 0x18);

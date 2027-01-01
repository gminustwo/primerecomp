#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIAnimationGridDriver.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CEntityGOC;
class CStateManager;

// Moves the place in a grid of animations.
class IAnimationGridDriver : public ITypedefInterface {
public:
  IAnimationGridDriver(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IAnimationGridDriver() override;

  TYPEDEF_INTERFACE(AnimationGridDriver);

  enum ELogicEvent { kLE_Started, kLE_Stopped }; // guesses

  virtual CVector2f Drive(CStateManager& mgr, float dt, const CEntityGOC* target) = 0;
  virtual void Reset(CStateManager& mgr) = 0;
};
CHECK_SIZEOF(IAnimationGridDriver, 0x18);

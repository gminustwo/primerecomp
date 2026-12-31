#pragma once

#include "MetroidPrime/CTrackObjectAnimGridLogic.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimGridDriverTrackObject.hpp"
#include "MetroidPrime/Typedefs/AnimationGridDriver/IAnimationGridDriver.hpp"

class CAnimGridDriverTrackObject : public IAnimationGridDriver {
public:
  CAnimGridDriverTrackObject(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CAnimGridDriverTrackObject() override;

  TYPEDEF_CLASS(AnimGridDriverTrackObject);

  CVector2f Drive(CStateManager& mgr, float dt, const CEntityGOC* target) override;
  void Reset(CStateManager& mgr) override;

  void Configure(CStateManager& mgr, TUniqueId id,
                 const TFunctorR< void, CStateManager&, const ELogicEvent >& callback);

private:
  const SLdrAnimGridDriverTrackObject& GetData() const {
    return static_cast< const SLdrAnimGridDriverTrackObject& >(*mProperties);
  }

  CTrackObjectAnimGridLogic mLogic;
};
CHECK_SIZEOF(CAnimGridDriverTrackObject, 0x70);

#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIActorModuleData.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

// Data that belongs to an actor's animations.
class IActorModuleData : public ITypedefInterface {
public:
  IActorModuleData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IActorModuleData() override;

  TYPEDEF_INTERFACE(ActorModuleData);
};
CHECK_SIZEOF(IActorModuleData, 0x18);

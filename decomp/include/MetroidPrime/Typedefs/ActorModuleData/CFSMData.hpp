#pragma once

#include "MetroidPrime/ScriptLoader/SLdrFSMData.hpp"
#include "MetroidPrime/Typedefs/ActorModuleData/IActorModuleData.hpp"

class CFSMData : public IActorModuleData {
public:
  CFSMData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CFSMData() override;

  TYPEDEF_CLASS(FSMData);

  inline const SLdrFSMData& GetData() const { return static_cast< const SLdrFSMData& >(*mProperties); }
};
CHECK_SIZEOF(CFSMData, 0x18);

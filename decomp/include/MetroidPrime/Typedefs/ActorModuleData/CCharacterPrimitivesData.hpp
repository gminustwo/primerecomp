#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCharacterPrimitivesData.hpp"
#include "MetroidPrime/Typedefs/ActorModuleData/IActorModuleData.hpp"

class CCharacterPrimitivesData : public IActorModuleData {
public:
  CCharacterPrimitivesData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCharacterPrimitivesData() override;

  TYPEDEF_CLASS(CharacterPrimitivesData);
};
CHECK_SIZEOF(CCharacterPrimitivesData, 0x18);

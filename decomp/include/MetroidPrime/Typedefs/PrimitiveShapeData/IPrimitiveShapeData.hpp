#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

// A shape as a component's properties give it.
class IPrimitiveShapeData : public ITypedefInterface {
public:
  IPrimitiveShapeData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IPrimitiveShapeData() override;

  TYPEDEF_INTERFACE(PrimitiveShapeData);
};
CHECK_SIZEOF(IPrimitiveShapeData, 0x18);

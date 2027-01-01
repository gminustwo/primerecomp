#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIShape.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

// The outline of a button in the user interface.
class IShape : public ITypedefInterface {
public:
  IShape(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IShape() override;

  TYPEDEF_INTERFACE(Shape);
};
CHECK_SIZEOF(IShape, 0x18);

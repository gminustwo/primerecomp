#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCircle.hpp"
#include "MetroidPrime/Typedefs/Shape/IShape.hpp"

class CCircle : public IShape {
public:
  CCircle(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCircle() override;

  TYPEDEF_CLASS(Circle);

  // The game inlines it; the name is a guess.
  inline const SLdrCircle& GetData() const { return static_cast< const SLdrCircle& >(*mProperties); }
};
CHECK_SIZEOF(CCircle, 0x18);

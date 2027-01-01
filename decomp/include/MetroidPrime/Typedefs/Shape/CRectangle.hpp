#pragma once

#include "MetroidPrime/ScriptLoader/SLdrRectangle.hpp"
#include "MetroidPrime/Typedefs/Shape/IShape.hpp"

class CRectangle : public IShape {
public:
  CRectangle(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CRectangle() override;

  TYPEDEF_CLASS(Rectangle);

  // The game inlines it; the name is a guess.
  inline const SLdrRectangle& GetData() const { return static_cast< const SLdrRectangle& >(*mProperties); }
};
CHECK_SIZEOF(CRectangle, 0x18);

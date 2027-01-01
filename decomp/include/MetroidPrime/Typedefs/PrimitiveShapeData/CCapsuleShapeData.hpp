#pragma once

#include "Kyoto/Math/IPrimitiveShape.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCapsuleShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/IPrimitiveShapeData.hpp"

class CCapsuleShapeData : public IPrimitiveShapeData {
public:
  CCapsuleShapeData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCapsuleShapeData() override;

  TYPEDEF_CLASS(CapsuleShapeData);

  CCapsuleShapeData(const CCapsuleShape& shape);

  // The names are guesses.
  inline const CCapsuleShape& GetShape() const { return mShape; }
  inline CCapsuleShape& Shape() { return mShape; }

private:
  const SLdrCapsuleShapeData& GetData() const { return static_cast< const SLdrCapsuleShapeData& >(*mProperties); }

  CCapsuleShape mShape;
};
CHECK_SIZEOF(CCapsuleShapeData, 0x70);

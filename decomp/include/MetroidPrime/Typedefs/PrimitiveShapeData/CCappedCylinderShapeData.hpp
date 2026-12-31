#pragma once

#include "Kyoto/Math/IPrimitiveShape.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCappedCylinderShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/IPrimitiveShapeData.hpp"

class CCappedCylinderShapeData : public IPrimitiveShapeData {
public:
  CCappedCylinderShapeData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCappedCylinderShapeData() override;

  TYPEDEF_CLASS(CappedCylinderShapeData);

  CCappedCylinderShapeData(const CCappedCylinderShape& shape);
  // The game inlines it; the name is a guess.
  inline void SetShape(const CCappedCylinderShape& shape) { mShape = shape; }
  inline const CCappedCylinderShape& GetShape() const { return mShape; }
  inline CCappedCylinderShape& Shape() { return mShape; }

private:
  const SLdrCappedCylinderShapeData& GetData() const {
    return static_cast< const SLdrCappedCylinderShapeData& >(*mProperties);
  }

  CCappedCylinderShape mShape;
};
CHECK_SIZEOF(CCappedCylinderShapeData, 0x78);

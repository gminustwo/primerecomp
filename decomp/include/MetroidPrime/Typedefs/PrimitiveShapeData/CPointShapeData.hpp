#pragma once

#include "MetroidPrime/ScriptLoader/SLdrPointShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/IPrimitiveShapeData.hpp"

class CPointShapeData : public IPrimitiveShapeData {
public:
  CPointShapeData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPointShapeData() override;

  TYPEDEF_CLASS(PointShapeData);

  const CVector3f& GetOffset() const;

private:
  const SLdrPointShapeData& GetData() const { return static_cast< const SLdrPointShapeData& >(*mProperties); }
};
CHECK_SIZEOF(CPointShapeData, 0x18);

#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

// Has a single piece of data, which may be someone else's.
class CMaterialInstanceData_Single : public CMaterialInstanceData_MaterialDataInterface {
public:
  CMaterialInstanceData_Single(const rstl::auto_ptr< CMaterialData >& data);
  ~CMaterialInstanceData_Single() override;
  bool IsReady() const override;
  const CMaterialData* GetMaterialData(EMaterialDataId id, EMaterialDataType type) const override;

private:
  rstl::auto_ptr< CMaterialData > mData;
};
CHECK_SIZEOF(CMaterialInstanceData_Single, 0x30);

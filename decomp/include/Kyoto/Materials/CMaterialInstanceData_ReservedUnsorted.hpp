#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// Has room for a few pieces of data and looks through all of them. The name of the field is a guess.
class CMaterialInstanceData_ReservedUnsorted : public CMaterialInstanceData_MaterialDataInterface {
public:
  CMaterialInstanceData_ReservedUnsorted(const CGuid& type, TMaterialFlags flags,
                                         rstl::memory_array< rstl::auto_ptr< const CMaterialData > > data);
  ~CMaterialInstanceData_ReservedUnsorted() override;
  bool IsReady() const override;
  const CMaterialData* GetMaterialData(EMaterialDataId id, EMaterialDataType type) const override;

  void AddMaterialData(const rstl::auto_ptr< const CMaterialData >& data);

private:
  rstl::reserved_vector< rstl::auto_ptr< const CMaterialData >, 8 > mData;
};
CHECK_SIZEOF(CMaterialInstanceData_ReservedUnsorted, 0xa8);

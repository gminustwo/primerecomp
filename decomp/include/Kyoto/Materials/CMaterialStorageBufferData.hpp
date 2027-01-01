#pragma once

#include "Kyoto/Graphics/CGraphicsStorageBufferToken.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// A buffer that shaders read or write. CFeatureStorageBuffer gets it.
class CMaterialStorageBufferData : public CMaterialData {
public:
  CMaterialStorageBufferData(EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer);
  ~CMaterialStorageBufferData() override;

  // The name is a guess.
  inline void SetBuffer(const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer) { mBuffer = buffer; }

private:
  rstl::ncrc_ptr< CGraphicsStorageBufferToken > mBuffer;
};
CHECK_SIZEOF(CMaterialStorageBufferData, 0x20);

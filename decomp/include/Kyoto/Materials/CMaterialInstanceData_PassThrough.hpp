#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// Has what another one has. Classes derived from it put their own pieces in front.
class CMaterialInstanceData_PassThrough : public CMaterialInstanceData {
public:
  CMaterialInstanceData_PassThrough(const CGuid& type, TMaterialFlags flags,
                                    const rstl::ncrc_ptr< CMaterialInstanceData >& data);
  ~CMaterialInstanceData_PassThrough() override;
  bool IsReady() const override;
  const CMaterialTextureData* GetTextureData(EMaterialDataId id) const override;
  const CMaterialData* GetComplexData(EMaterialDataId id) const override;
  const CMaterialData* GetDebugData(EMaterialDataId id) const override;
  const CColor4f* GetColor(EMaterialDataId id) const override;
  const float* GetScalar(EMaterialDataId id) const override;
  const int* GetInt(EMaterialDataId id) const override;
  const CVector4i* GetInt4(EMaterialDataId id) const override;
  const CMatrix4f* GetMatrix4(EMaterialDataId id) const override;

private:
  rstl::ncrc_ptr< CMaterialInstanceData > mData;
};
CHECK_SIZEOF(CMaterialInstanceData_PassThrough, 0x30);

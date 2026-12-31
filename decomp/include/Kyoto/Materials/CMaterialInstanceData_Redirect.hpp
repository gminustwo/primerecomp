#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// Whoever asks for the first id gets what the second one names. The fields' names are guesses.
struct SMaterialInstanceDataRedirection {
  inline SMaterialInstanceDataRedirection(EMaterialDataId from, EMaterialDataId to) : mFrom(from), mTo(to) {}

  EMaterialDataId mFrom;
  EMaterialDataId mTo;
};
CHECK_SIZEOF(SMaterialInstanceDataRedirection, 0x8);

// Someone else's data under other ids.
class CMaterialInstanceData_Redirect : public CMaterialInstanceData {
public:
  CMaterialInstanceData_Redirect(const CGuid& type, TMaterialFlags flags,
                                 const rstl::reserved_vector< SMaterialInstanceDataRedirection, 1 >& redirections,
                                 const CMaterialInstanceData& data);
  CMaterialInstanceData_Redirect(const CGuid& type, TMaterialFlags flags, EMaterialDataId from, EMaterialDataId to,
                                 const CMaterialInstanceData& data);
  ~CMaterialInstanceData_Redirect() override;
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
  EMaterialDataId GetRedirectedId(EMaterialDataId id) const;

  rstl::reserved_vector< SMaterialInstanceDataRedirection, 1 > mRedirections;
  const CMaterialInstanceData& mData;
};
CHECK_SIZEOF(CMaterialInstanceData_Redirect, 0x38);

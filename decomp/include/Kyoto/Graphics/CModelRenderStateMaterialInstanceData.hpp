#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "types.h"

class CModelRenderState;

namespace NGBuffer {
enum ERenderFlag { kRF_0, kRF_1, kRF_2, kRF_3, kRF_4, kRF_5, kRF_Count }; // their names aren't known
typedef rstl::enum_bit_field< ERenderFlag, uchar, kRF_Count > TRenderFlags;
} // namespace NGBuffer

// The colors of a model's render state for its materials. The names of the fields are guesses.
class CModelRenderStateMaterialInstanceData : public CMaterialInstanceData_NullImplementation {
public:
  CModelRenderStateMaterialInstanceData();
  ~CModelRenderStateMaterialInstanceData() override;

  bool IsReady() const override;
  const CColor4f* GetColor(EMaterialDataId id) const override;
  const int* GetInt(EMaterialDataId id) const override;

  // Forgets what it had. A color that the state doesn't change isn't given.
  void SetFromRenderState(const CModelRenderState& state);
  void AddDiffuseColor(const CColor4f& color);
  void AddGBufferFlags(NGBuffer::TRenderFlags flags);

private:
  CColor4f mDiffuse;
  CColor4f mMultiplied;
  CColor4f mAdded;
  int mGBufferFlags;
};
CHECK_SIZEOF(CModelRenderStateMaterialInstanceData, 0x58);

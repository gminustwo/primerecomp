#pragma once

#include "Kyoto/Graphics/AmbientLighting.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"

class CAmbientSourceMaterialData : public CMaterialData {
public:
  inline CAmbientSourceMaterialData(EMaterialDataId id,
                                    const NAmbientLighting::CAmbientSource& source)
  : CMaterialData(id, kMDT_CPLX), mSource(source) {}

  inline const NAmbientLighting::CAmbientSource& GetAmbientSource() const { return mSource; }

private:
  NAmbientLighting::CAmbientSource mSource;
};
CHECK_SIZEOF(CAmbientSourceMaterialData, 0x70);

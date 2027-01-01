#pragma once

// For the units that define a feature: what most of them do.

#include "Kyoto/Graphics/TextureUtil.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/MaterialFeatures.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/vector.hpp"

namespace NMaterialFeatures {

inline bool IsAvailable(uint available, int option) { return (available >> option) & 1; }
// The first option, which goes without the data, or none at all.
inline int SelectNone(uint available) { return int(available & 1) - 1; }

inline bool HasData(const CMaterialInstance& material, EMaterialDataId id) {
  return material.DataMask().HasAll(TMaterialDataMask(id));
}

// Yes when the material has the data.
inline int SelectYesIf(bool hasData, uint available) {
  return hasData && IsAvailable(available, 1) ? 1 : SelectNone(available);
}

// The same for a feature that has something to bind instead of missing data.
inline int SelectYesOrDefault(bool hasData, uint available) {
  if (hasData && IsAvailable(available, 1)) {
    return 1;
  }
  return IsAvailable(available, 0) ? 0 : IsAvailable(available, 1) ? 1 : -1;
}

inline bool BindTextureData(CShaderVariableBinder& binder, const CShaderVariable& var,
                            const CMaterialTextureData* data) {
  const CGraphicsTextureToken* texture = data->GetTexture();
  const CGraphicsTextureSampler* sampler = data->GetTextureSampler();
  if (texture == nullptr) {
    return false;
  }
  if (sampler != nullptr) {
    binder.BindTextureAndSampler(var, *texture, *sampler);
  } else {
    binder.BindTexture(var, *texture);
  }
  return true;
}

inline bool BindTextureDataBindless(CShaderVariableBinder& binder, const CShaderVariable& var,
                                    const CMaterialTextureData* data) {
  const CGraphicsTextureToken* texture = data->GetTexture();
  const CGraphicsTextureSampler* sampler = data->GetTextureSampler();
  if (texture == nullptr) {
    return false;
  }
  if (sampler != nullptr) {
    binder.BindTextureAndSamplerBindless(var, *texture, *sampler);
  } else {
    binder.BindTextureBindless(var, *texture);
  }
  return true;
}

inline bool BindTextureSizeParams(CShaderVariableBinder& binder, const CShaderVariable& var,
                                  const CMaterialTextureData* data) {
  if (data->GetTexture() == nullptr) {
    return false;
  }
  binder.BindVector4f(var, NTextureUtil::build_texture_size_params(*data->GetTexture()));
  return true;
}

// As many items as there are; a single byte when there are none, for the variable needs something.
inline void BindItems(CShaderVariableBinder& binder, const CShaderVariable& var, const void* items,
                      uint count, uint itemSize) {
  if (count != 0) {
    binder.BindMem32(var, 0, items, count * itemSize);
  } else {
    const uchar nothing = 0xff;
    binder.BindMem32(var, 0, &nothing, 1);
  }
}
template < typename T >
inline void BindItems(CShaderVariableBinder& binder, const CShaderVariable& var,
                      const rstl::vector< T >& items) {
  BindItems(binder, var, items.data(), items.size(), sizeof(T));
}

} // namespace NMaterialFeatures

// The function a feature binds its variables with.
#define MATERIAL_BIND                                                                              \
  [](TBinder & binder, uint option, const CMaterialInstance& material,                             \
     const TFeatureDataIds& dataIds,                                                               \
     const rstl::memory_array< const CShaderVariable >& vars,                                      \
     const uint& bindingFlags) -> bool

// The same for bodies that the game's compiler left out of the function a pointer is taken of.
#define MATERIAL_BIND_LARGE                                                                        \
  [](TBinder & binder, uint option, const CMaterialInstance& material,                             \
     const TFeatureDataIds& dataIds,                                                               \
     const rstl::memory_array< const CShaderVariable >& vars,                                      \
     const uint& bindingFlags) __attribute__((noinline))                                           \
      -> bool

#define MATERIAL_FEATURE_BIND_FUNC(Feature)                                                        \
  template < typename TBinder >                                                                    \
  const NMaterialUtil::TFeatureBindFunc< TBinder > Feature::BuildOptionBindFunc(                   \
      uint option, const uint& bindingFlags) const

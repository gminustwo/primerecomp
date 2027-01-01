#include "Kyoto/Materials/CLayeredTextureData.hpp"
#include "Kyoto/Materials/FeatureBinding.hpp"

namespace NMaterialFeatures {

int CFeatureTextureLayered::SelectOption(const CMaterialInstance& material,
                                         const TFeatureDataIds& dataIds,
                                         const uint& available) const {
  const EMaterialDataId id = dataIds[0];
  if (!HasData(material, id) || !is_complex_material_data_id(id)) {
    return SelectNone(available);
  }
  const auto* data = static_cast< const CLayeredTextureData* >(material.GetComplexData(id));
  if (data == nullptr) {
    return SelectNone(available);
  }
  const CLayeredTextureBaseData::TFlags flags = data->GetFlags();
  const bool oneStream = flags.Has(CLayeredTextureBaseData::kF_1TangentStream);
  const bool twoStreams = flags.Has(CLayeredTextureBaseData::kF_2TangentStreams);
  switch (data->GetBlendControl()) {
  case CLayeredTextureBaseData::kBC_Embedded:
    if (twoStreams && IsAvailable(available, kO_Yes_BlendEmbedded_2TangentStream)) {
      return kO_Yes_BlendEmbedded_2TangentStream;
    }
    if (oneStream && IsAvailable(available, kO_Yes_BlendEmbedded_1TangentStream)) {
      return kO_Yes_BlendEmbedded_1TangentStream;
    }
    if (IsAvailable(available, kO_Yes_BlendEmbedded)) {
      return kO_Yes_BlendEmbedded;
    }
    break;
  case CLayeredTextureBaseData::kBC_Separate:
    if (twoStreams && IsAvailable(available, kO_Yes_BlendSeparate_2TangentStream)) {
      return kO_Yes_BlendSeparate_2TangentStream;
    }
    if (oneStream && IsAvailable(available, kO_Yes_BlendSeparate_1TangentStream)) {
      return kO_Yes_BlendSeparate_1TangentStream;
    }
    if (IsAvailable(available, kO_Yes_BlendSeparate)) {
      return kO_Yes_BlendSeparate;
    }
    break;
  case CLayeredTextureBaseData::kBC_External:
    if (twoStreams && IsAvailable(available, kO_Yes_BlendExternal_2TangentStream)) {
      return kO_Yes_BlendExternal_2TangentStream;
    }
    if (oneStream && IsAvailable(available, kO_Yes_BlendExternal_1TangentStream)) {
      return kO_Yes_BlendExternal_1TangentStream;
    }
    if (IsAvailable(available, kO_Yes_BlendExternal)) {
      return kO_Yes_BlendExternal;
    }
    break;
  case CLayeredTextureBaseData::kBC_Disabled:
    if (IsAvailable(available, kO_Yes_BlendDisabled)) {
      return kO_Yes_BlendDisabled;
    }
    break;
  }
  return SelectNone(available);
}

static inline const CMaterialTextureData* GetLayer(const CLayeredTextureData& data, int layer) {
  return layer == 0 ? data.GetTexture0() : layer == 1 ? data.GetTexture1() : data.GetBlendTexture();
}

static inline bool BindTexCoordIndex(CShaderVariableBinder& binder, const CShaderVariable& var,
                                     const CMaterialTextureData* data) {
  if (data == nullptr) {
    return false;
  }
  binder.BindInt32(var, data->GetTexCoordIndex());
  return true;
}

// The first layers of a texture, as many as the option has.
static inline bool BindLayers(CShaderVariableBinder& binder, const CMaterialInstance& material,
                              const TFeatureDataIds& dataIds,
                              const rstl::memory_array< const CShaderVariable >& vars,
                              const uint& flags, int count) {
  typedef CFeatureTextureLayered F;
  const auto* data = static_cast< const CLayeredTextureData* >(material.GetComplexData(dataIds[0]));
  if (data == nullptr) {
    return false;
  }
  bool result = true;
  for (int i = 0; i < count; ++i) {
    // The game has it the wrong way around for the last one.
    if (IsAvailable(flags, F::kBF_IgnoreTexture0 + i) == (i == 2)) {
      const CMaterialTextureData* texture = GetLayer(*data, i);
      result &=
          texture != nullptr && BindTextureData(binder, vars[F::kSI_Texture0 + i], texture);
    }
  }
  if (IsAvailable(flags, F::kBF_AsMultiTexCoord)) {
    for (int i = 0; i < count; ++i) {
      result &= BindTexCoordIndex(binder, vars[F::kSI_TexCoordIndex0 + i], GetLayer(*data, i));
    }
  }
  for (int i = 0; i < count; ++i) {
    if (IsAvailable(flags, F::kBF_BindTexture0SizeParams + i)) {
      const CMaterialTextureData* texture = GetLayer(*data, i);
      result &= texture != nullptr &&
                BindTextureSizeParams(binder, vars[F::kSI_Texture0SizeParams + i], texture);
    }
  }
  return result;
}

MATERIAL_FEATURE_BIND_FUNC(CFeatureTextureLayered) {
  switch (option) {
  case kO_Yes_BlendDisabled:
    return MATERIAL_BIND_LARGE {
      return BindLayers(binder.Binder(), material, dataIds, vars, bindingFlags, 1);
    };
  case kO_Yes_BlendEmbedded:
  case kO_Yes_BlendExternal:
  case kO_Yes_BlendEmbedded_1TangentStream:
  case kO_Yes_BlendExternal_1TangentStream:
  case kO_Yes_BlendEmbedded_2TangentStream:
  case kO_Yes_BlendExternal_2TangentStream:
    return MATERIAL_BIND_LARGE {
      return BindLayers(binder.Binder(), material, dataIds, vars, bindingFlags, 2);
    };
  case kO_Yes_BlendSeparate:
  case kO_Yes_BlendSeparate_1TangentStream:
  case kO_Yes_BlendSeparate_2TangentStream:
    return MATERIAL_BIND_LARGE {
      return BindLayers(binder.Binder(), material, dataIds, vars, bindingFlags, 3);
    };
  default:
    return nullptr;
  }
}

template class TFeatureDefinitionBase< CFeatureTextureLayered >;

} // namespace NMaterialFeatures

#pragma once

#include "Kyoto/Materials/IFeatureDefinition.hpp"

// Four letters as a type: 'ABCD' in the source, in reading order in memory.
template < int Value >
class TFourCC {
public:
  static inline CFourCC Get() { return CFourCC(__builtin_bswap32(Value)); }
};

namespace NMaterialFeatures {

using NMaterialUtil::CFeatureOptionVariableBinder;
using NMaterialUtil::TFeatureDataIds;

// Most features read one piece of data, which has no name.
enum EDefaultDataId { kDDI_Data };

// What all features have in common. A feature has a TType and an EOption, and its own EDataId,
// ESemanticId and EBindingFlag when it needs them.
template < typename TFeature >
class TFeatureDefinitionBase : public NMaterialUtil::IFeatureDefinition {
public:
  typedef EDefaultDataId EDataId;

  TFeatureDefinitionBase() {}
  ~TFeatureDefinitionBase() override {}
  CFourCC GetFeatureType() const override { return TFeature::TType::Get(); }
  const TNames& GetOptionNames() const override {
    return rstl::enum_traits< typename TFeature::EOption >::get_names();
  }
  const TNames& GetDataIdNames() const override {
    return rstl::enum_traits< typename TFeature::EDataId >::get_names();
  }
  const TNames& GetSemanticIdNames() const override {
    return rstl::enum_traits< typename TFeature::ESemanticId >::get_names();
  }
  const TNames& GetBindingFlagNames() const override {
    return rstl::enum_traits< typename TFeature::EBindingFlag >::get_names();
  }
  NMaterialUtil::TBindVariablesFunc
  BuildOptionBindVariablesFunc(uint option, const uint& bindingFlags) const override {
    return static_cast< const TFeature* >(this)
        ->template BuildOptionBindFunc< CFeatureOptionVariableBinder >(option, bindingFlags);
  }

protected:
  template < typename TBinder >
  inline const NMaterialUtil::TFeatureBindFunc< TBinder >
  BuildOptionBindFunc(uint option, const uint& bindingFlags) const {
    return nullptr;
  }
};

namespace NFeatureEnumOption {
int select_option(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                  const uint& available);
}
namespace NFeatureEnumFlag {
enum EOption { kO_No, kO_Yes };
int select_option(uint mask, const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                  const uint& available);
} // namespace NFeatureEnumFlag
namespace NFeatureMaterialFlag {
enum EOption { kO_No, kO_Yes };
int select_option(EMaterialFlag flag, const CMaterialInstance& material,
                  const TFeatureDataIds& dataIds, const uint& available);
} // namespace NFeatureMaterialFlag

// The option is the number the material has for it.
template < typename Type, typename E >
class TFeatureEnumOption : public TFeatureDefinitionBase< TFeatureEnumOption< Type, E > > {
  friend class TFeatureDefinitionBase< TFeatureEnumOption >;

public:
  typedef Type TType;
  typedef E EOption;

  int SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                   const uint& available) const override {
    return NFeatureEnumOption::select_option(material, dataIds, available);
  }
};

// On when a bit is set in the material's number.
template < typename Type, typename E, E Flag >
class TFeatureEnumFlag : public TFeatureDefinitionBase< TFeatureEnumFlag< Type, E, Flag > > {
  friend class TFeatureDefinitionBase< TFeatureEnumFlag >;

public:
  typedef Type TType;
  typedef NFeatureEnumFlag::EOption EOption;

  int SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                   const uint& available) const override {
    return NFeatureEnumFlag::select_option(1 << Flag, material, dataIds, available);
  }
};

// On when the material has the flag.
template < typename Type, EMaterialFlag Flag >
class TFeatureMaterialFlag : public TFeatureDefinitionBase< TFeatureMaterialFlag< Type, Flag > > {
  friend class TFeatureDefinitionBase< TFeatureMaterialFlag >;

public:
  typedef Type TType;
  typedef NFeatureMaterialFlag::EOption EOption;
  typedef NMaterialUtil::IFeatureDefinition::EDataId EDataId; // it reads none

  int SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                   const uint& available) const override {
    return NFeatureMaterialFlag::select_option(Flag, material, dataIds, available);
  }
};

} // namespace NMaterialFeatures

RSTL_ENUM_NAMES(NMaterialFeatures::EDefaultDataId, string_l(""))
RSTL_ENUM_NAMES(NMaterialFeatures::NFeatureEnumFlag::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::NFeatureMaterialFlag::EOption, string_l("No"), string_l("Yes"))

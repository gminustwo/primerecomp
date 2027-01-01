#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Materials/CShaderVariable.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "rstl/enum_traits.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CMaterialInstance;

namespace NMaterialUtil {

// Which data of a material a feature reads.
typedef rstl::reserved_vector< EMaterialDataId, 16 > TFeatureDataIds;

// What a feature binds its variables with. A template in the game, which has only this kind left.
class CFeatureOptionVariableBinder {
public:
  inline explicit CFeatureOptionVariableBinder(CShaderVariableBinder& binder) : mBinder(binder) {}

  inline CShaderVariableBinder& Binder() const { return mBinder; }

private:
  CShaderVariableBinder& mBinder;
};
template < typename TBinder >
struct TBindingVarsType;
template <>
struct TBindingVarsType< CFeatureOptionVariableBinder > {
  typedef rstl::memory_array< const CShaderVariable > type;
};

// Sets the variables of one option of a feature: false when the material lacks the data.
template < typename TBinder >
using TFeatureBindFunc = bool (*)(TBinder& binder, uint option, const CMaterialInstance& material,
                                  const TFeatureDataIds& dataIds,
                                  const typename TBindingVarsType< TBinder >::type& vars,
                                  const uint& bindingFlags);
typedef TFeatureBindFunc< CFeatureOptionVariableBinder > TBindVariablesFunc;

// Something a material's shader can do, in one of several ways (options).
class IFeatureDefinition {
public:
  enum EDataId {};
  enum ESemanticId {};
  enum EBindingFlag {};
  typedef std::initializer_list< rstl::string > TNames;

  virtual ~IFeatureDefinition() {}
  virtual CFourCC GetFeatureType() const = 0;
  virtual const TNames& GetOptionNames() const = 0;
  virtual const TNames& GetDataIdNames() const;
  virtual const TNames& GetSemanticIdNames() const;
  virtual const TNames& GetBindingFlagNames() const;
  // The option that fits a material, among those with a bit in available; -1 when none does.
  virtual int SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,
                           const uint& available) const = 0;
  // Null when an option has no variables.
  virtual TBindVariablesFunc BuildOptionBindVariablesFunc(uint option,
                                                          const uint& bindingFlags) const = 0;
};
CHECK_SIZEOF(IFeatureDefinition, 0x8);

} // namespace NMaterialUtil

template <>
inline const std::initializer_list< rstl::string >&
rstl::enum_traits< NMaterialUtil::IFeatureDefinition::EDataId >::get_names() {
  static const std::initializer_list< string > sNames;
  return sNames;
}
template <>
inline const std::initializer_list< rstl::string >&
rstl::enum_traits< NMaterialUtil::IFeatureDefinition::ESemanticId >::get_names() {
  static const std::initializer_list< string > sNames;
  return sNames;
}
template <>
inline const std::initializer_list< rstl::string >&
rstl::enum_traits< NMaterialUtil::IFeatureDefinition::EBindingFlag >::get_names() {
  static const std::initializer_list< string > sNames;
  return sNames;
}

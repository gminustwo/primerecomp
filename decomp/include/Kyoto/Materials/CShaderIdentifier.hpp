#pragma once

#include "Kyoto/Materials/CPermutation.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// Which of a material's shaders one is.
class CShaderIdentifier {
public:
  inline CShaderIdentifier(EMaterialTechnique technique,
                           const NMaterialUtil::CPermutation& permutation)
  : mTechnique(technique), mPermutation(permutation) {}
  CShaderIdentifier(CInputStream& in);

  void PutTo(COutputStream& out) const;

  rstl::string AsString() const;
  static rstl::optional_object< CShaderIdentifier > FromString(const rstl::string& text);

  inline EMaterialTechnique GetTechnique() const { return mTechnique; }
  inline const NMaterialUtil::CPermutation& GetPermutation() const { return mPermutation; }

private:
  EMaterialTechnique mTechnique;
  NMaterialUtil::CPermutation mPermutation;
};
CHECK_SIZEOF(CShaderIdentifier, 0x18);

bool operator==(const CShaderIdentifier& a, const CShaderIdentifier& b);
bool operator!=(const CShaderIdentifier& a, const CShaderIdentifier& b);
bool operator<(const CShaderIdentifier& a, const CShaderIdentifier& b);
bool operator>(const CShaderIdentifier& a, const CShaderIdentifier& b);
bool operator<=(const CShaderIdentifier& a, const CShaderIdentifier& b);
bool operator>=(const CShaderIdentifier& a, const CShaderIdentifier& b);

// The part of it that is chosen while the game runs.
class CShaderRuntimePermId {
public:
  CShaderRuntimePermId();
  CShaderRuntimePermId(EMaterialTechnique technique,
                       const NMaterialUtil::CDynamicRuntimeId& runtimeId);
  CShaderRuntimePermId(CInputStream& in);

  void PutTo(COutputStream& out) const;

  EMaterialTechnique GetTechnique() const;
  const NMaterialUtil::CDynamicRuntimeId& GetRuntimeId() const;

  rstl::string AsString() const;
  static rstl::optional_object< CShaderRuntimePermId > FromString(const rstl::string& text);

private:
  EMaterialTechnique mTechnique;
  NMaterialUtil::CDynamicRuntimeId mRuntimeId;
};
CHECK_SIZEOF(CShaderRuntimePermId, 0x10);

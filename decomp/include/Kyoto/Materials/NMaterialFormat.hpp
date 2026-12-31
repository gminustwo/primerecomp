#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Materials/CPermutation.hpp"
#include "Kyoto/Materials/CShaderIdentifier.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

extern const CGuid skInvalidMaterialId; // all zeros

// How files keep materials.
namespace NMaterialFormat {

extern const uint skMetaDataVersion;
extern const CFourCC k4CC_MaterialAsset;
extern const CFourCC k4CC_MaterialIdentifier;

// What comes before the material in its file.
struct SMetaData {
  SMetaData();
  SMetaData(CInputStream& in);
  void PutTo(COutputStream& out) const;

  uint mVersion;
  uint mReaderVersion;
  uint x8_;
  uint xc_;
  uint x10_;
};
CHECK_SIZEOF(SMetaData, 0x14);

// A shader of a material, and the part of its name that is chosen while the game runs.
class CMaterialIdentifierShaderEntry {
public:
  CMaterialIdentifierShaderEntry(const CShaderIdentifier& shader,
                                 const CShaderRuntimePermId& runtimeId);
  CMaterialIdentifierShaderEntry(CInputStream& in);

  void PutTo(COutputStream& out) const;

  inline const CShaderIdentifier& GetShader() const { return mShader; }

private:
  CShaderIdentifier mShader;
  CShaderRuntimePermId mRuntimeId;
};
CHECK_SIZEOF(CMaterialIdentifierShaderEntry, 0x28);

// A kind of material and the shaders of it that something needs.
struct SMaterialIdentifier {
  SMaterialIdentifier();
  SMaterialIdentifier(CInputStream& in);
  void PutTo(COutputStream& out) const;

  void BuildFrom(SMaterialIdentifier&& other);

  CGuid mMaterialId;
  uint mHashId;
  rstl::reserved_vector< uint, 16 > x14_;
  rstl::vector< CMaterialIdentifierShaderEntry > mShaders;
};
CHECK_SIZEOF(SMaterialIdentifier, 0x68);

// The same in fewer bytes, sorted to be found fast. All of the numbers are in one block.
class CMaterialIdentifierRuntime {
public:
  // Places in the list of all different permutations.
  struct SPermutationRange {
    uint mFirst;
    uint mEnd;
  };

  CMaterialIdentifierRuntime(CInputStream& in);
  CMaterialIdentifierRuntime(CMaterialIdentifierRuntime&& other);

  NMaterialUtil::CPermutation GetPermutation(EMaterialTechnique technique, uint index) const;
  CShaderIdentifier FindShaderId(EMaterialTechnique technique,
                                 const NMaterialUtil::CDynamicRuntimeId& runtimeId) const;

  uint GetUniquePermutationCount(EMaterialTechnique technique) const;
  SPermutationRange GetUniquePermutationRange(EMaterialTechnique technique) const;
  NMaterialUtil::CPermutation GetUniquePermutation(uint index) const;

  inline const CGuid& GetMaterialId() const { return mMaterialId; }
  inline uint GetHashId() const { return mHashId; }
  // For CFeatureSet::SelectDynamicRuntimeId. The name is a guess.
  inline uint GetImplicitStaticFeatureMask(EMaterialTechnique technique) const { return x14_[technique]; }

private:
  struct STechniqueInfo {
    uint mCount;
    uint mUniqueCount;
    uint mRuntimeIds;   // where they start
    uint mPermutations; // the same; numbers of them in the other list when there is one
  };
  struct SLayout {
    inline SLayout(CInputStream& in);

    ushort mRuntimeIdSize;   // in bytes: 2, 4 or 8
    ushort mPermutationSize; // up to 16
    uint mUniqueCount;       // none when each shader has its own permutation
    uint mUniquePermutations;
    STechniqueInfo mTechniques[kMT_Max];
  };

  inline uint FindRuntimeId(EMaterialTechnique technique,
                            const NMaterialUtil::CDynamicRuntimeId& runtimeId) const;

  CGuid mMaterialId;
  uint mHashId;
  rstl::reserved_vector< uint, 16 > x14_;
  SLayout mLayout;
  rstl::single_ptr< uchar > mData;
};
CHECK_SIZEOF(CMaterialIdentifierRuntime, 0x170);

// What a model says of one of its materials.
class CMaterialResourceToken {
public:
  CMaterialResourceToken(CMaterialIdentifierRuntime&& identifier, uint handle);

  inline const CMaterialIdentifierRuntime& GetIdentifier() const { return mIdentifier; }
  inline uint GetHandle() const { return mHandle; }

private:
  CMaterialIdentifierRuntime mIdentifier;
  uint mHandle; // of the material, see CMaterialExec
};
CHECK_SIZEOF(CMaterialResourceToken, 0x178);

uint QueryMaterialReaderVersion();
uint QueryMaterialWriterVersion();
CObjectTag build_tag(const CObjectId& id, const CObjectId& requester);

} // namespace NMaterialFormat

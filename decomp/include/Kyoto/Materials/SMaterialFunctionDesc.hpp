#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Materials/CMaterial_Featured.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// A kind of material and how to make it from an archive. The fields' names are guesses.
struct SMaterialFunctionDesc {
  typedef rstl::ncrc_ptr< CMaterial > (*TBuildFunction)(const NMaterialArchive::SMaterialImportDesc& desc);

  SMaterialFunctionDesc(const CGuid& typeId, ushort version, bool permutationsMayGo, TBuildFunction build);

  CGuid mTypeId;
  ushort mVersion;
  bool mPermutationsMayGo;
  TBuildFunction mBuild;
};
CHECK_SIZEOF(SMaterialFunctionDesc, 0x20);

template < typename TMaterial >
struct SFeaturedMaterialFunctionDesc : public SMaterialFunctionDesc {
  inline SFeaturedMaterialFunctionDesc(const CGuid& typeId)
  : SMaterialFunctionDesc(typeId, 1, TMaterial::kPermutationsMayGo,
                          [](const NMaterialArchive::SMaterialImportDesc& desc) -> rstl::ncrc_ptr< CMaterial > {
                            return rstl::make_ncrc_ptr< TMaterial >(desc);
                          }) {}
};

typedef SFeaturedMaterialFunctionDesc< TMaterial_Featured< CMaterial_Featured::kPL_Forever > >
    SStaticMaterialFunctionDesc; // the names of both are guesses
typedef SFeaturedMaterialFunctionDesc< TMaterial_Featured< CMaterial_Featured::kPL_WhileUsed > >
    SDynamicMaterialFunctionDesc;

// By the type's id.
struct SMaterialFunctionDescCompareTypeId {
  bool operator()(const CGuid& a, const SMaterialFunctionDesc& b) const;
  bool operator()(const SMaterialFunctionDesc& a, const CGuid& b) const;
  bool operator()(const SMaterialFunctionDesc& a, const SMaterialFunctionDesc& b) const;
};

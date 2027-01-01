#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Graphics/IShaderSharedBufferCache.hpp"
#include "Kyoto/Materials/CShaderDefines.hpp"
#include "Kyoto/Materials/CShaderIdentifier.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CShaderPart;

// What a shader is made from. The names of the fields are guesses, of the parts all but the first
// and the last.
struct SBuildShaderParams {
  SBuildShaderParams();

  CGuid mMaterialId;
  CShaderIdentifier mIdentifier;
  ulong mHash;
  const CShaderPart* mVertexPart;
  const CShaderPart* mGeometryPart;
  const CShaderPart* mFragmentPart;
  const CShaderPart* mComputePart;
  CShaderDefines mDefines;
  const rstl::vector< uchar >* mAdditionalData; // null when there is none
  rstl::ncrc_ptr< IShaderSharedBufferCache > mSharedBuffers;
  bool x90_;
};
CHECK_SIZEOF(SBuildShaderParams, 0x98);
CHECK_OFFSETOF(SBuildShaderParams, mSharedBuffers, 0x80);

#pragma once

#include "Kyoto/Graphics/CGraphicsOcclusionQueryToken.hpp"
#include "Kyoto/Graphics/CLightArrays.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCameraSceneNode;
class CGraphicsDeviceContext;
class CScene;
class CSceneRenderContext;

// The counts of a light's pixels that the console is still working on, the newest one last. The names of the fields are
// guesses.
struct SLightQueryResult {
  typedef CValueVersionId< uint, ushort, ushort, 16, 16 > TNodeId;

  inline SLightQueryResult(TNodeId id) : mId(id) {}

  TNodeId mId;
  rstl::vector< rstl::ncrc_ptr< CGraphicsOcclusionQueryToken > > mQueries;
};
CHECK_SIZEOF(SLightQueryResult, 0x18);

enum ELightGatherBinFilter : uchar { kLGF_All, kLGF_Baked, kLGF_NotBaked }; // the names are guesses

// The lights that reach what the camera sees. The names of the fields are guesses.
class CLightGatherBin {
public:
  CLightGatherBin();

  void FilterLights(const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                    const CCameraSceneNode& camera, rstl::vector< SLightQueryResult >& queries,
                    ELightGatherBinFilter filter);
  bool HasPositionalLightQueries() const;

  CLightArrays mLights;
  CLightArrays mGoboLights;
  CLightArrays mShadowMapLights;
};
CHECK_SIZEOF(CLightGatherBin, 0x1f8);

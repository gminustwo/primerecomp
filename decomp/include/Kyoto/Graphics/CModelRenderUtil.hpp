#pragma once

#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CSceneRenderBins;

// The states that the classes of meshes are drawn with.
class CModelRenderUtil {
public:
  static void SetupPreRenderForContextFlags(CSceneRenderBins& bins, NMaterialInstance::TTraits traits);

  static void BindOpaqueMeshState(CGraphicsDeviceContext& context, ECompareFunction compare,
                                  EDepthWriteEnabled depthWrite);
  static void BindTransparentMeshState(CGraphicsDeviceContext& context, ECompareFunction compare);
  static void BindAdditiveMeshState(CGraphicsDeviceContext& context, ECompareFunction compare);
  static void BindAdditiveAlphaMeshState(CGraphicsDeviceContext& context, ECompareFunction compare);

  static void DisableColorWrite(CGraphicsDeviceContext& context);
  static void EnableColorWrite(CGraphicsDeviceContext& context);
};

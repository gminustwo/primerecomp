#pragma once

#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CShadowDecalSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NCustomRender.hpp"
#include "MetroidPrime/CSimpleShadowMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGameObjectComponent;
class CModelDataMP1;
class CStateManager;
class CTransform4f;

enum EShadowProjectorStyle : uchar {
  kSPS_Simple, // a blob
  kSPS_Decal,
};

enum EShadowProjectorMeshes { kSPM_Zero, kSPM_One };

// The shadow under something that hovers: Prime 1's CProjectedShadow.
class CShadowProjectorMP1 {
public:
  CShadowProjectorMP1(EShadowProjectorStyle style, uint size,
                      const NCustomRender::SShadowMapLodParams& lodParams);
  ~CShadowProjectorMP1();

  void CalculateProjectionInfo(const CStateManager& mgr, const CGameObjectComponent& owner,
                               const CModelDataMP1& modelData, const CTransform4f& xf,
                               EShadowProjectorMeshes meshes, float height, float scale);
  void MakeInvalid();
  void AddToRenderer(const CStateManager& mgr);

private:
  EShadowProjectorStyle mStyle;
  rstl::single_ptr< CSimpleShadowMP1 > mSimpleShadow;
  rstl::single_ptr< CShadowDecalSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mDecalProxy;
  uint mSize;
  NCustomRender::SShadowMapLodParams mLodParams;
  bool mValid;
};
CHECK_SIZEOF(CShadowProjectorMP1, 0x20);

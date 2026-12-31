#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CBakedLightingContextSceneNodeProxy.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGameArea;
class CGameAreaResource;
class CStateManager;
class IObjectStore;

namespace NBakedLighting {
struct SAtlasLookup;
} // namespace NBakedLighting

// The light that was computed in advance for an area. The names of the fields are guesses.
class CGameAreaBakedLightingManager {
public:
  CGameAreaBakedLightingManager();
  ~CGameAreaBakedLightingManager();

  void SetBakedLightingTextureTokenId(const CObjectId& a, const CObjectId& b);
  void SetBakedLightingProbeTokenId(const CObjectId& a, const CObjectId& b);
  void SetPrimaryBakedLightingModulationColor(const CColor4f& color);
  void SetSecondaryBakedLightingModulationColor(const CColor4f& color);
  void InitializeRenderNodes(const CStateManager& mgr, IObjectStore& store, const CGameArea& area);
  void Shutdown();
  const NBakedLighting::SAtlasLookup* GetAtlasLookupForId(const CGuid& id) const;
  void SetBakedLightingContextPriority(int priority);

  inline void SetResource(const TToken< CGameAreaResource >& resource) { mResource.assign(resource); } // a guess

private:
  rstl::optional_object< TToken< CGameAreaResource > > mResource;
  CObjectId mTextures[2];
  CObjectId mProbes[2];
  rstl::single_ptr< CBakedLightingContextSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mContext;
  CColor4f mPrimaryColor;
  CColor4f mSecondaryColor;
};
CHECK_SIZEOF(CGameAreaBakedLightingManager, 0x80);

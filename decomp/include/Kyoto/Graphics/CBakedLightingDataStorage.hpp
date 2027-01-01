#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/IBakedLightingProbeStorage.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// The light that was computed in advance for a scene: a texture for what doesn't move, points for the rest.
class CBakedLightingDataStorage final {
public:
  CBakedLightingDataStorage(const rstl::optional_object< CToken >& texture,
                            rstl::single_ptr< IBakedLightingProbeStorage >&& probes);
  virtual ~CBakedLightingDataStorage();
  virtual void BuildRenderThreadResources();

  const CMaterialInstanceData_MaterialDataInterface* GetBakedLightingTextureMtrl() const;
  IBakedLightingProbeStorage* BakedLightingProbeStorage();
  const IBakedLightingProbeStorage* GetBakedLightingProbeStorage() const;

private:
  rstl::optional_object< CToken > mTexture;
  rstl::single_ptr< CMaterialInstanceData_MaterialDataInterface > mTextureMaterial;
  rstl::single_ptr< IBakedLightingProbeStorage > mProbes;
};
CHECK_SIZEOF(CBakedLightingDataStorage, 0x30);

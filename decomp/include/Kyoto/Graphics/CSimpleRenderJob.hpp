#pragma once

#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "types.h"

// Clears the target and draws the whole scene.
class CSimpleRenderJob : public IRenderJob {
public:
  CSimpleRenderJob();
  ~CSimpleRenderJob() override;
  void Execute(CRenderManager& manager, CScene* scene) override;
  void HandleMsg(CRenderManager& manager, const CRenderJobMsg& msg) override;
};
CHECK_SIZEOF(CSimpleRenderJob, 0x8);

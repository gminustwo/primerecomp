#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CTonemapContextSceneNode.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CTonemapContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CTonemapContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active,
                                              const CTonemapContextSceneNodeCreateData& createData, ushort priority);
  CTonemapContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                const rstl::ncrc_ptr< CTonemapContextSceneNodeData >& data, bool active,
                                const STonemapParams& params, ushort priority);
  ~CTonemapContextSceneNodeProxy() override;
  void PushTransferData() override;

  STonemapParams& TonemapParams();
  const STonemapParams& GetTonemapParams() const;
  void SetTonemapParams(const STonemapParams& params);
  bool GetEnableAutoExposure() const;
  void SetEnableAutoExposure(bool enable);
  const CColor4f& GetFrameAverageRadiance();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  TTonemapChanges mChanges;
  STonemapParams mParams;
  bool mAutoExposure;
  CColor4f mAverageRadiance;
};
CHECK_SIZEOF(CTonemapContextSceneNodeProxy, 0x90);

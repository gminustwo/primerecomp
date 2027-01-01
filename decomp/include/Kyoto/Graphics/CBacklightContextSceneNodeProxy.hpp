#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CBacklightContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CBacklightContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CBacklightContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active,
                                                const CBacklightContextSceneNodeCreateData& createData,
                                                ushort priority);

  CBacklightContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                  const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                  const rstl::ncrc_ptr< CBacklightContextSceneNodeData >& data,
                                  const CBacklightContextSceneNodeCreateData& createData, bool active,
                                  ushort priority);
  ~CBacklightContextSceneNodeProxy() override;
  void PushTransferData() override;

  void SetBackCoeff(float coeff);
  float GetBackCoeff() const;
  void SetTopCoeff(float coeff);
  float GetTopCoeff() const;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  float mBackCoeff;
  float mTopCoeff;
};
CHECK_SIZEOF(CBacklightContextSceneNodeProxy, 0x70);

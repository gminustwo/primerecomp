#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CGradientAmbientContextSceneNode.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CTransform4f;

// Light from everywhere, on the game's side. The names of the fields are guesses.
class CGradientAmbientContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CGradientAmbientContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active,
                                                      ushort list,
                                                      const CGradientAmbientContextSceneNodeCreateData& createData);
  CGradientAmbientContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                        const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                        const rstl::ncrc_ptr< CGradientAmbientContextSceneNodeData >& data,
                                        bool active, ushort list,
                                        const CGradientAmbientContextSceneNodeCreateData& createData);
  ~CGradientAmbientContextSceneNodeProxy() override;
  void PushTransferData() override;

  void SetTransform(const CTransform4f& xf); // which way is up
  void SetData(const NAmbientLighting::SGradientAmbientData& gradient);
  inline const NAmbientLighting::SGradientAmbientData& GetData() const { return mGradient; } // the name is a guess

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  NAmbientLighting::SGradientAmbientData mGradient;
};
CHECK_SIZEOF(CGradientAmbientContextSceneNodeProxy, 0x90);

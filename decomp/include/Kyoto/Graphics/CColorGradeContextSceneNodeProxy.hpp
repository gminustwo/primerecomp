#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "types.h"

// The texture that says what becomes of each color, and how much it counts.
class CColorGradeContextSceneNodeCreateData : public CContextSceneNodeCreateData {
public:
  CColorGradeContextSceneNodeCreateData(const char* name, const CToken& textureLut, float influenceWeight);
  ~CColorGradeContextSceneNodeCreateData() override;

  // The names are guesses.
  inline const CToken& GetTextureLut() const { return mTextureLut; }
  inline float GetInfluenceWeight() const { return mInfluenceWeight; }

private:
  CToken mTextureLut;
  float mInfluenceWeight;
};
CHECK_SIZEOF(CColorGradeContextSceneNodeCreateData, 0x20);

class CColorGradeContextSceneNodeData;

class CColorGradeContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CColorGradeContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active,
                                                 const CColorGradeContextSceneNodeCreateData& data, ushort priority);
  CColorGradeContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                   const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                   const rstl::ncrc_ptr< CColorGradeContextSceneNodeData >& data,
                                   const CColorGradeContextSceneNodeCreateData& createData, bool active,
                                   ushort priority);
  ~CColorGradeContextSceneNodeProxy() override;
  void PushTransferData() override;

  void SetInfluenceWeight(float weight);
  float GetInfluenceWeight() const;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  float mInfluenceWeight;
};
CHECK_SIZEOF(CColorGradeContextSceneNodeProxy, 0x68);

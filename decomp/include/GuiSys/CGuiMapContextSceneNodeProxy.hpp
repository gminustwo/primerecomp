#pragma once

#include "GuiSys/SGuiMapRenderData.hpp"
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGuiMapContextSceneNodeCreateData;
class CGuiMapContextSceneNodeData;

// The map in a scene, on the game's side.
class CGuiMapContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CGuiMapContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort priority,
                                             const CGuiMapContextSceneNodeCreateData& createData);
  CGuiMapContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                               const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                               const rstl::ncrc_ptr< CGuiMapContextSceneNodeData >& data, bool active,
                               ushort priority);
  ~CGuiMapContextSceneNodeProxy() override;
  void PushTransferData() override;

  void ResetWorldCount(int count);
  void ResetAreaCount(int count); // and the doors of the map that is set
  void ClearVisibleAreas();
  void SetAreaVisible(int area, bool visible);
  void SetAreaVisited(int area, bool visited);
  void SetWorldVisited(int world, bool visited);
  void SetDoorVisible(int door, bool visible);
  void SetDoorVisited(int door, bool visited);
  void SetDoorMissile(int door, bool missile);
  void SetVisible(bool visible);
  bool IsVisible() const;
  void AddHint(int area, const CVector3f& position, float alpha);
  SGuiMapRenderData& Data();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  SGuiMapRenderData mRenderData;
};
CHECK_SIZEOF(CGuiMapContextSceneNodeProxy, 0x398);

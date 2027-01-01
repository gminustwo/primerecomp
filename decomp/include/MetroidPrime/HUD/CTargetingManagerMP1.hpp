#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/HUD/NGuiReticlesMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CSceneProxy;
class CStateManager;
class IFactory;
class IHudDecoInterfaceMP1;
class IObjectStore;

class CTargetingManagerMP1 {
public:
  explicit CTargetingManagerMP1(const CStateManager& mgr);
  ~CTargetingManagerMP1();

  void Update(float dt, const CStateManager& mgr, const IHudDecoInterfaceMP1* deco);
  void Draw(const CStateManager& mgr, bool second) const;
  void Touch(IObjectStore& store, const IFactory& factory, const CObjectId& area,
             const rstl::ncrc_ptr< CSceneProxy >& scene);
  bool CheckLoadComplete();

private:
  mutable NGuiReticlesMP1::SUpdateData mData;
  rstl::vector< rstl::single_ptr< NGuiReticlesMP1::CReticle > > mReticles;
};
CHECK_SIZEOF(CTargetingManagerMP1, 0x40);

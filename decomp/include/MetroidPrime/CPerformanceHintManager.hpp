#pragma once

#include "Kyoto/Graphics/CDynamicResolutionContextSceneNodeProxy.hpp"
#include "MetroidPrime/SPerformanceHint.hpp"
#include "rstl/intrusive_list.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CStateManager;
namespace NDynamicResolution {
struct SDesc;
} // namespace NDynamicResolution

// Finds the most important of the hints about how far the picture's resolution may go down.
class CPerformanceHintManager {
public:
  CPerformanceHintManager();
  ~CPerformanceHintManager();

  void AddPerformanceHint(SPerformanceHint& hint);
  void RemovePerformanceHint(SPerformanceHint& hint);
  void Update(CStateManager& mgr);
  CSceneNodeProxy* SceneNodeProxy(CStateManager& mgr); // made when it is first asked for
  CSceneNodeProxy* GetSceneNodeProxy() const;
  const NDynamicResolution::SDesc* GetActiveHintDesc() const;
  void RebuildSceneNode(CStateManager& mgr);

private:
  typedef rstl::intrusive_member_hook_accessor<
      SPerformanceHint, rstl::intrusive_list_hook< SPerformanceHint, 0, true >, &SPerformanceHint::mLink >
      THintLinks;

  rstl::intrusive_list< THintLinks > mHints;
  rstl::single_ptr< CDynamicResolutionContextSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mSceneNodeProxy;
};
CHECK_SIZEOF(CPerformanceHintManager, 0x20);

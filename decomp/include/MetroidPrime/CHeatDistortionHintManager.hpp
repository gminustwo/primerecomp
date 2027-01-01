#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CHeatDistortionContextSceneNodeProxy.hpp"
#include "rstl/intrusive_list.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CStateManager;

// How much the air shimmers in an area. The fields' names are guesses.
struct SHeatDistortionHint {
  SHeatDistortionHint();
  SHeatDistortionHint(uint priority, float strength);

  rstl::intrusive_list_hook< SHeatDistortionHint, 0, true > mLink;
  uint mPriority;
  float mStrength;
  CObjectId mArea;
};
CHECK_SIZEOF(SHeatDistortionHint, 0x28);

// The hints of the highest priority count together. The air slowly goes toward what they want.
class CHeatDistortionHintManager {
public:
  CHeatDistortionHintManager(const rstl::ncrc_ptr< CSceneProxy >& scene);
  ~CHeatDistortionHintManager();

  void AddHeatDistortionHint(SHeatDistortionHint& hint);
  void RemoveHeatDistortionHint(SHeatDistortionHint& hint);
  void Update(const CStateManager& mgr, float dt);
  void UpdateForShutdown();
  bool ContainsHint(const SHeatDistortionHint& hint) const;

private:
  typedef rstl::intrusive_member_hook_accessor<
      SHeatDistortionHint, rstl::intrusive_list_hook< SHeatDistortionHint, 0, true >, &SHeatDistortionHint::mLink >
      THintLinks;

  bool RebuildSceneNodeIfNecessary(const CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene);

  rstl::intrusive_list< THintLinks > mHints;
  rstl::single_ptr< CHeatDistortionContextSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mNode;
  float mStrength;
  float mTargetStrength;
  CVector2f mSpeed;
  rstl::ncrc_ptr< CSceneProxy > mScene;
};
CHECK_SIZEOF(CHeatDistortionHintManager, 0x40);

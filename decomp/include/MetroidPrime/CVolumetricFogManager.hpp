#pragma once

#include "Kyoto/Graphics/CVolumetricFogSceneNodeProxy.hpp"
#include "MetroidPrime/CAreaPrioritizedGameHintManager.hpp"
#include "MetroidPrime/NVolumetricFogInterpolation.hpp"
#include "MetroidPrime/Typedefs/VolumetricFogInterpolation/IVolumetricFogInterpolation.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CVolumetricFogHintGOC;
struct SLdrVolumetricFog;
struct SVolumetricFogCreateState;
struct SVolumetricFogRegionState;

// Which volumetric fog is on. The hints' part and the regions.
class CVolumetricFogManager {
public:
  CVolumetricFogManager();
  ~CVolumetricFogManager();

  void Update(CStateManager& mgr, float dt);
  void UpdateRenderState(const CStateManager& mgr);
  CVolumetricFogSceneNodeProxy* VolumetricFogSceneNodeProxy(CStateManager& mgr); // made when it is first asked for
  void AddHintRequest(CStateManager& mgr, const CVolumetricFogHintGOC& hint, TUniqueId sender);
  void RemoveHintRequest(CStateManager& mgr, const CVolumetricFogHintGOC& hint, TUniqueId sender);
  void ReallyRemoveHint(CStateManager& mgr, const CVolumetricFogHintGOC& hint, TUniqueId sender);
  TUniqueId GetCurrentHintId() const;

  // The number is a handle, or -1.
  uint AddRegion(CStateManager& mgr, const SVolumetricFogCreateState& createState,
                 const SVolumetricFogRegionState& state);
  void RemoveRegion(uint region);
  void UpdateRegionRenderState(uint region, const SVolumetricFogRegionState& state) const;

private:
  const SLdrVolumetricFog* GetCurrentHintScriptData(const CStateManager& mgr) const;
  void OnHintChangedCallback(CStateManager& mgr, const IGameHintGOC* hint, const IGameHintGOC* oldHint,
                             CAreaPrioritizedGameHintManager::EChangeType change);
  void UpdateSceneNode(CStateManager& mgr, float dt);
  void ConnectNotifyWindVelocityFunctor(CStateManager& mgr);
  void NotifyWindVelocityFunctor(CStateManager& mgr, CVector3f wind);
  void RebuildSceneNode(CStateManager& mgr);

  CAreaPrioritizedGameHintManager mHintManager;
  rstl::single_ptr< CVolumetricFogSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mNode;
  rstl::single_ptr< ISlot > mWindSlot;
  rstl::auto_ptr< IVolumetricFogInterpolation > mInterpolation;
  NVolumetricFogInterpolation::SVolumetricFogInterpolationData mInterpolationData;
};
CHECK_SIZEOF(CVolumetricFogManager, 0xbf0);

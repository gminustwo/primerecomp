#pragma once

#include "Kyoto/CFourCC.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameArea;
class CStateManager;
class CToken;

// What one of the games keeps for an area, and does when something happens to it.
class IAreaGameLogic {
public:
  IAreaGameLogic(CGameArea& area, CFourCC type);
  virtual ~IAreaGameLogic();
  virtual void AliveUpdate(float dt);
  virtual void AreaPreloaded(CStateManager& mgr);
  virtual void AreaLoaded(CStateManager& mgr);
  virtual bool AreaUnloading(CStateManager& mgr); // whether it is done
  virtual void UpdatePathFindAreaTransform();
  virtual void BeginLoadingContent();
  virtual bool UpdateLoadingContent(); // whether there is more to wait for
  virtual void BeginUnloadingContent();
  virtual bool UpdateUnloadingContent();
  virtual void CacheTokenList(rstl::vector< CToken >& tokens);
  virtual TGameObjectSmallLists BuildAdditionalObjectSmallLists() const;

  inline void SetObjectsLoaded(bool loaded) { mObjectsLoaded = loaded; } // the name is a guess

protected:
  CGameArea& mArea;
  CFourCC mType;
  bool mObjectsLoaded; // guess; a global area has none to load
};

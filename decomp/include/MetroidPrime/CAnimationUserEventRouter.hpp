#pragma once

#include "rstl/TSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimUserNotify;
class CGameObjectComponent;
class CStateManager;

// Tells a component's functions about the events of the animations, each of the numbers it asked for.
class CAnimationUserEventRouter {
public:
  typedef TFunctorR< void, CStateManager&, const CAnimUserNotify& > THandler; // the name is a guess

  // The functions for one event. The names in it are guesses.
  struct SHandlerEntry {
    typedef rstl::growable_reserved_vector< THandler, 1 > THandlers;

    inline explicit SHandlerEntry(int event, const THandlers& handlers = THandlers())
    : mEvent(event), mHandlers(handlers) {}
    inline bool operator<(const SHandlerEntry& other) const { return mEvent < other.mEvent; }

    int mEvent;
    THandlers mHandlers;
  };
  CHECK_SIZEOF(SHandlerEntry, 0x50);

  explicit CAnimationUserEventRouter(const CGameObjectComponent& component);
  ~CAnimationUserEventRouter();

  void RouteEvent(CStateManager& mgr, const CAnimUserNotify& notify);
  void AddHandler(int event, const THandler& handler);

private:
  const CGameObjectComponent& mComponent;
  rstl::vector< SHandlerEntry > mHandlers;
  bool mSorted; // done with the first event; the name is a guess
};
CHECK_SIZEOF(CAnimationUserEventRouter, 0x20);

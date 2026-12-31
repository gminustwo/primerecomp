#include "MetroidPrime/CAnimationUserEventRouter.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/functional.hpp"
#include "rstl/reserve_by_doubling.hpp"

CAnimationUserEventRouter::CAnimationUserEventRouter(const CGameObjectComponent& component)
: mComponent(component), mSorted(false) {}

CAnimationUserEventRouter::~CAnimationUserEventRouter() = default;

void CAnimationUserEventRouter::RouteEvent(CStateManager& mgr, const CAnimUserNotify& notify) {
  if (!mSorted) {
    rstl::sort(mHandlers.begin(), mHandlers.end());
    mSorted = true;
  }
  const rstl::vector< SHandlerEntry >::iterator entry = rstl::binary_find(
      mHandlers.begin(), mHandlers.end(), SHandlerEntry(notify.GetType()), rstl::less< SHandlerEntry >());
  if (entry != mHandlers.end()) {
    for (const THandler& handler : entry->mHandlers) {
      handler(mgr, notify);
    }
  }
}

void CAnimationUserEventRouter::AddHandler(int event, const THandler& handler) {
  SHandlerEntry added(event);
  const rstl::vector< SHandlerEntry >::iterator entry =
      rstl::binary_find(mHandlers.begin(), mHandlers.end(), added, rstl::less< SHandlerEntry >());
  if (entry != mHandlers.end()) {
    entry->mHandlers.reserve_by_double_for_push_back_if_overflowed();
    entry->mHandlers.push_back(handler);
  } else {
    added.mHandlers.reserve_by_double_for_push_back_if_overflowed();
    added.mHandlers.push_back(handler);
    rstl::reserve_by_doubling(mHandlers, ulong(long(mHandlers.size()) + 1), 1);
    mHandlers.push_back(added);
  }
}

#include "MetroidPrime/TGOCBaseSignal.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "rstl/blocked_queue.hpp"

class CGameObjectComponent;
class CStateManager;

typedef TFunctorR< bool, CStateManager&, const float > TLoadRequestCallback;
typedef TFunctorR< void, CStateManager& > TManagerCallback;

typedef rstl::blocked_queue< TLoadRequestCallback, 128 > TLoadRequests;
typedef rstl::blocked_queue< TManagerCallback, 128 > TManagerCallbacks;
typedef rstl::blocked_queue< CScriptMsg, 46 > TMsgs;

#define QUEUE_FUNCTIONS(queue, allocate, step)                                                                        \
  template void queue::allocate(queue::allocator&, queue::block_list&);                                               \
  template void queue::value_type_index::step(queue::value_type_index&);
#define QUEUE_PUSH(queue, item)                                                                                       \
  template void queue::push_implementation< const item& >(                                                            \
      const item&, queue::value_type_index&, ulong, queue::block& (*const&)(queue::block_list&),                      \
      queue::block& (*const&)(queue::block_list&), void (*const&)(queue::allocator&, queue::block_list&),             \
      void (*const&)(queue::value_type_index&));

QUEUE_FUNCTIONS(TLoadRequests, allocate_block_at_end, increment_index)
QUEUE_PUSH(TLoadRequests, TLoadRequestCallback)
QUEUE_FUNCTIONS(TManagerCallbacks, allocate_block_at_end, increment_index)
QUEUE_PUSH(TManagerCallbacks, TManagerCallback)
QUEUE_FUNCTIONS(TMsgs, allocate_block_at_end, increment_index)
QUEUE_FUNCTIONS(TMsgs, allocate_block_at_start, decrement_index)
QUEUE_PUSH(TMsgs, CScriptMsg)
template void rstl::blocked_queue< CGameObjectComponent*, 506 >::push_back(CGameObjectComponent*);

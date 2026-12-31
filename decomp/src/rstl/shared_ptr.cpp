#include "rstl/shared_ptr.hpp"

namespace rstl {
namespace detail {

control_null sNull;

control_base::~control_base() {}

control_base* control_base::AddStrongNode() {
  mLock.Lock();
  ++mStrongCount;
  ++mWeakCount;
  mLock.Unlock();
  return this;
}

control_base* control_base::AddWeakNode() {
  mLock.Lock();
  ++mWeakCount;
  mLock.Unlock();
  return this;
}

void control_null::destroy_data() {}

} // namespace detail
} // namespace rstl

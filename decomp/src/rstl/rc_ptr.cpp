#include "rstl/rc_ptr.hpp"

namespace rstl {
namespace rc_ptr_private {

rc_ptr_control_block_null sNull;

bool rc_ptr_control_block_null::release() { return false; }
void rc_ptr_control_block_null::destroy() {}

} // namespace rc_ptr_private
} // namespace rstl

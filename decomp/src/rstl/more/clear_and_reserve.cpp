// The game has these wherever they were first used.
#include "MetroidPrime/Typedefs/PrimitiveShapeData/IPrimitiveShapeData.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/rmemory_allocator.hpp"

template void rstl::clear_and_reserve<rstl::growable_reserved_vector<rstl::ncrc_ptr<IPrimitiveShapeData>, 1, rstl::rmemory_allocator> >(rstl::growable_reserved_vector<rstl::ncrc_ptr<IPrimitiveShapeData>, 1, rstl::rmemory_allocator>&, rstl::growable_reserved_vector<rstl::ncrc_ptr<IPrimitiveShapeData>, 1, rstl::rmemory_allocator>::size_type);

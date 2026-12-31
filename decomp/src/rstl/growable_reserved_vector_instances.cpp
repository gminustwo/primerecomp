#include "Kyoto/CGuid.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/growable_reserved_vector.hpp"

namespace rstl {
typedef CValueVersionId< uint, uint, ushort, 16, 16 > TId;
template void growable_reserved_vector< TId, 32 >::check_overflow(ulong);
template void growable_reserved_vector< TId, 32 >::push_back(const TId&);
template void growable_reserved_vector< TId, 32 >::reserve_by_double_for_push_back_if_overflowed();
template void growable_reserved_vector< TId, 24 >::check_overflow(ulong);
template void growable_reserved_vector< TId, 24 >::reserve_by_double_for_push_back_if_overflowed();
template growable_reserved_vector< CVector3f, 64 >::growable_reserved_vector(const growable_reserved_vector&);
template void growable_reserved_vector< CVector3f, 64 >::check_overflow(ulong);
template void growable_reserved_vector< CVector3f, 64 >::push_back(const CVector3f&);
template void vector< CVector3f >::insert_into(pointer_iterator< CVector3f, vector< CVector3f >, rmemory_allocator >, ulong, growable_reserved_vector< CVector3f, 64 >::const_iterator);
} // namespace rstl

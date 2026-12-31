// The game's sorts of plain types. Their users only name them inside functions.
#include "Kyoto/CObjectId.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/pair.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

namespace rstl {

template < typename T, typename Alloc = rmemory_allocator >
using vector_iterator = typename vector< T, Alloc >::iterator;

template void __sort3< string >(string& a, string& b, string& c);
template void sort< float* >(float* first, float* last);
template void sort< pair< float, float >* >(pair< float, float >* first, pair< float, float >* last);
template void sort< vector_iterator< uint > >(vector_iterator< uint > first,
                                              vector_iterator< uint > last);
template void sort< vector_iterator< string > >(vector_iterator< string > first,
                                                vector_iterator< string > last);

} // namespace rstl

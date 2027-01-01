// The game has these wherever they were first used.
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrListItem.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/fixed_allocator.hpp"
#include "rstl/functional.hpp"
#include "rstl/pair.hpp"
#include "rstl/red_black_tree.hpp"
#include "rstl/rmemory_allocator.hpp"

template unsigned long rstl::red_black_tree<int, int, false, rstl::identity<int, true>, rstl::less<int>, rstl::fixed_allocator<1024, 32> >::erase(int);
template unsigned long rstl::red_black_tree<int, int, false, rstl::identity<int, true>, rstl::less<int>, rstl::fixed_allocator<128, 32> >::erase(int);
template unsigned long rstl::red_black_tree<int, rstl::pair<int, CPFRegion*>, false, rstl::select1st<rstl::pair<int, CPFRegion*> >, rstl::less<int>, rstl::fixed_allocator<1024, 48> >::erase(int);
template unsigned long rstl::red_black_tree<int, rstl::pair<int, SLdrListItem>, false, rstl::select1st<rstl::pair<int, SLdrListItem> >, rstl::less<int>, rstl::rmemory_allocator>::erase(int);

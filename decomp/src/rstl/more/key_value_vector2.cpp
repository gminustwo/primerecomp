// The game has these wherever they were first used.
#include "Kyoto/Graphics/CSceneRenderInstanced.hpp"
#include "Kyoto/Graphics/NRenderMemory.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/reference_allocator.hpp"
#include "rstl/stack_paged_allocator.hpp"

template void rstl::key_value_vector<CSceneRenderInstanced::CSceneRenderInstancedKey, CSceneRenderInstancedEntry, rstl::less<CSceneRenderInstanced::CSceneRenderInstancedKey>, rstl::reference_allocator<rstl::stack_paged_allocator<NRenderMemory::render_paged_allocator, 8ul> > >::insert_unsorted(CSceneRenderInstanced::CSceneRenderInstancedKey&&, CSceneRenderInstancedEntry&&);

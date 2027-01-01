// The game has these wherever they were first used.
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "Kyoto/Graphics/CStreamedGeometrySceneNodeProxy.hpp"
#include "Kyoto/Graphics/CWindModelDataSource.hpp"
#include "Kyoto/Graphics/NTextureStreaming.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/construct.hpp"
#include "rstl/iterator.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"

template NTextureStreaming::THandle& rstl::vector<NTextureStreaming::THandle, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::back();
template bool rstl::vector<NTextureStreaming::THandle, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::empty() const;
template void rstl::vector<CLightSceneNode const*, rstl::rmemory_allocator>::insert_into<rstl::const_pointer_iterator<CLightSceneNode const* const, rstl::memory_array<CLightSceneNode const* const>, rstl::NMemoryArrayPrivate::SMemoryArrayValues> >(rstl::pointer_iterator<CLightSceneNode const*, rstl::vector<CLightSceneNode const*, rstl::rmemory_allocator>, rstl::rmemory_allocator>, unsigned long, rstl::const_pointer_iterator<CLightSceneNode const* const, rstl::memory_array<CLightSceneNode const* const>, rstl::NMemoryArrayPrivate::SMemoryArrayValues>);
template void rstl::vector<CScopedGraphicsVertexBufferLocker, rstl::tracked_allocator<(IAllocator::ECategory)15, (IAllocator::EHint)0, 8ul> >::emplace_back<CGraphicsDeviceContext&, CGraphicsVertexBufferToken&, int, CGraphicsVertexBufferToken::ELockType>(CGraphicsDeviceContext&, CGraphicsVertexBufferToken&, int&&, CGraphicsVertexBufferToken::ELockType&&);
template void rstl::vector<NTextureStreaming::THandle, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::pop_back();
template void rstl::vector<SStreamedGeometryDrawRequest, rstl::rmemory_allocator>::emplace_back<EPrimitive const&, unsigned int const&, ECullMode const&, SBlendModeState const&, SDepthModeState const&, CTransform4f const&, rstl::optional_object<CToken, false> const&>(EPrimitive const&, unsigned int const&, ECullMode const&, SBlendModeState const&, SDepthModeState const&, CTransform4f const&, rstl::optional_object<CToken, false> const&);
template void rstl::vector<SWindSet, rstl::rmemory_allocator>::push_back(CInputStream&, std::__1::integral_constant<bool, false>);

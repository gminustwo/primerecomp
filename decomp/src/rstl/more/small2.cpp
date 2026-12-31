// More of what the game has wherever it was first used.
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CStreamedGeometrySceneNodeProxy.hpp"
#include "Kyoto/Graphics/CWindModelDataSource.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "boost/lockfree/queue.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"

template bool boost::lockfree::queue< NJobSystem::CJob*, boost::lockfree::capacity< 1024 > >::do_push< false >(
    NJobSystem::CJob* const&);

template rstl::optional_object< TLockedToken< CParticleElectric2Description > >
TOptionalToken< CParticleElectric2Description >::GetObjLocked(IObjectStore&, const CObjectTag&);

template void rstl::vector< SStreamedGeometryDrawRequest >::emplace_back(const EPrimitive&, const uint&, const ECullMode&,
                                                                         const SBlendModeState&, const SDepthModeState&,
                                                                         const CTransform4f&,
                                                                         const rstl::optional_object< CToken >&);

template void rstl::vector< CScopedGraphicsVertexBufferLocker,
                            rstl::tracked_allocator< IAllocator::ECategory(15), IAllocator::kHI_None, 8 > >::
    emplace_back(CGraphicsDeviceContext&, CGraphicsVertexBufferToken&, int&&, CGraphicsVertexBufferToken::ELockType&&);

template void coutput_stream_helper(const rstl::vector< SWindSet >&, COutputStream&);

// Two the game only has here and there.
template < typename T >
const T T_round_up(T at, ulong align) {
  return reinterpret_cast< T >((ulong(at) + align - 1) & -align);
}
template uchar* const T_round_up< uchar* >(uchar*, ulong);

namespace rstl {
float max_val(float a, float b);
float max_val(float a, float b) { return b < a ? a : b; }
} // namespace rstl

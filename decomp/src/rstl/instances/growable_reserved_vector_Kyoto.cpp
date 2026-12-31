// Written by tools/instances.py: the game has these wherever they were first used.
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Audio/CAudioMetaSampleInstance.hpp"
#include "Kyoto/Audio/ISampleBankResource.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsQueueCommandBuffer_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "Kyoto/Materials/CSkinningMaterialData.hpp"
#include "Kyoto/Math/CPlane2D.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CComponentInstance.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Streams/NDecompressionManager.hpp"
#include "Kyoto/Text/NRenderText.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/iterator.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"

// Only their names matter here.
class CDecalMaterialOverride;

template rstl::growable_reserved_vector<rstl::ncrc_ptr<CAudioMetaSampleInstance>, 4, rstl::tracked_allocator<(IAllocator::ECategory)13, (IAllocator::EHint)0, 8ul> >& rstl::growable_reserved_vector<rstl::ncrc_ptr<CAudioMetaSampleInstance>, 4, rstl::tracked_allocator<(IAllocator::ECategory)13, (IAllocator::EHint)0, 8ul> >::operator=(rstl::growable_reserved_vector<rstl::ncrc_ptr<CAudioMetaSampleInstance>, 4, rstl::tracked_allocator<(IAllocator::ECategory)13, (IAllocator::EHint)0, 8ul> >&&);
template rstl::growable_reserved_vector<rstl::ncrc_ptr<CDecalMaterialOverride>, 4, rstl::tracked_allocator<(IAllocator::ECategory)15, (IAllocator::EHint)0, 8ul> >& rstl::growable_reserved_vector<rstl::ncrc_ptr<CDecalMaterialOverride>, 4, rstl::tracked_allocator<(IAllocator::ECategory)15, (IAllocator::EHint)0, 8ul> >::operator=(rstl::growable_reserved_vector<rstl::ncrc_ptr<CDecalMaterialOverride>, 4, rstl::tracked_allocator<(IAllocator::ECategory)15, (IAllocator::EHint)0, 8ul> >&&);
template typename rstl::growable_reserved_vector<TLockedToken<ISampleBankResource>, 2, rstl::rmemory_allocator>::iterator rstl::growable_reserved_vector<TLockedToken<ISampleBankResource>, 2, rstl::rmemory_allocator>::erase(rstl::pointer_iterator<TLockedToken<ISampleBankResource>, rstl::growable_reserved_vector<TLockedToken<ISampleBankResource>, 2, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::pointer_iterator<TLockedToken<ISampleBankResource>, rstl::growable_reserved_vector<TLockedToken<ISampleBankResource>, 2, rstl::rmemory_allocator>, rstl::rmemory_allocator>);
template typename rstl::growable_reserved_vector<rstl::ncrc_ptr<CAudioMetaSampleInstance>, 4, rstl::tracked_allocator<(IAllocator::ECategory)13, (IAllocator::EHint)0, 8ul> >::iterator rstl::growable_reserved_vector<rstl::ncrc_ptr<CAudioMetaSampleInstance>, 4, rstl::tracked_allocator<(IAllocator::ECategory)13, (IAllocator::EHint)0, 8ul> >::erase(rstl::pointer_iterator<rstl::ncrc_ptr<CAudioMetaSampleInstance>, rstl::growable_reserved_vector<rstl::ncrc_ptr<CAudioMetaSampleInstance>, 4, rstl::tracked_allocator<(IAllocator::ECategory)13, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)13, (IAllocator::EHint)0, 8ul> >, rstl::pointer_iterator<rstl::ncrc_ptr<CAudioMetaSampleInstance>, rstl::growable_reserved_vector<rstl::ncrc_ptr<CAudioMetaSampleInstance>, 4, rstl::tracked_allocator<(IAllocator::ECategory)13, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)13, (IAllocator::EHint)0, 8ul> >);
template typename rstl::growable_reserved_vector<rstl::ncrc_ptr<CGraphicsTextureBufferToken>, 3, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::iterator rstl::growable_reserved_vector<rstl::ncrc_ptr<CGraphicsTextureBufferToken>, 3, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::erase(rstl::pointer_iterator<rstl::ncrc_ptr<CGraphicsTextureBufferToken>, rstl::growable_reserved_vector<rstl::ncrc_ptr<CGraphicsTextureBufferToken>, 3, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::pointer_iterator<rstl::ncrc_ptr<CGraphicsTextureBufferToken>, rstl::growable_reserved_vector<rstl::ncrc_ptr<CGraphicsTextureBufferToken>, 3, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >);
template typename rstl::growable_reserved_vector<rstl::ncrc_ptr<IGraphicsPoolAlloc>, 8, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::iterator rstl::growable_reserved_vector<rstl::ncrc_ptr<IGraphicsPoolAlloc>, 8, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::erase(rstl::pointer_iterator<rstl::ncrc_ptr<IGraphicsPoolAlloc>, rstl::growable_reserved_vector<rstl::ncrc_ptr<IGraphicsPoolAlloc>, 8, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::pointer_iterator<rstl::ncrc_ptr<IGraphicsPoolAlloc>, rstl::growable_reserved_vector<rstl::ncrc_ptr<IGraphicsPoolAlloc>, 8, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >);
template typename rstl::growable_reserved_vector<rstl::single_ptr<unsigned char, rstl::single_ptr_details::default_traits>, 8, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::iterator rstl::growable_reserved_vector<rstl::single_ptr<unsigned char, rstl::single_ptr_details::default_traits>, 8, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::erase(rstl::pointer_iterator<rstl::single_ptr<unsigned char, rstl::single_ptr_details::default_traits>, rstl::growable_reserved_vector<rstl::single_ptr<unsigned char, rstl::single_ptr_details::default_traits>, 8, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::pointer_iterator<rstl::single_ptr<unsigned char, rstl::single_ptr_details::default_traits>, rstl::growable_reserved_vector<rstl::single_ptr<unsigned char, rstl::single_ptr_details::default_traits>, 8, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >);
template void rstl::growable_reserved_vector<CComponentInstance*, 1024, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<CMeshMaterialInstanceDataFramework, 8, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<CParticleGen*, 1024, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<CPlane2D, 64, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<CPlane2D, 64, rstl::rmemory_allocator>::reserve_by_double_for_push_back_if_overflowed();
template void rstl::growable_reserved_vector<CScopedGraphicsVertexBufferLocker, 4, rstl::tracked_allocator<(IAllocator::ECategory)15, (IAllocator::EHint)0, 8ul> >::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<CSkinningMaterialData const*, 16, rstl_pool::TPooledThreadAllocator<(IAllocator::ECategory)7> >::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<CTransform4f, 16, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<CTransform4f, 16, rstl::rmemory_allocator>::push_back(CTransform4f const&);
template void rstl::growable_reserved_vector<CTransform4f, 16, rstl::rmemory_allocator>::push_back(CTransform4f&&);
template void rstl::growable_reserved_vector<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, 128, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, 128, rstl::rmemory_allocator>::push_back(CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u> const&);
template void rstl::growable_reserved_vector<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, 128, rstl::rmemory_allocator>::reserve_by_double_for_push_back_if_overflowed();
template void rstl::growable_reserved_vector<CValueVersionId<unsigned int, unsigned int, unsigned short, 24u, 8u>, 4, rstl::tracked_allocator<(IAllocator::ECategory)7, (IAllocator::EHint)0, 8ul> >::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<NDecompressionManager::THandle, 16, rstl::tracked_allocator<(IAllocator::ECategory)1, (IAllocator::EHint)0, 8ul> >::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<NDecompressionManager::THandle, 16, rstl::tracked_allocator<(IAllocator::ECategory)4, (IAllocator::EHint)0, 8ul> >::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<NRenderText::STaggedImage, 4, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<TCachedToken<CGraphicsTextureToken>, 4, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<TCommandBufferId, 8, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::push_back(TCommandBufferId&&);
template void rstl::growable_reserved_vector<TFunctorR<CRelAngle const, CStateManager const&>, 10, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<TFunctorR<CRelAngle const, CStateManager const&>, 10, rstl::rmemory_allocator>::push_back(TFunctorR<CRelAngle const, CStateManager const&> const&);
template void rstl::growable_reserved_vector<TFunctorR<bool const, CStateManager const&, CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u> const>, 10, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<TFunctorR<bool const, CStateManager const&, CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u> const>, 10, rstl::rmemory_allocator>::push_back(TFunctorR<bool const, CStateManager const&, CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u> const> const&);
template void rstl::growable_reserved_vector<TFunctorR<rstl::optional_object<CVector3f, false> const, CStateManager const&, float const>, 10, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<TFunctorR<rstl::optional_object<CVector3f, false> const, CStateManager const&, float const>, 10, rstl::rmemory_allocator>::push_back(TFunctorR<rstl::optional_object<CVector3f, false> const, CStateManager const&, float const> const&);
template void rstl::growable_reserved_vector<TFunctorR<void, CStateManager const&, CVector3f&>, 4, rstl::rmemory_allocator>::push_back(TFunctorR<void, CStateManager const&, CVector3f&> const&);
template void rstl::growable_reserved_vector<TFunctorR<void, CStateManager const&, rstl::growable_reserved_vector<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, 32, rstl::rmemory_allocator>&>, 10, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<TFunctorR<void, CStateManager const&, rstl::growable_reserved_vector<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, 32, rstl::rmemory_allocator>&>, 10, rstl::rmemory_allocator>::push_back(TFunctorR<void, CStateManager const&, rstl::growable_reserved_vector<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, 32, rstl::rmemory_allocator>&> const&);
template void rstl::growable_reserved_vector<TFunctorR<void, CStateManager&, CAnimUserNotify const&>, 1, rstl::rmemory_allocator>::push_back(TFunctorR<void, CStateManager&, CAnimUserNotify const&> const&);
template void rstl::growable_reserved_vector<TLockedToken<ISampleBankResource>, 2, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<rstl::ncrc_ptr<CAudioMetaSampleInstance>, 4, rstl::tracked_allocator<(IAllocator::ECategory)13, (IAllocator::EHint)0, 8ul> >::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<rstl::ncrc_ptr<CDecalMaterialOverride>, 4, rstl::tracked_allocator<(IAllocator::ECategory)15, (IAllocator::EHint)0, 8ul> >::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<rstl::ncrc_ptr<CDecalMaterialOverride>, 4, rstl::tracked_allocator<(IAllocator::ECategory)15, (IAllocator::EHint)0, 8ul> >::push_back(rstl::ncrc_ptr<CDecalMaterialOverride> const&);
template void rstl::growable_reserved_vector<rstl::ncrc_ptr<CGraphicsFrameBufferToken>, 8, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<rstl::ncrc_ptr<CGraphicsFrameBufferToken>, 8, rstl::rmemory_allocator>::push_back(rstl::ncrc_ptr<CGraphicsFrameBufferToken> const&);
template void rstl::growable_reserved_vector<rstl::ncrc_ptr<CGraphicsTextureBufferToken>, 3, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<rstl::ncrc_ptr<CGraphicsTextureBufferToken>, 3, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::push_back(rstl::ncrc_ptr<CGraphicsTextureBufferToken> const&);
template void rstl::growable_reserved_vector<rstl::ncrc_ptr<CGraphicsTextureBufferToken>, 3, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::reserve(unsigned long);
template void rstl::growable_reserved_vector<rstl::ncrc_ptr<CGraphicsTextureToken>, 10, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<rstl::ncrc_ptr<IGraphicsPoolAlloc>, 8, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<rstl::ncrc_ptr<NVNManaged::CBuffer>, 3, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<unsigned int, 128, rstl::tracked_allocator<(IAllocator::ECategory)7, (IAllocator::EHint)0, 8ul> >::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<unsigned int, 4, rstl::tracked_allocator<(IAllocator::ECategory)15, (IAllocator::EHint)0, 8ul> >::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<unsigned int, 4, rstl::tracked_allocator<(IAllocator::ECategory)7, (IAllocator::EHint)0, 8ul> >::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<unsigned short, 128, rstl::tracked_allocator<(IAllocator::ECategory)7, (IAllocator::EHint)0, 8ul> >::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<unsigned short, 4, rstl::tracked_allocator<(IAllocator::ECategory)7, (IAllocator::EHint)0, 8ul> >::check_overflow(unsigned long);

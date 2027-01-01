#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"

#include "Kyoto/Graphics/CGraphicsBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsEventToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsOcclusionQueryToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsProfile_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsStorageBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsStreamOutStatsQueryToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureSampler_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken_NVN.hpp"

// The memory of the graphics system.
typedef rstl::tracked_allocator< IAllocator::ECategory(6), IAllocator::EHint(0), 8 > TAllocator;

rstl::ncrc_ptr< CGraphicsTextureToken > CGraphicsTokenFactory::BuildTextureResourceToken() {
  return rstl::allocate_ncrc_ptr< CGraphicsTextureToken_NVN >(TAllocator());
}

rstl::ncrc_ptr< CGraphicsTextureBufferToken > CGraphicsTokenFactory::BuildTextureBufferToken() {
  return rstl::allocate_ncrc_ptr< CGraphicsTextureBufferToken_NVN >(TAllocator());
}

rstl::ncrc_ptr< CGraphicsBufferToken > CGraphicsTokenFactory::BuildBufferToken() {
  return rstl::allocate_ncrc_ptr< CGraphicsBufferToken_NVN >(TAllocator());
}

rstl::ncrc_ptr< CGraphicsVertexBufferToken > CGraphicsTokenFactory::BuildVertexBufferToken() {
  return rstl::allocate_ncrc_ptr< CGraphicsVertexBufferToken_NVN >(TAllocator());
}

rstl::ncrc_ptr< CGraphicsIndexBufferToken > CGraphicsTokenFactory::BuildIndexBufferToken() {
  return rstl::allocate_ncrc_ptr< CGraphicsIndexBufferToken_NVN >(TAllocator());
}

rstl::ncrc_ptr< CGraphicsFrameBufferToken > CGraphicsTokenFactory::BuildFrameBufferToken() {
  return rstl::allocate_ncrc_ptr< CGraphicsFrameBufferToken_NVN >(TAllocator());
}

rstl::ncrc_ptr< CGraphicsTextureSampler > CGraphicsTokenFactory::BuildTextureSampler() {
  return rstl::allocate_ncrc_ptr< CGraphicsTextureSampler_NVN >(TAllocator());
}

rstl::ncrc_ptr< CGraphicsOcclusionQueryToken > CGraphicsTokenFactory::BuildOccusionQueryToken() {
  return rstl::allocate_ncrc_ptr< CGraphicsOcclusionQueryToken_NVN >(TAllocator());
}

rstl::ncrc_ptr< CGraphicsStorageBufferToken > CGraphicsTokenFactory::BuildStorageBufferToken() {
  return rstl::allocate_ncrc_ptr< CGraphicsStorageBufferToken_NVN >(TAllocator());
}

rstl::ncrc_ptr< CGraphicsStreamOutStatsQueryToken > CGraphicsTokenFactory::BuildStreamOutStatsQueryToken() {
  return rstl::allocate_ncrc_ptr< CGraphicsStreamOutStatsQueryToken_NVN >(TAllocator());
}

rstl::ncrc_ptr< CGraphicsEventToken > CGraphicsTokenFactory::BuildEventToken() {
  return rstl::allocate_ncrc_ptr< CGraphicsEventToken_NVN >(TAllocator());
}

rstl::ncrc_ptr< NGraphicsPerf::CGraphicsProfile > CGraphicsTokenFactory::BuildProfileToken() {
  return rstl::allocate_ncrc_ptr< NGraphicsPerf::CGraphicsProfile_NVN >(TAllocator());
}

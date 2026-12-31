#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"

#include "Kyoto/Graphics/CGraphicsFrameToken.hpp"

rstl::ncrc_ptr< CGraphicsFrameToken > CGraphicsTokenFactory::BuildFrameToken() {
  return rstl::make_ncrc_ptr< CGraphicsFrameToken >();
}

CGraphicsTokenFactory::CGraphicsTokenFactory() {}

// The game has these wherever they were first used.
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"

template rstl::ncrc_ptr<CFileSystemRequest>& rstl::ncrc_ptr<CFileSystemRequest>::operator=(rstl::ncrc_ptr<CFileSystemRequest>&&);
template rstl::ncrc_ptr<CFileSystemRequest>::ncrc_ptr();
template rstl::ncrc_ptr<IGraphicsPoolAlloc>& rstl::ncrc_ptr<IGraphicsPoolAlloc>::operator=(rstl::ncrc_ptr<IGraphicsPoolAlloc> const&);

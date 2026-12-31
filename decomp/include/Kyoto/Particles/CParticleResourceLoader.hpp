#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/IResourceLoader.hpp"
#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFileSystemRequest;

// Reads an effect's file, and has what it depends on loaded before the factory builds it.
class CParticleResourceLoader : public IResourceLoader {
public:
  typedef TFunctorR< const CFactoryFnReturn, const CObjectTag&, const rstl::auto_ptr< uchar >&, const int,
                     IObjectStore* const >
      FFactory; // the name is a guess

  CParticleResourceLoader(const FFactory& factory);
  ~CParticleResourceLoader() override;
  CFactoryFnReturn LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore* store,
                              rstl::optional_object< float > seconds) override;
  bool UnloadObject(IObj* object, rstl::optional_object< float > seconds) override;

private:
  // The names are guesses.
  enum EState { kS_Start, kS_WaitForDependencies, kS_Read, kS_Done };
  typedef rstl::vector< CToken, rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(15) > > TTokens;

  EState mState;
  TTokens mDependencies;
  TTokens::iterator mWaitingFor; // the first that may not be there yet
  rstl::auto_ptr< uchar > mData;
  rstl::ncrc_ptr< CFileSystemRequest > mRequest;
  size_t mSize;
  FFactory mFactory;
};
CHECK_SIZEOF(CParticleResourceLoader, 0x70);

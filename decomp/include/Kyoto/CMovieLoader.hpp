#pragma once

#include "Kyoto/IResourceLoader.hpp"

// Makes a CMovieReference from the resource's tag; the movie itself is read when it plays.
class CMovieLoader : public IResourceLoader {
public:
  CMovieLoader();
  ~CMovieLoader() override;
  CFactoryFnReturn LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore* store,
                              rstl::optional_object< float > seconds) override;
  bool UnloadObject(IObj* object, rstl::optional_object< float > seconds) override;
};
CHECK_SIZEOF(CMovieLoader, 8);

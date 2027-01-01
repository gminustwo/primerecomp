#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IResourceLoader.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAudioSoundEffect;
class CFileSystemRequest;

// The file's version for one region and language, both -1 for the one that fits everywhere. The names are guesses.
struct SAudioSoundEffectEntry {
  inline SAudioSoundEffectEntry(int region, int language, uint size, uint offset)
  : mRegion(region), mLanguage(language), mSize(size), mOffset(offset) {}

  int mRegion;
  int mLanguage;
  uint mSize;
  uint mOffset;
};

// A sound effect while its file is read. The names of the fields are guesses.
class CAudioSoundEffectResourceLoaderContext {
public:
  CAudioSoundEffectResourceLoaderContext(IResourceReader& reader, const CObjectTag& tag);
  ~CAudioSoundEffectResourceLoaderContext();

  CAudioSoundEffect* CreateAudioSoundEffect(const CObjectTag& tag, IObjectStore* store);
  bool IsComplete() const;
  void CancelReadRequest();

private:
  CObjectTag mTag;
  SAudioSoundEffectEntry mEntry;
  rstl::single_ptr< uchar > mData;
  rstl::ncrc_ptr< CFileSystemRequest > mRequest;
};
CHECK_SIZEOF(CAudioSoundEffectResourceLoaderContext, 0x58);

class CAudioSoundEffectResourceLoader : public IResourceLoader {
public:
  CAudioSoundEffectResourceLoader();
  ~CAudioSoundEffectResourceLoader() override;
  CFactoryFnReturn LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore* store,
                              rstl::optional_object< float > seconds) override;
  bool UnloadObject(IObj* object, rstl::optional_object< float > seconds) override;

private:
  rstl::single_ptr< CAudioSoundEffectResourceLoaderContext > mContext;
};
CHECK_SIZEOF(CAudioSoundEffectResourceLoader, 0x10);

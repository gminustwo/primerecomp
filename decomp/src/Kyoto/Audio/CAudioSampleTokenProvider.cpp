#include "Kyoto/Audio/CAudioSampleTokenProvider.hpp"

#include "Kyoto/Audio/CAudioHeapAllocator.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/IResourceReader.hpp"

CAudioSampleTokenProvider::CAudioSampleTokenProvider(TLockedToken< CAudioSample >& sample) : mSample(sample) {}

CAudioSampleTokenProvider::~CAudioSampleTokenProvider() {}

const CAudioSample* CAudioSampleTokenProvider::GetAudioSample() const { return *mSample; }

const NAxal::SChannelInfo& CAudioSampleTokenProvider::GetChannelInfo() const {
  return mSample->GetHeader().GetChannelInfo();
}

float CAudioSampleTokenProvider::GetSoundLength() const { return mSample->GetDuration(); }

uint CAudioSampleTokenProvider::GetSampleCount() const { return mSample->GetNumSamples(); }

uint CAudioSampleTokenProvider::GetSampleRate() const { return mSample->GetSampleRate(); }

NAxal::EDataFormat CAudioSampleTokenProvider::GetDataFormat() const { return mSample->GetHeader().GetDataFormat(); }

const CObjectId& CAudioSampleTokenProvider::GetRequesterId() const { return mSample->GetRequesterId(); }

void CAudioSampleTokenProvider::Update() {}

rstl::single_ptr< IResourceReader > CAudioSampleTokenProvider::AllocResourceReader() {
  if (mSample.HasReference()) {
    const rstl::weak_ptr< IObjectStore > weakStore = CStoreManager::GetStoreById(mSample.GetStoreId());
    const rstl::strong_ptr< IObjectStore > store = weakStore.lock();
    if (store.get() != nullptr) {
      return rstl::single_ptr< IResourceReader >(store->GetFactory()->FindResourceReader(mSample.GetObjectTag()));
    }
  }
  return rstl::single_ptr< IResourceReader >();
}

IAllocator* CAudioSampleTokenProvider::GetAllocator() {
  IAllocator* const allocator = mSample.GetObjectTag().GetAllocator();
  return allocator != nullptr ? allocator : CAudioManager::mpAxalSystem->SystemPool();
}

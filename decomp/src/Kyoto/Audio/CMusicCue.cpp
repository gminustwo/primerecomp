#include "Kyoto/Audio/CMusicCue.hpp"

#include "Kyoto/CToken.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

uint CMusicCue::ResType() { return 'MCUE'; }

const CFactoryFnReturn FMusicCueFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                        IObjectStore*) {
  CMusicCue* const cue = NEW CMusicCue(data, size, tag);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CMusicCue >(cue));
}

CMusicCue::CMusicCue(const rstl::auto_ptr< uchar >& data, int size, const CObjectTag&) : x8_(CObjectId::Invalid()) {
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  Load(in);
}

CMusicCue::CMusicCue(CMemoryInStream& in) : x8_(CObjectId::Invalid()) { Load(in); }

inline void CMusicCue::Load(CInputStream& in) {
  x8_ = CObjectId(in);
  x18_ = in.Get< ushort >();
  x1c_ = in.Get< ushort >();
  x20_ = in.Get< ushort >();
  x24_ = in.Get< ushort >();
  x28_ = in.Get< bool >();
  x29_ = in.Get< bool >();
  x2c_ = in.Get< ushort >();
  x30_ = in.Get< ushort >();
  mName = rstl::string(in);
  const uint layers = in.Get< uint >();
  mLayers.reserve(layers);
  for (uint i = 0; i < layers; ++i) {
    mLayers.emplace_back(in);
  }
  const uint states = in.Get< uint >();
  mLayerStates.reserve(states);
  for (uint i = 0; i < states; ++i) {
    mLayerStates.emplace_back(in);
  }
}

CMusicCue::~CMusicCue() {}

CMusicCueLayer::CMusicCueLayer(CInputStream& in) : mName(in) {
  const int count = in.Get< int >();
  mSounds.reserve(ulong(long(count)));
  for (int i = 0; i < count; ++i) {
    mSounds.emplace_back(in);
  }
}

CMusicCueLayer::CMusicCueLayer() {}

CMusicCueLayer::~CMusicCueLayer() {}

CMusicCueLayerState::CMusicCueLayerState(CInputStream& in) : mName(in), mId(in) {
  const uint count = in.Get< uint >();
  mLayers.reserve(count);
  for (uint i = 0; i < count; ++i) {
    mLayers.push_back(in.Get< bool >());
  }
}

CMusicCueLayerState::CMusicCueLayerState() : mId(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0) {}

CMusicCueLayerState::~CMusicCueLayerState() {}

extern const SFactoryDefinition FMusicCueFactoryDef;
const SFactoryDefinition FMusicCueFactoryDef = {&FMusicCueFactory, 0, 'MCUE'};

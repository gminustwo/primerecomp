#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectReference.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class CMemoryInStream;
class CObjectTag;
class IObjectStore;

// One layer of a cue: its name and its sounds.
class CMusicCueLayer {
public:
  CMusicCueLayer();
  CMusicCueLayer(CInputStream& in);
  ~CMusicCueLayer();

private:
  rstl::string mName;
  rstl::vector< CObjectId > mSounds; // the name is a guess
};
CHECK_SIZEOF(CMusicCueLayer, 0x28);

// Which of the layers are heard in one state of the cue.
class CMusicCueLayerState {
public:
  CMusicCueLayerState();
  CMusicCueLayerState(CInputStream& in);
  ~CMusicCueLayerState();

private:
  rstl::string mName;
  CGuid mId;
  rstl::vector< bool > mLayers; // the name is a guess
};
CHECK_SIZEOF(CMusicCueLayerState, 0x38);

// A piece of music in layers. Nothing in the game's own code asks for one by its members, so their names are open.
class CMusicCue {
public:
  CMusicCue(const rstl::auto_ptr< uchar >& data, int size, const CObjectTag& tag);
  CMusicCue(CMemoryInStream& in);
  virtual ~CMusicCue();

  static uint ResType();

private:
  void Load(CInputStream& in); // the game inlines it; the name is a guess

  CObjectId x8_;
  int x18_;
  int x1c_;
  int x20_;
  int x24_;
  bool x28_;
  bool x29_;
  int x2c_;
  int x30_;
  rstl::string mName; // a guess
  rstl::vector< CMusicCueLayer > mLayers;
  rstl::vector< CMusicCueLayerState > mLayerStates;
};
CHECK_SIZEOF(CMusicCue, 0x70);

const CFactoryFnReturn FMusicCueFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                        IObjectStore* store);

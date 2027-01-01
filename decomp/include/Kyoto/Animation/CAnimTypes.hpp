#pragma once

#include "types.h"

// Kinds of the parts of animations. The names of the values are guesses.
namespace NAnim {
enum EAnimType { kAT_Stream, kAT_Sequence, kAT_Grid };

enum EGraphNodeType : uchar {
  kGNT_Stream,
  kGNT_Sequence,
  kGNT_Grid,
  kGNT_BlendTransition,
  kGNT_MetaTransition,
  kGNT_Fade,
  kGNT_ChannelTree,
  kGNT_ChannelChain,
};

enum ETransitionType : uchar {
  kTT_Snap,
  kTT_Blend,
  kTT_Tween,
  kTT_Meta,
  kTT_MetaSequence,
};
} // namespace NAnim

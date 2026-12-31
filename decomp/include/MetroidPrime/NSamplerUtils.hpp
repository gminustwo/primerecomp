#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CGameObjectComponent;

// Where a sampler's sounds come from. The names of the values are guesses.
enum EAudioSamplerPositionSource : int { kASP_None, kASP_Sampler, kASP_Sender, kASP_Sender2 };

namespace NSamplerUtils {
// Nothing: the sound has no place.
rstl::optional_object< CVector3f > GetPlaybackPosition(EAudioSamplerPositionSource source,
                                                       const CGameObjectComponent* sampler,
                                                       const CGameObjectComponent* sender);
} // namespace NSamplerUtils

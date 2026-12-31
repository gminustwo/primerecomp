#include "MetroidPrime/NSamplerUtils.hpp"

#include "MetroidPrime/CEntityGOC.hpp"

namespace NSamplerUtils {

rstl::optional_object< CVector3f > GetPlaybackPosition(EAudioSamplerPositionSource source,
                                                       const CGameObjectComponent* sampler,
                                                       const CGameObjectComponent* sender) {
  switch (source) {
  case kASP_Sampler:
    if (sampler != nullptr) {
      return sampler->EntityGOC()->Placement().mTranslation;
    }
    break;
  case kASP_Sender:
  case kASP_Sender2:
    if (sender != nullptr) {
      return sender->EntityGOC()->Placement().mTranslation;
    }
    break;
  default:
    break;
  }
  return rstl::optional_object< CVector3f >();
}

} // namespace NSamplerUtils

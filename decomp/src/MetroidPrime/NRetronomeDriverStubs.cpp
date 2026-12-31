#include "MetroidPrime/NRetronomeDriverStubs.hpp"

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CChar.hpp"

void NRetronomeDriverStubs::set_animation_time(CChar& chr, float time) {
  const rstl::optional_object< int > anim = chr.GetRightMostAnimationId();
  if (anim.valid()) {
    CAnimPlaybackParms parms(*anim, false);
    parms.SetSnap(true);
    parms.SetTimeOffset(time);
    chr.PlayAnimation(parms);
  }
}

#pragma once

#include "Kyoto/Animation/CChar.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CColorModifierGOC.hpp"
#include "MetroidPrime/Components/CSplineMotionGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "types.h"

// The game inlines both of these; the names are guesses.

// Slower than this counts as standing still.
static inline float SlowestPlaybackRate() {
  static const float skRate = 1.f / 64.f;
  return skRate;
}

// Sets how fast the linked objects play their animation, or move along their spline, or change their color.
static inline void SetPlaybackRateOfLinkedObjects(const CGameObjectComponent& component, CStateManager& mgr,
                                                  NScriptMsg::EScriptLink link, float rate) {
  const bool stands = rate <= SlowestPlaybackRate();
  const CStateManagerObject& objects = mgr.ObjectManager();
  const NGOCUtils::CIsActiveGOCPredicate predicate;
  NGOCIter::CLinkedObjectRange range = component.LinkedObjectRange(objects, link, &predicate);
  NGOCIter::CLinkedObjectRange::const_iterator it = range.begin();
  const NGOCIter::CLinkedObjectRange::const_iterator end = range.end();
  for (; it != end; ++it) {
    const CEntityGOC* const entity = NGOCUtils::GetRepresentativeEntity(*it, mgr);
    if (entity == nullptr) {
      continue;
    }
    if (CChar* const character = NEntityUtils::CharacterFromEntity(mgr, *entity)) {
      if (stands) {
        if (!character->GetPauseAnimation()) {
          character->SetPauseAnimation(true);
        }
      } else {
        if (character->GetPauseAnimation()) {
          character->SetPauseAnimation(false);
        }
        character->SetPlaybackRate(rate);
      }
    } else if (CSplineMotionGOC* const motion = FindComponent< CSplineMotionGOC >(mgr, *entity, 0x2c4f2d31)) {
      motion->SetPlaybackRate(rate);
    } else if (CColorModifierGOC* const color = FindComponent< CColorModifierGOC >(mgr, *entity, 0xb85d6790)) {
      color->SetPlaybackRate(rate);
    }
  }
}

#pragma once

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "types.h"

// What many elements do. The names are guesses: the game inlines all of it.
namespace NElement {

inline uint NextRandom(const NEvaluator::CVarContext& ctx) {
  const uint seed = ctx.mRandom->GetSeed() * 0x41c64e6d + 0x3039;
  ctx.mRandom->SetSeed(seed);
  return seed;
}
// Both ends can come up.
inline int RandomInt(const NEvaluator::CVarContext& ctx, int min, int max) {
  return int((NextRandom(ctx) >> 16) % uint(max - min + 1)) + min;
}
// From 0 up to 1.
inline float RandomFloat(const NEvaluator::CVarContext& ctx) {
  return float(NextRandom(ctx) & 0xfffffff) * (1.f / 268435456.f);
}
inline bool RandomBool(const NEvaluator::CVarContext& ctx) {
  return (NextRandom(ctx) & 0x10000) != 0;
}

template < typename T >
inline bool GetVar(const NEvaluator::CVarContext& ctx, const NEvaluator::SAddVarAddress& address,
                   T& out) {
  if (!address.IsPlaced()) {
    return false;
  }
  out = ctx.Var< T >(address);
  return true;
}

// Of the effect this one belongs to.
template < typename T >
inline bool GetParentVar(const NEvaluator::CVarContext& ctx,
                         const NEvaluator::SAddVarAddress& address, const T& fallback, T& out) {
  if (address.IsPlaced()) {
    if (ctx.mParent == nullptr) {
      return false;
    }
    out = ctx.mParent->Var< T >(address);
  } else {
    if (ctx.mSystem->mNoGroupNode) {
      return false;
    }
    out = fallback;
  }
  return true;
}

// Of the outermost effect, as far as they are all of the usual kind.
template < typename T >
inline bool GetTopmostVar(const NEvaluator::CVarContext& ctx,
                          const NEvaluator::SAddVarAddress& address, const T& fallback, T& out) {
  if (address.IsPlaced()) {
    if (ctx.mParent == nullptr) {
      return false;
    }
    const NEvaluator::CVarContext* top = &ctx;
    for (const NEvaluator::CVarContext* it = ctx.mParent; it != nullptr; it = it->mParent) {
      if (it->mSystem == nullptr || it->mSystem->GetResType() != 'GENP') {
        break;
      }
      top = it;
    }
    out = top->Var< T >(address);
  } else {
    if (ctx.mSystem->mNoGroupNode) {
      return false;
    }
    out = fallback;
  }
  return true;
}

} // namespace NElement

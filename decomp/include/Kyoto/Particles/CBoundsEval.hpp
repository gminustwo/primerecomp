#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Math/CAABoxOptional.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CElementGen;

// Finds out how much room an effect takes. The names of the members are guesses.
class CBoundsEval {
public:
  typedef const CAABoxOptional& (CBoundsEval::*TSolve)(NEvaluator::CVarContext& ctx);

  inline CBoundsEval(TSolve solve, CAABoxOptional* bounds) : mSolve(solve), mBounds(bounds) {}
  virtual ~CBoundsEval() {}
  virtual void AddParticle(NEvaluator::CVarContext& ctx) {}
  virtual const CAABoxOptional& Finish(NEvaluator::CVarContext& ctx) { return *mBounds; }

  const CAABoxOptional& SolveNullFunc(NEvaluator::CVarContext& ctx) { return *mBounds; }

  inline const CAABoxOptional& Solve(NEvaluator::CVarContext& ctx) { return (this->*mSolve)(ctx); }
  inline const CAABoxOptional& GetBounds() const { return *mBounds; }
  inline CAABoxOptional* BoundsPtr() const { return mBounds; }

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(15), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  TSolve mSolve;
  CAABoxOptional* mBounds;
};
CHECK_SIZEOF(CBoundsEval, 0x20);

// With the box inside. The name is a guess.
class CBoundsOwnedEval : public CBoundsEval {
public:
  template < typename T >
  inline explicit CBoundsOwnedEval(const CAABoxOptional& (T::*solve)(NEvaluator::CVarContext& ctx))
  : CBoundsEval(static_cast< TSolve >(solve), &mBox) {}

protected:
  CAABoxOptional mBox;
};
CHECK_SIZEOF(CBoundsOwnedEval, 0x40);

// None: whoever makes the effect doesn't need any.
class CBoundsNullEval : public CBoundsOwnedEval {
public:
  inline CBoundsNullEval() : CBoundsOwnedEval(&CBoundsEval::SolveNullFunc) {}
};

// Those of another one.
class CBoundsSharedEval : public CBoundsEval {
public:
  inline explicit CBoundsSharedEval(CAABoxOptional* bounds) : CBoundsEval(&CBoundsEval::SolveNullFunc, bounds) {}
};

// The base of those that turn and move with the effect.
class CBoundsSystemEval : public CBoundsOwnedEval {
public:
  template < typename T >
  inline explicit CBoundsSystemEval(const CAABoxOptional& (T::*solve)(NEvaluator::CVarContext& ctx))
  : CBoundsOwnedEval(solve) {}

  const CAABoxOptional& TransformBounds(CElementGen* system);
};

// The size is in the description.
class CBoundsFixedEval : public CBoundsSystemEval {
public:
  inline CBoundsFixedEval() : CBoundsSystemEval(&CBoundsFixedEval::SolveFunc) {}

  const CAABoxOptional& SolveFunc(NEvaluator::CVarContext& ctx);
};

// From where the particles are and how large.
class CBoundsSpriteEval : public CBoundsSystemEval {
public:
  inline CBoundsSpriteEval() : CBoundsSystemEval(&CBoundsSpriteEval::SolveFunc) {}

  const CAABoxOptional& SolveFunc(NEvaluator::CVarContext& ctx);
};

// Gets one particle after the other from the effect.
class CBoundsModelBaseEval : public CBoundsOwnedEval {
public:
  inline CBoundsModelBaseEval() : CBoundsOwnedEval(&CBoundsModelBaseEval::SolveFunc) {}

  const CAABoxOptional& SolveFunc(NEvaluator::CVarContext& ctx);
};

// Flat particles that are turned.
class CBoundsPlanarEval : public CBoundsModelBaseEval {
public:
  void AddParticle(NEvaluator::CVarContext& ctx) override;
};

class CBoundsModelEval : public CBoundsModelBaseEval {
public:
  void AddParticle(NEvaluator::CVarContext& ctx) override;
};

// Two together: the particles' and that of the effects they started.
class CBoundsPairEval : public CBoundsOwnedEval {
public:
  inline CBoundsPairEval(CBoundsEval* own, CBoundsEval* children)
  : CBoundsOwnedEval(&CBoundsPairEval::SolveFunc), mOwn(own), mChildren(children) {}

  void AddParticle(NEvaluator::CVarContext& ctx) override;
  const CAABoxOptional& Finish(NEvaluator::CVarContext& ctx) override;

  const CAABoxOptional& SolveFunc(NEvaluator::CVarContext& ctx);

private:
  rstl::single_ptr< CBoundsEval > mOwn;
  rstl::single_ptr< CBoundsEval > mChildren;
};
CHECK_SIZEOF(CBoundsPairEval, 0x50);

// From the effects it started.
class CBoundsShellEval : public CBoundsOwnedEval {
public:
  inline CBoundsShellEval() : CBoundsOwnedEval(&CBoundsShellEval::SolveFunc) {}

  const CAABoxOptional& SolveFunc(NEvaluator::CVarContext& ctx);
};

// From where the nodes of a swoosh are.
class CBoundsSwooshEval : public CBoundsOwnedEval {
public:
  inline CBoundsSwooshEval() : CBoundsOwnedEval(&CBoundsSwooshEval::SolveFunc) {}

  const CAABoxOptional& SolveFunc(NEvaluator::CVarContext& ctx);
};

// The same, with the size of its cross section.
class CBoundsSwooshWithOffsetsEval : public CBoundsOwnedEval {
public:
  inline CBoundsSwooshWithOffsetsEval() : CBoundsOwnedEval(&CBoundsSwooshWithOffsetsEval::SolveFunc) {}

  const CAABoxOptional& SolveFunc(NEvaluator::CVarContext& ctx);
};

// An electric effect keeps its own bounds.
class CBoundsElectricEval : public CBoundsOwnedEval {
public:
  inline CBoundsElectricEval() : CBoundsOwnedEval(&CBoundsElectricEval::SolveFunc) {}

  const CAABoxOptional& SolveFunc(NEvaluator::CVarContext& ctx);
};

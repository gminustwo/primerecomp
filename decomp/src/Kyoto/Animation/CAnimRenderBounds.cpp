#include "Kyoto/Animation/CAnimRenderBounds.hpp"

#include "Kyoto/Animation/CAnimCollisionPrim.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CTransform4f.hpp"

CAnimRenderBoundsDefault::CAnimRenderBoundsDefault(uint node) : mBounds(CAABox::skInvertedBox), mNode(node) {}

const CAABox* CAnimRenderBoundsDefault::Update(CChar* chr) {
  mBounds = chr->GetStaticBounds().GetTransformedAABox(chr->GetTransform(mNode));
  return &mBounds;
}

const CAABox& CAnimRenderBoundsDefault::GetBounds() const { return mBounds; }

CAnimRenderBoundsPrim::CAnimRenderBoundsPrim(const rstl::vector< rstl::ncrc_ptr< CAnimCollisionPrimInst > >& prims)
: mBounds(CAABox::skInvertedBox), mPrims(prims) {}

CAnimRenderBoundsPrim::~CAnimRenderBoundsPrim() {}

const CAABox* CAnimRenderBoundsPrim::Update(CChar* chr) {
  if (mPrims.size() == 0) {
    return &chr->GetStaticBounds();
  }
  mPrims[0]->Update(chr);
  mBounds = mPrims[0]->GetShape()->BuildBounds();
  for (int i = 1; i < mPrims.size(); ++i) {
    CAnimCollisionPrimInst* const prim = mPrims[i].get();
    prim->Update(chr);
    const CAABox bounds = prim->GetShape()->BuildBounds();
    mBounds.AccumulateBounds(bounds.GetMinPoint());
    mBounds.AccumulateBounds(bounds.GetMaxPoint());
  }
  return &mBounds;
}

const CAABox& CAnimRenderBoundsPrim::GetBounds() const { return mBounds; }

CAnimRenderBounds::~CAnimRenderBounds() {}

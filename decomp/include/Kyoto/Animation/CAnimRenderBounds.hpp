#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimCollisionPrimInst;
class CChar;

// Works out the box that a character is drawn in.
class CAnimRenderBounds {
public:
  virtual ~CAnimRenderBounds();
  virtual const CAABox* Update(CChar* chr) = 0;
  virtual const CAABox& GetBounds() const = 0;
};

// The box of its model, moved along with one node.
class CAnimRenderBoundsDefault : public CAnimRenderBounds {
public:
  explicit CAnimRenderBoundsDefault(uint node);
  const CAABox* Update(CChar* chr) override;
  const CAABox& GetBounds() const override;

private:
  CAABox mBounds;
  uint mNode;
};
CHECK_SIZEOF(CAnimRenderBoundsDefault, 0x28);

// The box around shapes that follow its nodes.
class CAnimRenderBoundsPrim : public CAnimRenderBounds {
public:
  explicit CAnimRenderBoundsPrim(const rstl::vector< rstl::ncrc_ptr< CAnimCollisionPrimInst > >& prims);
  ~CAnimRenderBoundsPrim() override;
  const CAABox* Update(CChar* chr) override;
  const CAABox& GetBounds() const override;

private:
  CAABox mBounds;
  rstl::vector< rstl::ncrc_ptr< CAnimCollisionPrimInst > > mPrims;
};
CHECK_SIZEOF(CAnimRenderBoundsPrim, 0x30);

#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimCollisionPrim;
class CAnimCollisionPrimData;
class CAnimCollisionPrimInst;
class CAnimRenderBounds;
class CInputStream;

// Some of the shapes, under a name. The names of the fields are guesses.
class CAnimCollisionPrimSet {
public:
  CAnimCollisionPrimSet(const CStringHashedCase& name, int count); // room for so many
  CAnimCollisionPrimSet(const CStringHashedCase& name, const rstl::vector< const CAnimCollisionPrim* >& prims);
  ~CAnimCollisionPrimSet();
  static CAnimCollisionPrimSet* New(CInputStream& in, const CAnimCollisionPrimData& data);

  bool BuildSet(rstl::vector< rstl::ncrc_ptr< CAnimCollisionPrimInst > >& out) const; // adds one of each

  inline const CStringHashedCase& GetName() const { return mName; }

private:
  CStringHashedCase mName;
  rstl::vector< const CAnimCollisionPrim* > mPrims;
};
CHECK_SIZEOF(CAnimCollisionPrimSet, 0x30);

// Shapes that follow the nodes of a character, for its collisions. The names of the fields are guesses.
class CAnimCollisionPrimData {
public:
  CAnimCollisionPrimData(CInputStream& in);
  CAnimCollisionPrimData(const rstl::vector< CAnimCollisionPrim* >& prims,
                         const rstl::vector< CAnimCollisionPrimSet* >& sets, const rstl::vector< CGuid >& setIds);
  ~CAnimCollisionPrimData();

  const CAnimCollisionPrim* GetPrimByName(const CStringHashedCase& name) const;
  const CAnimCollisionPrimSet* GetSetByName(const CStringHashedCase& name) const;
  int GetShapeIdxById(const CGuid& id) const; // -1: none
  int GetSetIdxById(const CGuid& id) const;
  bool BuildCollisionSet(const rstl::string& name,
                         rstl::vector< rstl::ncrc_ptr< CAnimCollisionPrimInst > >& out) const; // whether there is one
  CAnimRenderBounds* BuildRenderBounds() const; // from the set "RenderBounds"

  inline const CAnimCollisionPrimSet* GetSet(int set) const { return mSets[set]; }

private:
  rstl::vector< CAnimCollisionPrim* > mPrims;
  rstl::vector< CAnimCollisionPrimSet* > mSets;
  rstl::vector< CGuid > mSetIds;
};
CHECK_SIZEOF(CAnimCollisionPrimData, 0x30);

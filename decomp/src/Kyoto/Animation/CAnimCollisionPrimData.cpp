#include "Kyoto/Animation/CAnimCollisionPrimData.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimCollisionPrim.hpp"
#include "Kyoto/Animation/CAnimRenderBounds.hpp"
#include "Kyoto/Streams/CInputStream.hpp"

CAnimCollisionPrimSet::CAnimCollisionPrimSet(const CStringHashedCase& name, int count) : mName(name) {
  mPrims.reserve(count);
}

CAnimCollisionPrimSet::CAnimCollisionPrimSet(const CStringHashedCase& name,
                                             const rstl::vector< const CAnimCollisionPrim* >& prims)
: mName(name), mPrims(prims) {}

CAnimCollisionPrimSet::~CAnimCollisionPrimSet() {}

CAnimCollisionPrimSet* CAnimCollisionPrimSet::New(CInputStream& in, const CAnimCollisionPrimData& data) {
  const CStringHashedCase name(in);
  const int count = in.ReadInt32();
  CAnimCollisionPrimSet* const set = NEW CAnimCollisionPrimSet(name, count);
  for (int i = 0; i < count; ++i) {
    const CStringHashedCase prim(in);
    set->mPrims.push_back(data.GetPrimByName(prim));
  }
  return set;
}

const CAnimCollisionPrim* CAnimCollisionPrimData::GetPrimByName(const CStringHashedCase& name) const {
  for (const CAnimCollisionPrim* prim : mPrims) {
    if (prim->GetName().GetHash() == name.GetHash()) {
      return prim;
    }
  }
  return nullptr;
}

bool CAnimCollisionPrimSet::BuildSet(rstl::vector< rstl::ncrc_ptr< CAnimCollisionPrimInst > >& out) const {
  out.reserve(out.size() + mPrims.size());
  for (const CAnimCollisionPrim* prim : mPrims) {
    const rstl::ncrc_ptr< CAnimCollisionPrimInst > inst = prim->CreateInst();
    out.push_back(inst);
  }
  return true;
}

CAnimCollisionPrimData::CAnimCollisionPrimData(CInputStream& in) {
  const int prims = in.ReadInt32();
  mPrims.reserve(prims);
  for (int i = 0; i < prims; ++i) {
    mPrims.push_back(CAnimCollisionPrim::New(in));
  }
  const int sets = in.ReadInt32();
  mSets.reserve(sets);
  for (int i = 0; i < sets; ++i) {
    mSets.push_back(CAnimCollisionPrimSet::New(in, *this));
  }
  const int ids = in.ReadInt32();
  mSetIds.reserve(ids);
  for (int i = 0; i < ids; ++i) {
    mSetIds.push_back(CGuid(in));
  }
}

CAnimCollisionPrimData::CAnimCollisionPrimData(const rstl::vector< CAnimCollisionPrim* >& prims,
                                               const rstl::vector< CAnimCollisionPrimSet* >& sets,
                                               const rstl::vector< CGuid >& setIds)
: mPrims(prims), mSets(sets), mSetIds(setIds) {}

CAnimCollisionPrimData::~CAnimCollisionPrimData() {
  for (int i = 0; i < mPrims.size(); ++i) {
    delete mPrims[i];
    mPrims[i] = nullptr;
  }
  mPrims.clear();
  for (int i = 0; i < mSets.size(); ++i) {
    delete mSets[i];
    mSets[i] = nullptr;
  }
  mSets.clear();
}

bool CAnimCollisionPrimData::BuildCollisionSet(const rstl::string& name,
                                               rstl::vector< rstl::ncrc_ptr< CAnimCollisionPrimInst > >& out) const {
  const CStringHashedCase hashed(name);
  if (const CAnimCollisionPrimSet* const set = GetSetByName(hashed)) {
    set->BuildSet(out);
    return true;
  }
  return false;
}

const CAnimCollisionPrimSet* CAnimCollisionPrimData::GetSetByName(const CStringHashedCase& name) const {
  for (const CAnimCollisionPrimSet* set : mSets) {
    if (set->GetName().GetHash() == name.GetHash()) {
      return set;
    }
  }
  return nullptr;
}

int CAnimCollisionPrimData::GetShapeIdxById(const CGuid& id) const {
  for (int i = 0; i < mPrims.size(); ++i) {
    if (mPrims[i]->GetId() == id) {
      return i;
    }
  }
  return -1;
}

int CAnimCollisionPrimData::GetSetIdxById(const CGuid& id) const {
  for (int i = 0; i < mSetIds.size(); ++i) {
    if (mSetIds[i] == id) {
      return i;
    }
  }
  return -1;
}

CAnimRenderBounds* CAnimCollisionPrimData::BuildRenderBounds() const {
  const CStringHashedCase name(rstl::string_l("RenderBounds"));
  if (const CAnimCollisionPrimSet* const set = GetSetByName(name)) {
    rstl::vector< rstl::ncrc_ptr< CAnimCollisionPrimInst > > prims;
    set->BuildSet(prims);
    return NEW CAnimRenderBoundsPrim(prims);
  }
  return nullptr;
}

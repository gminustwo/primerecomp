#include "Kyoto/Animation/CSysAnimResourcesRef.hpp"

#include "Kyoto/Animation/CCharSolver.hpp"
#include "Kyoto/Animation/CSpacePirateGridAim.hpp"
#include "Kyoto/Animation/CSpacePirateHeadAim.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CParticleResourceRef.hpp"
#include "MetroidPrime/CFlyingPirateRagdoll.hpp"
#include "MetroidPrime/CSpacePirateRagdoll.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"

namespace {

typedef rstl::intrusive_ptr< CCharSolver > (*TCreateSolver)(const CChar* chr);

struct SSolver {
  inline SSolver(const CStringHashedCase& name, TCreateSolver create) : mName(name), mCreate(create) {}

  CStringHashedCase mName;
  TCreateSolver mCreate;
};
CHECK_SIZEOF(SSolver, 0x28);

struct SUnloadedResource {
  inline SUnloadedResource(const CObjectTag& tag, const CToken& token) : mTag(tag), mToken(token) {}

  CObjectTag mTag;
  CToken mToken;
};
CHECK_SIZEOF(SUnloadedResource, 0x40);

class CSysAnimResources {
public:
  inline CSysAnimResources() : mRefCount(1) {}

  inline void AddSolver(const CStringHashedCase& name, TCreateSolver create) {
    const SSolver solver(name, create);
    if (uint(mSolvers.size() + 1) > uint(mSolvers.capacity())) {
      const ulong more = ulong(long(mSolvers.size() >> 2));
      mSolvers.reserve((more > 4 ? more : 4) + long(mSolvers.capacity()));
    }
    mSolvers.push_back(solver);
  }

  int mRefCount;
  CParticleResourceRef mParticles;
  rstl::vector< rstl::rc_ptr< SUnloadedResource > > mUnloaded;
  rstl::vector< SSolver > mSolvers;
};
CHECK_SIZEOF(CSysAnimResources, 0x28);

} // namespace

static CSysAnimResources* sResources;

CSysAnimResourcesRef::CSysAnimResourcesRef(bool disableUpdateJobs) {
  if (sResources != nullptr) {
    ++sResources->mRefCount;
    return;
  }
  CSysAnimResources* const resources = NEW CSysAnimResources();
  if (disableUpdateJobs) {
    CParticleResourceRef::PermanentlyDisableUpdateJobs();
  }
  resources->AddSolver(CSpacePirateHeadAim::skStaticName, &CSpacePirateHeadAim::Create);
  resources->AddSolver(CSpacePirateGridAim::skStaticName, &CSpacePirateGridAim::Create);
  resources->AddSolver(CSpacePirateRagdoll::skStaticName, &CSpacePirateRagdoll::Create);
  resources->AddSolver(CFlyingPirateRagdoll::skStaticName, &CFlyingPirateRagdoll::Create);
  sResources = resources;
}

CSysAnimResourcesRef::~CSysAnimResourcesRef() {
  CSysAnimResources* const resources = sResources;
  if (resources != nullptr && resources->mRefCount != 0 && --resources->mRefCount == 0) {
    sResources = nullptr;
    delete resources;
  }
}

bool CSysAnimResourcesRef::AddUnloadedResource(const CObjectTag& tag, CToken& token) {
  CSysAnimResources* const resources = sResources;
  if (resources == nullptr) {
    return false;
  }
  rstl::vector< rstl::rc_ptr< SUnloadedResource > >& unloaded = resources->mUnloaded;
  for (int i = 0; i < unloaded.size(); ++i) {
    if (unloaded[ulong(long(i))]->mTag.GetId() == tag.GetId()) {
      return false;
    }
  }
  const ulong needed = ulong(long(unloaded.size())) + 8;
  if (ulong(long(unloaded.capacity())) < needed) {
    const ulong twice = ulong(long(unloaded.capacity() * 2));
    ulong capacity = twice > 8 ? twice : 8;
    while (capacity < needed) {
      capacity *= 2;
    }
    unloaded.reserve(capacity);
  }
  unloaded.push_back(rstl::rc_ptr< SUnloadedResource >(NEW SUnloadedResource(tag, token)));
  return true;
}

bool CSysAnimResourcesRef::RemoveUnloadedResource(const CObjectTag& tag) {
  CSysAnimResources* const resources = sResources;
  if (resources == nullptr) {
    return false;
  }
  rstl::vector< rstl::rc_ptr< SUnloadedResource > >& unloaded = resources->mUnloaded;
  for (int i = 0; i < unloaded.size(); ++i) {
    if (unloaded[ulong(long(i))]->mTag.GetId() == tag.GetId()) {
      unloaded.erase(unloaded.begin() + i);
      if (unloaded.empty()) {
        // The memory goes too.
        unloaded = rstl::vector< rstl::rc_ptr< SUnloadedResource > >();
      }
      return true;
    }
  }
  return false;
}

rstl::intrusive_ptr< CCharSolver > CSysAnimResourcesRef::CreateProcedural(const CChar* chr,
                                                                          const CStringHashedCase& name) {
  if (sResources != nullptr) {
    for (const SSolver& solver : sResources->mSolvers) {
      if (solver.mName == name) {
        return solver.mCreate(chr);
      }
    }
  }
  return nullptr;
}

rstl::intrusive_ptr< CCharSolver > CSysAnimResourcesRef::CreateProceduralByHash(const CChar* chr, uint hash) {
  if (sResources != nullptr) {
    for (const SSolver& solver : sResources->mSolvers) {
      if (solver.mName.GetHash() == hash) {
        return solver.mCreate(chr);
      }
    }
  }
  return nullptr;
}

#pragma once

#include "rstl/intrusive_ptr.hpp"
#include "types.h"

class CChar;
class CCharSolver;
class CObjectTag;
class CStringHashedCase;
class CToken;

// Everybody who holds one shares a list of what can change the poses of characters, and of resources whose memory is
// gone but not the tokens on them.
class CSysAnimResourcesRef {
public:
  explicit CSysAnimResourcesRef(bool disableUpdateJobs);
  ~CSysAnimResourcesRef();

  // Whether it's new; false without a list too.
  static bool AddUnloadedResource(const CObjectTag& tag, CToken& token);
  static bool RemoveUnloadedResource(const CObjectTag& tag);

  // Whatever changes the poses of characters goes by a name. Null when there is none of that name.
  static rstl::intrusive_ptr< CCharSolver > CreateProcedural(const CChar* chr, const CStringHashedCase& name);
  static rstl::intrusive_ptr< CCharSolver > CreateProceduralByHash(const CChar* chr, uint hash);
};

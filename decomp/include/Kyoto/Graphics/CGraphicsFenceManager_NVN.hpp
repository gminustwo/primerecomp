#pragma once

#include "Kyoto/Graphics/CGraphicsHandleIndexer_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "nvn/nvn.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct TFenceId {
  static const uint kInvalid = ~0u;

  uint mValue;
};

// Fences say when the graphics card is done with something. They are made in bundles, more when none
// is left.
class CGraphicsFenceManager_NVN {
public:
  CGraphicsFenceManager_NVN(NVNdevice& device, uint fencesPerBundle);
  ~CGraphicsFenceManager_NVN();

  void AddFenceBundle(NVNdevice& device);
  void ExpandFenceStorage(NVNdevice& device, uint count);

  uint AllocFenceIds(TFenceId* ids, uint count); // how many it got
  void FreeFenceIds(const TFenceId* ids, uint count);
  void SubmitFences(NVNqueue& queue, const TFenceId* ids, uint count);
  bool IsComplete(TFenceId id) const;

private:
  class CFenceBundle {
  public:
    CFenceBundle(uint count);
    CFenceBundle(CFenceBundle&& other) = default;

    void InitializeFences(NVNdevice& device);
    void FinalizeFences();
    uint AllocFenceId();
    void FreeFenceId(uint id);
    void SubmitFence(NVNqueue& queue, uint id);
    bool IsComplete(uint id) const;

  private:
    rstl::vector< NVNsync, TGraphicsAllocator > mFences;
    CGraphicsHandleIndexer_NVN mIds;
    rstl::bit_vector< rstl::vector< uint, TGraphicsAllocator > > mSubmitted;
  };
  CHECK_SIZEOF(CFenceBundle, 0x50);

  // The bundle's number and the one in it make the id. A bundle holds a power of two.
  inline uint GetBundle(TFenceId id) const { return id.mValue / mFencesPerBundle; }
  inline uint GetIndex(TFenceId id) const { return id.mValue & (mFencesPerBundle - 1); }
  inline uint AllocFenceId();

  rstl::vector< CFenceBundle, TGraphicsAllocator > mBundles;
  uint mFencesPerBundle;
};
CHECK_SIZEOF(CGraphicsFenceManager_NVN, 0x18);

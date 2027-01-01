#pragma once

#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/NRenderMemory.hpp"
#include "Kyoto/Threads/CConcurrentSlotReservation.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CTransform4f;

// Someone's bins with the memory that they use.
struct SScenePreRenderGraphDataBin {
  inline explicit SScenePreRenderGraphDataBin(const CTransform4f& camera)
  : mAllocator(0x10000), mBins(mAllocator, camera, NSceneRenderContext::TFlags()) {}

  NRenderMemory::TAllocator mAllocator;
  CSceneRenderBins mBins;
};

// Bins for jobs that sort nodes into them at the same time, merged when all are done. The names of the fields are
// guesses.
class CConcurrentSceneRenderBins {
public:
  CConcurrentSceneRenderBins();
  ~CConcurrentSceneRenderBins();

  void ResetForRun();
  void MergeAndClear(CSceneRenderBins& bins);
  bool ReserveBin(uint& bin);
  void FreeBin(uint bin);
  rstl::optional_object< SScenePreRenderGraphDataBin >& BinData(uint bin);

private:
  static const int kBins = 2;

  rstl::optional_object< SScenePreRenderGraphDataBin > mBins[kBins];
  CConcurrentSlotReservation mSlots;
};
CHECK_SIZEOF(CConcurrentSceneRenderBins, 0x1080);

// Some of them, as long as it lives. What was in them stays: somebody else goes on with them. The names of the fields
// are guesses.
class CScopedSceneRenderBinData {
public:
  CScopedSceneRenderBinData(CConcurrentSceneRenderBins& bins, const CTransform4f& camera);
  ~CScopedSceneRenderBinData();
  CSceneRenderBins& BinData();

private:
  CConcurrentSceneRenderBins& mBins;
  uint mBin;
};
CHECK_SIZEOF(CScopedSceneRenderBinData, 0x10);

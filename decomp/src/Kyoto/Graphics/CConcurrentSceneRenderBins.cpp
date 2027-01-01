#include "Kyoto/Graphics/CConcurrentSceneRenderBins.hpp"

CConcurrentSceneRenderBins::CConcurrentSceneRenderBins() : mSlots(kBins) {}

CConcurrentSceneRenderBins::~CConcurrentSceneRenderBins() {}

void CConcurrentSceneRenderBins::ResetForRun() {
  for (rstl::optional_object< SScenePreRenderGraphDataBin >& bins : mBins) {
    bins.clear();
  }
  mSlots.FreeAllSlots();
}

void CConcurrentSceneRenderBins::MergeAndClear(CSceneRenderBins& bins) {
  for (rstl::optional_object< SScenePreRenderGraphDataBin >& own : mBins) {
    if (own.valid()) {
      bins.Merge(own->mBins);
      own.clear();
    }
  }
}

bool CConcurrentSceneRenderBins::ReserveBin(uint& bin) { return mSlots.ReserveSlot(bin); }

void CConcurrentSceneRenderBins::FreeBin(uint bin) { mSlots.FreeSlot(bin); }

rstl::optional_object< SScenePreRenderGraphDataBin >& CConcurrentSceneRenderBins::BinData(uint bin) {
  return mBins[bin];
}

CScopedSceneRenderBinData::CScopedSceneRenderBinData(CConcurrentSceneRenderBins& bins, const CTransform4f& camera)
: mBins(bins), mBin(0) {
  mBins.ReserveBin(mBin);
  rstl::optional_object< SScenePreRenderGraphDataBin >& data = mBins.BinData(mBin);
  if (!data.valid()) {
    data.emplace(camera);
  }
}

CScopedSceneRenderBinData::~CScopedSceneRenderBinData() { mBins.FreeBin(mBin); }

CSceneRenderBins& CScopedSceneRenderBinData::BinData() { return mBins.BinData(mBin)->mBins; }

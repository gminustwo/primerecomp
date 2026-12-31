#include "Kyoto/Particles/CModelElement.hpp"

#include "Kyoto/Graphics/NRenderSceneNodeProxyUtil.hpp"

using NEvaluator::CVarContext;

template void rstl::vector< CToken >::insert_into(iterator, ulong, const_iterator);

CModelElement_Sub1::~CModelElement_Sub1() {
  delete mInput1;
  mInput1 = nullptr;
}

void CModelElement_Sub1::GatherInputs() {
  AddInput(mInput1);
  IElement::GatherInputs();
}

bool CModelElement_Sub1::SwapInput(IElement* from, IElement* to) {
  mInput1 = to;
  return true;
}

CModelElementConstant::CModelElementConstant(const CToken& model)
: CModelElement(NEvaluator::kET_ModelElementConstant)
, mModel(model) {
  mModel.Lock();
}

CModelElementConstant::~CModelElementConstant() {}

bool CModelElementConstant::GetAllAssets(rstl::vector< CToken >& assets) const {
  assets.reserve(ulong(assets.size()) + 1);
  assets.push_back(mModel);
  return true;
}

bool CModelElementConstant::GetValue(const CVarContext& ctx, int frame,
                                     SModelSelectionInfo& out) const {
  out.mIndex = 0;
  return true;
}

bool CModelElementConstant::GetConstValue(SModelSelectionInfo& out) const {
  out.mIndex = 0;
  return true;
}

const CToken* CModelElementConstant::GetModel(int index) const { return &mModel; }

CModelElementSelection::CModelElementSelection(rstl::vector< CToken >&& models,
                                               CElementTypeInt& index)
: CModelElement_Sub1(NEvaluator::kET_ModelElementSelection, index)
, mModels(rstl::move(models)) {
  for (auto it = mModels.begin(); it != mModels.end(); ++it) {
    it->Lock();
  }
}

CModelElementSelection::~CModelElementSelection() {}

bool CModelElementSelection::GetAllAssets(rstl::vector< CToken >& assets) const {
  assets.reserve(ulong(assets.size()) + ulong(mModels.size()));
  assets.insert_into(assets.end(), mModels.size(), mModels.begin());
  return true;
}

bool CModelElementSelection::GetValue(const CVarContext& ctx, int frame,
                                      SModelSelectionInfo& out) const {
  int index;
  if (!mInput1->GetValue(ctx, frame, index)) {
    return false;
  }
  out.mIndex = index;
  return true;
}

bool CModelElementSelection::GetConstValue(SModelSelectionInfo& out) const {
  int index;
  if (!mInput1->GetConstValue(index)) {
    return false;
  }
  out.mIndex = index;
  return true;
}

const CToken* CModelElementSelection::GetModel(int index) const {
  return index >= 0 && index < mModels.size() ? &mModels[index] : nullptr;
}

CModelElementSelection2::CModelElementSelection2(CElementTypeInt& index, int count)
: CElementArrayBase(NEvaluator::kVT_Model, NEvaluator::kET_ModelElementSelection2, index, count)
, mModelCount(-1) {}

CModelElementSelection2::~CModelElementSelection2() {}

void CModelElementSelection2::Init() {
  mModelCount = 0;
  for (auto it = mElements.begin(); it != mElements.end(); ++it) {
    mModelCount += (*it)->GetAssetCount();
  }
}

bool CModelElementSelection2::GetAllAssets(rstl::vector< CToken >& assets) const {
  assets.reserve(ulong(assets.size()) + ulong(GetAssetCount()));
  for (auto it = mElements.begin(); it != mElements.end(); ++it) {
    if (!(*it)->GetAllAssets(assets)) {
      return false;
    }
  }
  return true;
}

int CModelElementSelection2::GetAssetCount() const { return mModelCount; }

bool CModelElementSelection2::GetValue(const CVarContext& ctx, int frame,
                                       SModelSelectionInfo& out) const {
  int index;
  if (!mIndex->GetValue(ctx, frame, index)) {
    return false;
  }
  index %= mElements.size();
  int first = 0;
  for (int i = 0; i < index; ++i) {
    first += mElements[i]->GetAssetCount();
  }
  SModelSelectionInfo info;
  if (!mElements[index]->GetValue(ctx, frame, info)) {
    return false;
  }
  out.mIndex = first + info.mIndex;
  return true;
}

bool CModelElementSelection2::GetConstValue(SModelSelectionInfo& out) const {
  int index;
  if (!mIndex->GetConstValue(index)) {
    return false;
  }
  index %= mElements.size();
  int first = 0;
  for (int i = 0; i < index; ++i) {
    first += mElements[i]->GetAssetCount();
  }
  SModelSelectionInfo info;
  if (!mElements[index]->GetConstValue(info)) {
    return false;
  }
  out.mIndex = first + info.mIndex;
  return true;
}

const CToken* CModelElementSelection2::GetModel(int index) const {
  for (auto it = mElements.begin(); it != mElements.end(); ++it) {
    const int count = (*it)->GetAssetCount();
    if (index < count) {
      return static_cast< const CModelElement* >(it->get())->GetModel(index);
    }
    index -= count;
  }
  return nullptr;
}

CModelElementSelection2Wrapper::~CModelElementSelection2Wrapper() {}

bool CModelElementSelection2Wrapper::GetAllAssets(rstl::vector< CToken >& assets) const {
  return mSelection->GetAllAssets(assets);
}

int CModelElementSelection2Wrapper::GetAssetCount() const { return mSelection->GetAssetCount(); }

bool CModelElementSelection2Wrapper::GetValue(const CVarContext& ctx, int frame,
                                              SModelSelectionInfo& out) const {
  return mSelection->GetValue(ctx, frame, out);
}

bool CModelElementSelection2Wrapper::GetConstValue(SModelSelectionInfo& out) const {
  return mSelection->GetConstValue(out);
}

const CToken* CModelElementSelection2Wrapper::GetModel(int index) const {
  return mSelection->GetModel(index);
}

void CModelElementSelection2Wrapper::GatherInputs() { AddInput(mSelection.get()); }

CModelMeshElementSelection::CModelMeshElementSelection(CToken& model, CElementTypeInt& mesh)
: CModelElement_Sub1(NEvaluator::kET_ModelMeshElementSelection, mesh)
, mModel(model)
, mMeshCount(0) {
  mModel.Lock();
  mMeshCount = mModel.HasLoaded() ? NRenderSceneNodeProxyUtil::get_model_mesh_count(mModel) : 1;
}

CModelMeshElementSelection::~CModelMeshElementSelection() {}

bool CModelMeshElementSelection::GetAllAssets(rstl::vector< CToken >& assets) const {
  assets.reserve(ulong(assets.size()) + 1);
  assets.push_back(mModel);
  return true;
}

int CModelMeshElementSelection::GetAssetCount() const { return mMeshCount; }

bool CModelMeshElementSelection::GetValue(const CVarContext& ctx, int frame,
                                          SModelSelectionInfo& out) const {
  int mesh;
  if (!mInput1->GetValue(ctx, frame, mesh)) {
    return false;
  }
  out.mIndex = mesh < mMeshCount ? mesh : mMeshCount - 1;
  return true;
}

bool CModelMeshElementSelection::GetConstValue(SModelSelectionInfo& out) const {
  int mesh;
  if (!mInput1->GetConstValue(mesh)) {
    return false;
  }
  out.mIndex = mesh < mMeshCount ? mesh : mMeshCount - 1;
  return true;
}

const CToken* CModelMeshElementSelection::GetModel(int index) const { return &mModel; }

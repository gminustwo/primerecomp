#include "Kyoto/Graphics/CModelRenderStateMaterialInstanceData.hpp"

#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CModelRenderState.hpp"

CModelRenderStateMaterialInstanceData::CModelRenderStateMaterialInstanceData()
: CMaterialInstanceData_NullImplementation(skUnknownMaterialId, TMaterialFlags())
, mDiffuse(1.0f, 1.0f, 1.0f, 1.0f)
, mMultiplied(1.0f, 1.0f, 1.0f, 1.0f)
, mAdded(1.0f, 1.0f, 1.0f, 1.0f)
, mGBufferFlags(0) {}

CModelRenderStateMaterialInstanceData::~CModelRenderStateMaterialInstanceData() {}

const CColor4f* CModelRenderStateMaterialInstanceData::GetColor(EMaterialDataId id) const {
  if (!GetDataMask().Has(id)) {
    return nullptr;
  }
  switch (id) {
  case kMDI_DIFC:
    return &mDiffuse;
  case kMDI_ICNC:
    return &mMultiplied;
  case kMDI_ICMC:
    return &mAdded;
  default:
    return nullptr;
  }
}

const int* CModelRenderStateMaterialInstanceData::GetInt(EMaterialDataId id) const {
  return GetDataMask().Has(id) && id == kMDI_GBFF ? &mGBufferFlags : nullptr;
}

bool CModelRenderStateMaterialInstanceData::IsReady() const {
  return true;
}

void CModelRenderStateMaterialInstanceData::SetFromRenderState(const CModelRenderState& state) {
  TMaterialDataMask mask;
  if (state.mOverrides & (CModelRenderState::kOM_Black18 | CModelRenderState::kOM_White28 |
                          CModelRenderState::kOM_Added | CModelRenderState::kOM_Color)) {
    if (state.mOverrides & CModelRenderState::kOM_Color) {
      mDiffuse = state.mColor;
      mask.Set(kMDI_DIFC);
    }
    if (state.mOverrides & (CModelRenderState::kOM_Black18 | CModelRenderState::kOM_White28)) {
      CColor4f color(1.0f, 1.0f, 1.0f, 1.0f);
      if (state.mOverrides & CModelRenderState::kOM_Black18) {
        color = state.x18_;
      }
      if (state.mOverrides & CModelRenderState::kOM_White28) {
        color = CColor4f::Modulate(color, state.x28_);
      }
      mMultiplied = color;
      mask.Set(kMDI_ICNC);
    }
    if (state.mOverrides & CModelRenderState::kOM_Added) {
      mAdded = state.mAdded;
      mask.Set(kMDI_ICMC);
    }
  }
  mask.Set(kMDI_GBFF);
  mDataMask = mask;
}

void CModelRenderStateMaterialInstanceData::AddDiffuseColor(const CColor4f& color) {
  mDiffuse = color;
  mDataMask.Set(kMDI_DIFC);
}

void CModelRenderStateMaterialInstanceData::AddGBufferFlags(NGBuffer::TRenderFlags flags) {
  mGBufferFlags = flags.GetBits();
  mDataMask.Set(kMDI_GBFF);
}

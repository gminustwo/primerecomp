#include "Kyoto/Graphics/CModelRenderState.hpp"

const uint CModelRenderState::skOverrideMask = kOM_Black18 | kOM_White28 | kOM_Added | kOM_Color;

CModelRenderState::CModelRenderState()
: mOverrides(0)
, x4_(4)
, mColor(1.f, 1.f, 1.f, 1.f)
, x18_(0.f, 0.f, 0.f, 1.f)
, x28_(1.f, 1.f, 1.f, 1.f)
, mAdded(0.f, 0.f, 0.f, 1.f) {}

bool CModelRenderState::GetShouldRender() const { return (mOverrides & 0x108) == 0 || mColor.GetAlpha() > 0.f; }

bool CModelRenderState::GetAllowInstancedRender() const { return (mOverrides & 0x1f7) == 0; }

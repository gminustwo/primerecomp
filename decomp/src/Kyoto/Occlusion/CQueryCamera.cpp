#include "Kyoto/Occlusion/CQueryCamera.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"

namespace NOcclusion {

CQueryCamera::CQueryCamera() : mWorldToScreen(CMatrix4f::skIdentity), mPosition(CVector3f::skZeroVector) {}

CQueryCamera::CQueryCamera(const CTransform4f& xf, const SProjectionState& projection)
: mWorldToScreen(CMatrix4f::skIdentity), mPosition(CVector3f::skZeroVector) {}

CQueryCamera::~CQueryCamera() {}

void CQueryCamera::Initialize(const CTransform4f& xf, const SProjectionState& projection) {
  CTransform4f worldToView = CTransform4f::skIdentity;
  CGraphicsMath::CreateNativeWorldToView(xf, worldToView);
  mWorldToScreen = CGraphicsMath::BuildProjectionMatrix(projection) * CMatrix4f(worldToView);
  mPosition = xf.GetColumn(3);
}

const CVector3f& CQueryCamera::GetCameraPosition() const { return mPosition; }

const uchar* CQueryCamera::GetCameraTransformImpl() const { return mImpl.get(); }

} // namespace NOcclusion

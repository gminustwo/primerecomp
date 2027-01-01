#include "Kyoto/Materials/CViewportMulticastDepthData.hpp"

CViewportMulticastDepthData::CViewportMulticastDepthData(EMaterialDataId id, EDepthType type)
: CMaterialData(id, kMDT_CPLX), mDepthType(type) {}
CViewportMulticastDepthData::~CViewportMulticastDepthData() {}

CViewportMulticastDepthData::EDepthType CViewportMulticastDepthData::GetDepthType() const {
  return mDepthType;
}
const CViewportMulticastDepthData::TVectors& CViewportMulticastDepthData::GetViewportScale() const {
  return mViewportScale;
}
CViewportMulticastDepthData::TVectors& CViewportMulticastDepthData::ViewportScale() {
  return mViewportScale;
}
const CViewportMulticastDepthData::TVectors&
CViewportMulticastDepthData::GetViewportTranslate() const {
  return mViewportTranslate;
}
CViewportMulticastDepthData::TVectors& CViewportMulticastDepthData::ViewportTranslate() {
  return mViewportTranslate;
}
void CViewportMulticastDepthData::SetViewportScale(const TVectors& scale) {
  mViewportScale = scale;
}
void CViewportMulticastDepthData::SetViewportTranslate(const TVectors& translate) {
  mViewportTranslate = translate;
}

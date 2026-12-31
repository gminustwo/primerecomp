#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/vector.hpp"

// For drawing a shadow map's cascades at once: where each goes.
class CViewportMulticastDepthData : public CMaterialData {
public:
  enum EDepthType : int;
  typedef rstl::vector< CVector4f > TVectors;

  CViewportMulticastDepthData(EMaterialDataId id, EDepthType type);
  ~CViewportMulticastDepthData() override;

  EDepthType GetDepthType() const;
  const TVectors& GetViewportScale() const;
  TVectors& ViewportScale();
  const TVectors& GetViewportTranslate() const;
  TVectors& ViewportTranslate();
  void SetViewportScale(const TVectors& scale);
  void SetViewportTranslate(const TVectors& translate);

private:
  EDepthType mDepthType;
  TVectors mViewportScale;
  TVectors mViewportTranslate;
};
CHECK_SIZEOF(CViewportMulticastDepthData, 0x38);

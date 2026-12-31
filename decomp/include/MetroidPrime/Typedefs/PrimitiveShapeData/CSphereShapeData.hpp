#pragma once

#include "Kyoto/Math/CSphere.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSphereShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/IPrimitiveShapeData.hpp"

class CSphereShapeData : public IPrimitiveShapeData {
public:
  CSphereShapeData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CSphereShapeData() override;

  TYPEDEF_CLASS(SphereShapeData);

  CSphereShapeData(const CSphere& sphere);

  // Whether the shape turns with the object; the names of these are guesses.
  inline bool HasLocalOffset() const { return !mProperties || GetData().mLocalOffset; }
  inline const CSphere& GetSphere() const { return mSphere; }
  inline CSphere& Sphere() { return mSphere; }

private:
  const SLdrSphereShapeData& GetData() const { return static_cast< const SLdrSphereShapeData& >(*mProperties); }

  CSphere mSphere;
};
CHECK_SIZEOF(CSphereShapeData, 0x28);

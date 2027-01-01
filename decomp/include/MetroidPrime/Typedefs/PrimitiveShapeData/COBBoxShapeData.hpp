#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOBBoxShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/IPrimitiveShapeData.hpp"

class COBBox;

class COBBoxShapeData : public IPrimitiveShapeData {
public:
  COBBoxShapeData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~COBBoxShapeData() override;

  TYPEDEF_CLASS(OBBoxShapeData);

  COBBoxShapeData(const COBBox& box);

  void SetOBBox(const COBBox& box);

  // Whether the shape turns with the object; the names of these are guesses.
  inline bool HasLocalOffset() const { return !mProperties || GetData().mLocalOffset; }
  inline const CVector3f& GetCenter() const { return mCenter; }
  inline const CVector3f& GetAngles() const { return mRotation; } // in degrees
  inline const CVector3f& GetSize() const { return mSize; }

private:
  const SLdrOBBoxShapeData& GetData() const { return static_cast< const SLdrOBBoxShapeData& >(*mProperties); }

  CVector3f mCenter;
  CVector3f mRotation; // in degrees, around X, Y and Z
  CVector3f mSize;
};
CHECK_SIZEOF(COBBoxShapeData, 0x40);

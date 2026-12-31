#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAABoxShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/IPrimitiveShapeData.hpp"

class CAABoxShapeData : public IPrimitiveShapeData {
public:
  CAABoxShapeData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CAABoxShapeData() override;

  TYPEDEF_CLASS(AABoxShapeData);

  CAABoxShapeData(const CAABox& box);

  static CAABox ComputeAABox(const SLdrAABoxShapeData& data, const CTransform4f& xf);
  CAABox GetAABox() const;

  // Whether the shape turns with the object; the names of these are guesses.
  inline bool HasLocalOffset() const { return !mProperties || GetData().mLocalOffset; }
  inline const CVector3f& GetCenter() const { return mCenter; }
  inline void SetCenter(const CVector3f& center) { mCenter = center; }
  inline const CVector3f& GetSize() const { return mSize; }

private:
  const SLdrAABoxShapeData& GetData() const { return static_cast< const SLdrAABoxShapeData& >(*mProperties); }

  CVector3f mCenter;
  CVector3f mSize;
};
CHECK_SIZEOF(CAABoxShapeData, 0x30);

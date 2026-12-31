#pragma once

#include "Kyoto/Materials/MaterialTypes.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CColor4f;
class CGraphicsTextureToken;
class CGuid;
class CMaterialData;
class CMaterialTextureData;
class CMaterialTextureRawData;
class CMatrix4f;
class CVector4f;
class CVector4i;

typedef int TMaterialHandle; // of a kind of material
static const TMaterialHandle kInvalidMaterialHandle = -2;

// Data for one kind of material. The functions that end in Data and those named after a type give a
// piece of it, or null.
class CMaterialInstanceData {
public:
  CMaterialInstanceData(const CGuid& type, TMaterialFlags flags);
  virtual ~CMaterialInstanceData();
  virtual bool IsReady() const = 0;
  virtual const CMaterialTextureData* GetTextureData(EMaterialDataId id) const = 0;
  virtual const CMaterialData* GetComplexData(EMaterialDataId id) const = 0;
  virtual const CMaterialData* GetDebugData(EMaterialDataId id) const = 0;
  virtual const CColor4f* GetColor(EMaterialDataId id) const = 0;
  virtual const float* GetScalar(EMaterialDataId id) const = 0;
  virtual const int* GetInt(EMaterialDataId id) const = 0;
  virtual const CVector4i* GetInt4(EMaterialDataId id) const = 0;
  virtual const CMatrix4f* GetMatrix4(EMaterialDataId id) const = 0;

  bool IsMaterialDataReady(EMaterialDataId id, EMaterialDataType type) const;

  CMaterialTextureData* TextureData(EMaterialDataId id);
  CMaterialTextureRawData* TextureRawData(EMaterialDataId id);
  const CMaterialTextureRawData* GetTextureRawData(EMaterialDataId id) const;
  CMaterialData* ComplexData(EMaterialDataId id);
  CMaterialData* DebugData(EMaterialDataId id);
  CColor4f* Color(EMaterialDataId id);
  float* Scalar(EMaterialDataId id);
  int* Int(EMaterialDataId id);
  CVector4i* Int4(EMaterialDataId id);
  CMatrix4f* Matrix4(EMaterialDataId id);

  void BindIntData(EMaterialDataId id, int value);
  void BindScalarData(EMaterialDataId id, float value);
  void BindColorData(EMaterialDataId id, const CColor4f& value);
  void BindVec4Data(EMaterialDataId id, const CVector4f& value);
  void BindIntVec4Data(EMaterialDataId id, const CVector4i& value);
  void BindMatrix4Data(EMaterialDataId id, const CMatrix4f& value);
  void BindTextureData(EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);

  inline TMaterialDataMask GetDataMask() const { return mDataMask; }
  inline const TMaterialDataMask& DataMask() const { return mDataMask; }
  inline TMaterialFlags GetFlags() const { return mFlags; }
  inline TMaterialHandle GetMaterialHandle() const { return mMaterial; }

protected:
  TMaterialDataMask mDataMask; // the ids it has
  TMaterialFlags mFlags;
  TMaterialHandle mMaterial;
};
CHECK_SIZEOF(CMaterialInstanceData, 0x20);

// Every piece in an object of its own.
class CMaterialInstanceData_MaterialDataInterface : public CMaterialInstanceData {
public:
  CMaterialInstanceData_MaterialDataInterface(const CGuid& type, TMaterialFlags flags);
  ~CMaterialInstanceData_MaterialDataInterface() override {}
  const CMaterialTextureData* GetTextureData(EMaterialDataId id) const override;
  const CMaterialData* GetComplexData(EMaterialDataId id) const override;
  const CMaterialData* GetDebugData(EMaterialDataId id) const override;
  const CColor4f* GetColor(EMaterialDataId id) const override;
  const float* GetScalar(EMaterialDataId id) const override;
  const int* GetInt(EMaterialDataId id) const override;
  const CVector4i* GetInt4(EMaterialDataId id) const override;
  const CMatrix4f* GetMatrix4(EMaterialDataId id) const override;
  virtual const CMaterialData* GetMaterialData(EMaterialDataId id, EMaterialDataType type) const = 0;

  CMaterialData* MaterialData(EMaterialDataId id, EMaterialDataType type);
};
CHECK_SIZEOF(CMaterialInstanceData_MaterialDataInterface, 0x20);

// Has nothing, whatever is asked for.
class CMaterialInstanceData_NullImplementation : public CMaterialInstanceData {
public:
  CMaterialInstanceData_NullImplementation(const CGuid& type, TMaterialFlags flags);
  const CMaterialTextureData* GetTextureData(EMaterialDataId id) const override;
  const CMaterialData* GetComplexData(EMaterialDataId id) const override;
  const CMaterialData* GetDebugData(EMaterialDataId id) const override;
  const CColor4f* GetColor(EMaterialDataId id) const override;
  const float* GetScalar(EMaterialDataId id) const override;
  const int* GetInt(EMaterialDataId id) const override;
  const CVector4i* GetInt4(EMaterialDataId id) const override;
  const CMatrix4f* GetMatrix4(EMaterialDataId id) const override;
};
CHECK_SIZEOF(CMaterialInstanceData_NullImplementation, 0x20);

// Only the material and its flags.
class CMaterialInstanceData_NoData : public CMaterialInstanceData_NullImplementation {
public:
  CMaterialInstanceData_NoData(const CGuid& type, TMaterialFlags flags);
  bool IsReady() const override;
};
CHECK_SIZEOF(CMaterialInstanceData_NoData, 0x20);

// Owns its pieces, which are in the order of their ids.
class CMaterialInstanceData_Sorted : public CMaterialInstanceData_MaterialDataInterface {
public:
  CMaterialInstanceData_Sorted(const CGuid& type, TMaterialFlags flags, const rstl::vector< CMaterialData* >& data);
  CMaterialInstanceData_Sorted(const CGuid& type, TMaterialFlags flags, rstl::vector< CMaterialData* >&& data);
  CMaterialInstanceData_Sorted(CMaterialInstanceData_Sorted&& other);
  ~CMaterialInstanceData_Sorted() override;
  CMaterialInstanceData_Sorted& operator=(CMaterialInstanceData_Sorted&& other);
  bool IsReady() const override;
  const CMaterialData* GetMaterialData(EMaterialDataId id, EMaterialDataType type) const override;

private:
  void SortMaterialData();
  void RebuildMaterialDataMask();

protected: // for the material of water
  rstl::vector< CMaterialData* > mData;
};
CHECK_SIZEOF(CMaterialInstanceData_Sorted, 0x30);

// For whoever only wants to know which shaders a material has with some flags.
class CMaterialInstanceData_Query : public CMaterialInstanceData_Sorted {
public:
  CMaterialInstanceData_Query(const CGuid& type, TMaterialFlags flags);

  inline void AddDataId(EMaterialDataId id) { mDataMask.Add(TMaterialDataMask(id)); } // the name is a guess
};
CHECK_SIZEOF(CMaterialInstanceData_Query, 0x30);

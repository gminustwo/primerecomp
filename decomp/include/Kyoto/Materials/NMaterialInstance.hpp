#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/NMaterialFormat.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;
class CVector3f;
class CVector4f;
class CVector4i;
struct SFactoryDefinition;

namespace NCustomMaterial {
// The names of the values are guesses, but for the kinds of numbers.
enum EDataType : int {
  kDT_Float1 = 1,
  kDT_Int1 = 2,
  kDT_Float4 = 3,
  kDT_Color = 4,
  kDT_Int4 = 10,
  kDT_Float3 = 11,
};
} // namespace NCustomMaterial

namespace NMaterialInstanceFormat {
uint get_asset_type();
CObjectTag build_tag(const CObjectId& id, const CObjectId& requester);
const SFactoryDefinition& material_instance_factory_def();
}

// The materials of models. The names of fields and enum values are guesses.
namespace NMaterialInstance {
enum ETrait : uchar { kT_0, kT_1, kT_2, kT_3, kT_AllowsLighting, kT_5, kT_Count, kT_Invalid = 0xff };
typedef rstl::enum_bit_field< ETrait, uchar, kT_Count > TTraits;

// A variable of the material that can be changed from outside, and which data it is in.
class CVariableDesc {
public:
  CVariableDesc(CFourCC name, EMaterialDataId id, NCustomMaterial::EDataType type, uchar packing);
  CVariableDesc(CInputStream& in);
  void PutTo(COutputStream& out) const;

  static uchar GetDefaultPackingRule();
  static uchar GetPackingRuleForChannelWrite(uchar channel);

  inline CFourCC GetName() const { return mName; }
  inline EMaterialDataId GetId() const { return EMaterialDataId(mId); }
  inline NCustomMaterial::EDataType GetType() const { return NCustomMaterial::EDataType(mType); }
  inline uchar GetPacking() const { return mPacking; }

private:
  CFourCC mName;
  ushort mId;
  signed char mType;
  uchar mPacking; // which of the four numbers it is
};
CHECK_SIZEOF(CVariableDesc, 0x8);

// Says which variable of which materials something is for: the hash of the materials' name is the upper half.
struct CVariableBindingKey {
  explicit CVariableBindingKey(ulong key);
  static CVariableBindingKey Generate(uint materialSetHash, CFourCC variable);
  uint GetMaterialSetHash() const;
  CFourCC GetDataDef() const;

  ulong mKey;
};
CHECK_SIZEOF(CVariableBindingKey, 0x8);

struct CVariableData {
  CVariableData(const CVariableBindingKey& key, float value);
  CVariableData(const CVariableBindingKey& key, int value);
  CVariableData(const CVariableBindingKey& key, const CVector3f& value);
  CVariableData(const CVariableBindingKey& key, const CVector4f& value);

  template < typename T >
  inline T& As() {
    return reinterpret_cast< T& >(mValue);
  }
  template < typename T >
  inline const T& As() const {
    return reinterpret_cast< const T& >(mValue);
  }

  CVariableBindingKey mKey;
  uint mValue[4]; // of whatever kind the variable is
};
CHECK_SIZEOF(CVariableData, 0x18);

// One material as a model has it: the data from its file, and the shaders.
class CMaterialInstanceResource {
public:
  CMaterialInstanceResource(CMaterialInstanceResource&& other);
  CMaterialInstanceResource(rstl::single_ptr< CMaterialInstanceData >&& data, CMaterialInstanceData_NoData&& noData,
                            TToken< NMaterialFormat::CMaterialResourceToken >&& material,
                            rstl::vector< CVariableDesc >&& variables, uint materialSetHash, TTraits traits,
                            ECullMode cullMode, EBlendMode blendMode);
  ~CMaterialInstanceResource();

  bool IsLoadedAndReady() const;
  const NMaterialFormat::CMaterialResourceToken& GetMaterialResource() const;
  const CObjectId& GetMaterialResourceId() const;
  const CVariableDesc* GetVariableDesc(const CVariableBindingKey& key) const;
  const CVariableDesc* GetVariableDesc(CFourCC name) const;
  // Data of its own for each variable that can be changed.
  rstl::single_ptr< CMaterialInstanceData > CloneExternalVariables() const;

  inline const CMaterialInstanceData* GetData() const { return mData.get(); }
  inline EBlendMode GetBlendMode() const { return mBlendMode; }
  inline bool HasCullMode() const { return mCullMode != 0xff; } // or the user decides
  inline ECullMode GetCullMode() const { return ECullMode(mCullMode); }
  inline TTraits GetTraits() const { return mTraits; }
  inline bool HasVariables() const { return mVariables.size() != 0; }
  inline uint GetMaterialSetHash() const { return mMaterialSetHash; }

private:
  rstl::single_ptr< CMaterialInstanceData > mData;
  mutable TCachedToken< NMaterialFormat::CMaterialResourceToken > mMaterial;
  TTraits mTraits;
  uchar mCullMode;
  mutable bool mReady;
  EBlendMode mBlendMode;
  CMaterialInstanceData_NoData mNoData;
  uint mMaterialSetHash;
  rstl::vector< CVariableDesc > mVariables;
};
CHECK_SIZEOF(CMaterialInstanceResource, 0x60);

// The variables to be changed, on their way to the graphics thread.
class CVariableDataTransfer {
public:
  void Add(const CVariableData& data);
  void Clear();
  void TransferTo(CVariableDataTransfer& other);
  inline rstl::vector< CVariableData >& Data() { return mData; } // the name is a guess

private:
  rstl::vector< CVariableData > mData;
};
CHECK_SIZEOF(CVariableDataTransfer, 0x10);

// False when the data has no such piece.
bool bind_variable(CMaterialInstanceData& data, const CVariableDesc& variable, const CVariableData& value);
bool bind_variable_float1(CMaterialInstanceData& data, const CVariableDesc& variable, float value);
bool bind_variable_float3(CMaterialInstanceData& data, const CVariableDesc& variable, const CVector3f& value);
bool bind_variable_float4(CMaterialInstanceData& data, const CVariableDesc& variable, const CVector4f& value);
bool bind_variable_int1(CMaterialInstanceData& data, const CVariableDesc& variable, int value);
bool bind_variable_int4(CMaterialInstanceData& data, const CVariableDesc& variable, const CVector4i& value);
uint generate_material_set_hash(const rstl::string& name);
const SFactoryDefinition& material_instance_factory_def();
} // namespace NMaterialInstance

// In files these are four letters each.
NMaterialInstance::ETrait cinput_stream_helper(const TType< NMaterialInstance::ETrait >& type, CInputStream& in);
void coutput_stream_helper(const NMaterialInstance::ETrait& trait, COutputStream& out);

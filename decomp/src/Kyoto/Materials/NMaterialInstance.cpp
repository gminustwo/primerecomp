#include "Kyoto/Materials/NMaterialInstance.hpp"

#include "Kyoto/CCRC32.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/NGraphicsMaterial.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/reserve_more.hpp"

namespace NMaterialInstance {

CVariableDesc::CVariableDesc(CInputStream& in)
: mName(in)
, mId(cinput_stream_helper(TType< EMaterialDataId >(), in))
, mType(in.ReadInt8())
, mPacking(in.ReadUint8()) {}

CVariableDesc::CVariableDesc(CFourCC name, EMaterialDataId id, NCustomMaterial::EDataType type,
                             uchar packing)
: mName(name), mId(id), mType(type), mPacking(packing) {}

void CVariableDesc::PutTo(COutputStream& out) const {
  mName.PutTo(out);
  coutput_stream_helper(GetId(), out);
  out.WriteUint8(mType);
  out.WriteUint8(mPacking);
}

uchar CVariableDesc::GetDefaultPackingRule() { return 0xff; }

uchar CVariableDesc::GetPackingRuleForChannelWrite(uchar channel) { return channel; }

CMaterialInstanceResource::CMaterialInstanceResource(CMaterialInstanceResource&& other) = default;

CMaterialInstanceResource::CMaterialInstanceResource(
    rstl::single_ptr< CMaterialInstanceData >&& data, CMaterialInstanceData_NoData&& noData,
    TToken< NMaterialFormat::CMaterialResourceToken >&& material,
    rstl::vector< CVariableDesc >&& variables, uint materialSetHash, TTraits traits,
    ECullMode cullMode, EBlendMode blendMode)
: mData(rstl::move(data))
, mMaterial(material)
, mTraits(traits)
, mCullMode(cullMode)
, mReady(false)
, mBlendMode(blendMode)
, mNoData(rstl::move(noData))
, mMaterialSetHash(materialSetHash)
, mVariables(rstl::move(variables)) {
  mMaterial.Lock();
}

CMaterialInstanceResource::~CMaterialInstanceResource() {}

bool CMaterialInstanceResource::IsLoadedAndReady() const {
  if (!mReady) {
    if (!mData->IsReady() || !mMaterial.TryToCache()) {
      return false;
    }
    mReady = true;
  }
  return true;
}

const NMaterialFormat::CMaterialResourceToken&
CMaterialInstanceResource::GetMaterialResource() const {
  return *mMaterial.GetLast();
}

const CObjectId& CMaterialInstanceResource::GetMaterialResourceId() const {
  return mMaterial.HasReference() ? mMaterial.GetObjectTag().GetId() : CObjectId::Invalid();
}

const CVariableDesc*
CMaterialInstanceResource::GetVariableDesc(const CVariableBindingKey& key) const {
  if (key.GetMaterialSetHash() != mMaterialSetHash) {
    return nullptr;
  }
  return GetVariableDesc(key.GetDataDef());
}

uint CVariableBindingKey::GetMaterialSetHash() const { return uint(mKey >> 32); }

const CVariableDesc* CMaterialInstanceResource::GetVariableDesc(CFourCC name) const {
  for (const CVariableDesc& variable : mVariables) {
    if (variable.GetName() == name) {
      return &variable;
    }
  }
  return nullptr;
}

CFourCC CVariableBindingKey::GetDataDef() const { return CFourCC(__builtin_bswap32(uint(mKey))); }

rstl::single_ptr< CMaterialInstanceData > CMaterialInstanceResource::CloneExternalVariables() const {
  rstl::single_ptr< CMaterialInstanceData > clone;
  TMaterialDataMask ids;
  int count = 0;
  for (const CVariableDesc& variable : mVariables) {
    if (!ids.Has(variable.GetId())) {
      ids.Set(variable.GetId());
      ++count;
    }
  }
  if (count == 0) {
    return clone;
  }

  const CMaterialInstanceData& data = *mData;
  const NMaterialFormat::CMaterialResourceToken& resource = GetMaterialResource();
  CMaterialInstanceDataBuilder builder;
  TMaterialDataMask done;
  for (const CVariableDesc& variable : mVariables) {
    const EMaterialDataId id = variable.GetId();
    if (done.Has(id)) {
      continue;
    }
    done.Set(id);
    switch (variable.GetType()) {
    case NCustomMaterial::kDT_Float1:
    case NCustomMaterial::kDT_Float4:
    case NCustomMaterial::kDT_Color:
    case NCustomMaterial::kDT_Float3:
      if (const CColor4f* const color = data.GetColor(id)) {
        builder.AddColor(id, *color);
      }
      break;
    case NCustomMaterial::kDT_Int1:
    case NCustomMaterial::kDT_Int4:
      if (const CVector4i* const numbers = data.GetInt4(id)) {
        builder.AddInt4(id, *numbers);
      }
      break;
    default:
      break;
    }
  }
  clone = builder.Finalize(resource.GetIdentifier().GetMaterialId(), data.GetFlags());
  return clone;
}

CVariableBindingKey CVariableBindingKey::Generate(uint materialSetHash, CFourCC variable) {
  return CVariableBindingKey(ulong(materialSetHash) << 32 | __builtin_bswap32(variable.GetValue()));
}

CVariableBindingKey::CVariableBindingKey(ulong key) : mKey(key) {}

CVariableData::CVariableData(const CVariableBindingKey& key, float value) : mKey(key), mValue() {
  As< float >() = value;
}

CVariableData::CVariableData(const CVariableBindingKey& key, int value) : mKey(key), mValue() {
  As< int >() = value;
}

CVariableData::CVariableData(const CVariableBindingKey& key, const CVector3f& value)
: mKey(key), mValue() {
  As< CVector3f >() = value;
}

CVariableData::CVariableData(const CVariableBindingKey& key, const CVector4f& value) : mKey(key) {
  As< CVector4f >() = value;
}

void CVariableDataTransfer::Add(const CVariableData& data) {
  rstl::reserve_more(mData, 1);
  mData.push_back(data);
}

void CVariableDataTransfer::Clear() { mData.clear(); }

void CVariableDataTransfer::TransferTo(CVariableDataTransfer& other) {
  other.mData.insert_into(other.mData.end(), ulong(mData.end() - mData.begin()), mData.begin());
  mData.clear();
}

bool bind_variable(CMaterialInstanceData& data, const CVariableDesc& variable,
                   const CVariableData& value) {
  switch (variable.GetType()) {
  case NCustomMaterial::kDT_Float1:
    return bind_variable_float1(data, variable, value.As< float >());
  case NCustomMaterial::kDT_Int1:
    return bind_variable_int1(data, variable, value.As< int >());
  case NCustomMaterial::kDT_Float4:
  case NCustomMaterial::kDT_Color:
    return bind_variable_float4(data, variable, value.As< CVector4f >());
  case NCustomMaterial::kDT_Int4:
    return bind_variable_int4(data, variable, value.As< CVector4i >());
  case NCustomMaterial::kDT_Float3:
    return bind_variable_float3(data, variable, value.As< CVector3f >());
  default:
    return false;
  }
}

bool bind_variable_float1(CMaterialInstanceData& data, const CVariableDesc& variable, float value) {
  CColor4f* const color = data.Color(variable.GetId());
  if (color == nullptr) {
    return false;
  }
  reinterpret_cast< float* >(color)[variable.GetPacking()] = value;
  return true;
}

bool bind_variable_float3(CMaterialInstanceData& data, const CVariableDesc& variable,
                          const CVector3f& value) {
  CColor4f* const color = data.Color(variable.GetId());
  if (color == nullptr) {
    return false;
  }
  float* const out = reinterpret_cast< float* >(color) + variable.GetPacking();
  out[0] = value.GetX();
  out[1] = value.GetY();
  out[2] = value.GetZ();
  return true;
}

bool bind_variable_float4(CMaterialInstanceData& data, const CVariableDesc& variable,
                          const CVector4f& value) {
  CColor4f* const color = data.Color(variable.GetId());
  if (color == nullptr) {
    return false;
  }
  *color = CColor4f::FromVector4f(value);
  return true;
}

bool bind_variable_int1(CMaterialInstanceData& data, const CVariableDesc& variable, int value) {
  CVector4i* const numbers = data.Int4(variable.GetId());
  if (numbers == nullptr) {
    return false;
  }
  reinterpret_cast< int* >(numbers)[variable.GetPacking()] = value;
  return true;
}

bool bind_variable_int4(CMaterialInstanceData& data, const CVariableDesc& variable,
                        const CVector4i& value) {
  CVector4i* const numbers = data.Int4(variable.GetId());
  if (numbers == nullptr) {
    return false;
  }
  *numbers = value;
  return true;
}

const SFactoryDefinition& material_instance_factory_def() {
  return NMaterialInstanceFormat::material_instance_factory_def();
}

uint generate_material_set_hash(const rstl::string& name) {
  return CCRC32::CalculateOnString(name.data(), uint(name.size()));
}

} // namespace NMaterialInstance

// The names are guesses.
struct STraitCode {
  NMaterialInstance::ETrait mTrait;
  CFourCC mCode;
};
static constexpr STraitCode skTraitCodes[] = {
    {NMaterialInstance::kT_0, CFourCC('R', 'F', 'B', 'P')}, {NMaterialInstance::kT_1, CFourCC('R', 'F', 'B', 'C')},
    {NMaterialInstance::kT_2, CFourCC('R', 'F', 'B', 'D')}, {NMaterialInstance::kT_3, CFourCC('R', 'F', 'D', 'S')},
    {NMaterialInstance::kT_AllowsLighting, CFourCC('R', 'L', 'T', 'G')}, {NMaterialInstance::kT_5, CFourCC('B', 'K', 'L', 'T')},
};

NMaterialInstance::ETrait cinput_stream_helper(const TType< NMaterialInstance::ETrait >&, CInputStream& in) {
  const CFourCC code(in);
  for (const STraitCode& entry : skTraitCodes) {
    if (code == entry.mCode) {
      return entry.mTrait;
    }
  }
  return NMaterialInstance::kT_Invalid;
}

// One that isn't known becomes the first.
void coutput_stream_helper(const NMaterialInstance::ETrait& trait, COutputStream& out) {
  const STraitCode* found = &skTraitCodes[0];
  for (const STraitCode& entry : skTraitCodes) {
    if (entry.mTrait == trait) {
      found = &entry;
      break;
    }
  }
  found->mCode.PutTo(out);
}

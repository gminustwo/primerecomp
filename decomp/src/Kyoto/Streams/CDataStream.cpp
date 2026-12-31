#include "Kyoto/Streams/CDataStream.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Basics/CFilePath.hpp"
#include "Kyoto/CNamedId.hpp"
#include "Kyoto/DataBag/CDataBagManagerRef.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CCoordsD.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CQuaternionD.hpp"
#include "Kyoto/Math/CTransform4d.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3d.hpp"
#include "Kyoto/Math/CVector3f.hpp"

CDataStream::CDataStream(const rstl::ncrc_ptr< uchar >& data, long size)
: mData(data.get())
, mSize(size)
, mPosition(0)
, mCapacity(size)
, mOwnedData(data)
, mContexts(nullptr) {}

CDataStream::CDataStream(const uchar* data, long size)
: mData(data), mSize(size), mPosition(0), mCapacity(size), mContexts(nullptr) {}

CDataStream::~CDataStream() {}

void CDataStream::ResetData(const uchar* data, long size) {
  mData = data;
  mSize = size;
  mPosition = 0;
  mCapacity = size;
}

void CDataStream::Resize(long size) {
  if (mCapacity < size) {
    mOwnedData = rstl::ncrc_ptr< uchar >(static_cast< uchar* >(CMemory::Alloc(
        size, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8")));
    mData = mOwnedData.get();
    mCapacity = size;
  }
  mSize = size;
}

bool CDataStream::ReadBool() { return Get< bool >(); }
uchar CDataStream::ReadUInt8() { return Get< uchar >(); }
int CDataStream::ReadInt32() { return Get< int >(); }
long CDataStream::ReadInt64() { return Get< long >(); }
short CDataStream::ReadInt16() { return Get< short >(); }
ushort CDataStream::ReadUInt16() { return Get< ushort >(); }
uint CDataStream::ReadUint32() { return Get< uint >(); }
uint CDataStream::ReadUInt32() { return Get< uint >(); }
ulong CDataStream::ReadUInt64() { return Get< ulong >(); }
float CDataStream::ReadReal32() { return Get< float >(); }
double CDataStream::ReadReal64() { return Get< double >(); }
CVector2f CDataStream::ReadVector2f() { return GetObject< CVector2f >(); }
CVector3f CDataStream::ReadVector3f() { return GetObject< CVector3f >(); }
CVector3d CDataStream::ReadVector3d() { return GetObject< CVector3d >(); }
CQuaternion CDataStream::ReadQuaternion() { return GetObject< CQuaternion >(); }
CQuaternionD CDataStream::ReadQuaternionD() { return GetObject< CQuaternionD >(); }
CTransform4f CDataStream::ReadTransform4f() { return GetObject< CTransform4f >(); }
CTransform4d CDataStream::ReadTransform4d() { return GetObject< CTransform4d >(); }
CCoords CDataStream::ReadCoords() { return GetObject< CCoords >(); }

CCoordsD CDataStream::ReadCoordsD() { return GetObject< CCoordsD >(); }
CCoordsNoScale CDataStream::ReadCoordsNoScale() { return GetObject< CCoordsNoScale >(); }

rstl::string CDataStream::ReadString() {
  const int length = ReadInt32();
  const char* text = reinterpret_cast< const char* >(mData + mPosition);
  mPosition += length;
  return rstl::string(rstl::string::explicit_literal_t(), text, length).substr(0ul, rstl::string::npos);
}

CFilePath CDataStream::ReadFilePath() {
  const int length = ReadInt32();
  const char* text = reinterpret_cast< const char* >(mData + mPosition);
  mPosition += length;
  return CFilePath(text, CFilePath::kPF_None);
}

CGuid CDataStream::ReadGuid() { return Get< CGuid >(); }

CNamedId CDataStream::ReadNamedId() {
  const CGuid id = ReadGuid();
  return CNamedId(id, CStringHashedCase(ReadString()));
}

CDataStream::STag CDataStream::ReadTag() {
  const uint type = ReadUint32();
  const STag tag = {type, CObjectId(ReadGuid())};
  return tag;
}

CFourCC CDataStream::ReadStringFourCC() { return CFourCC(ReadString()); }

void CDataStream::Read(void* out, int size) {
  __builtin_memcpy(out, mData + mPosition, size);
  mPosition += size;
}

rstl::optional_object< CGuid > CDataStream::ReadGuidOptional() {
  if (ReadBool()) {
    return ReadGuid();
  }
  return rstl::optional_object< CGuid >();
}

int CDataStream::GetPosition32() const { return int(mPosition); }

void CDataStream::SetPosition(long position) { mPosition = position; }

void CDataStream::PushContext(CDataStreamContext* context) {
  if (mContexts != nullptr) {
    context->SetNext(mContexts);
  }
  mContexts = context;
}

void CDataStream::PopContext(const CGuid& id) {
  if (mContexts != nullptr) {
    mContexts = mContexts->PopContext(id);
  }
}

CDataStreamContext* CDataStreamContext::PopContext(const CGuid& id) {
  for (CDataStreamContext* it = this; it != nullptr; it = it->mNext) {
    if (it->mId == id) {
      if (it == this) {
        return mNext;
      }
      it->mNext = mNext;
      break;
    }
  }
  return this;
}

CDataStreamContext* CDataStream::GetContextById(const CGuid& id) {
  for (CDataStreamContext* it = mContexts; it != nullptr; it = it->GetNext()) {
    if (it->GetId() == id) {
      return it;
    }
  }
  return nullptr;
}

CDataStreamContext::CDataStreamContext(const CGuid& id, CDataStream& stream)
: mId(id), mStream(stream), mNext(nullptr) {
  stream.PushContext(this);
}

CDataStreamContext::~CDataStreamContext() { mStream.PopContext(mId); }

CDataBagManager* CDataStream::ResolveManagerPtr() const {
  if (!mManager.get()) {
    mManager.reset(NEW CDataBagManagerRef);
  }
  return mManager->Get();
}

const CDataClass* CDataStream::ReadClass() {
  const CGuid id = ReadGuid();
  const CStringHashedCase name(ReadString()); // isn't used
  return ResolveManagerPtr()->GetClassPtrById(id);
}

const CDataDescr* CDataStream::ReadDescr() {
  const CGuid id = ReadGuid();
  const CStringHashedCase name(ReadString()); // isn't used
  return ResolveManagerPtr()->GetDescriptionPtrById(id);
}

const CGroupDataDescr* CDataStream::ReadGroupDescr() {
  const CGuid id = ReadGuid();
  const CStringHashedCase name(ReadString()); // isn't used
  return ResolveManagerPtr()->GetGroupDescriptionPtrById(id);
}

CDataBag* CDataStream::ReadDataBag(const CStringHashedCase* name) {
  return ReadDescr()->LoadInstance(name, *this);
}

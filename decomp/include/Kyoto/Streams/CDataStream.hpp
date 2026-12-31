#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CCoords;
class CCoordsD;
class CCoordsNoScale;
class CDataBag;
class CDataBagManager;
class CDataBagManagerRef;
class CDataClass;
class CDataDescr;
class CDataStream;
class CFilePath;
class CGroupDataDescr;
class CNamedId;
class CQuaternion;
class CQuaternionD;
class CStringHashedCase;
class CTransform4d;
class CTransform4f;
class CVector2f;
class CVector3d;
class CVector3f;

// Something that the readers of a CDataStream need to know, found by its name. The newest one is first.
class CDataStreamContext {
public:
  CDataStreamContext(const CGuid& id, CDataStream& stream);
  virtual ~CDataStreamContext();

  // The list without that one, as it starts then. The first one takes its place.
  CDataStreamContext* PopContext(const CGuid& id);

  inline const CGuid& GetId() const { return mId; }
  inline CDataStreamContext* GetNext() const { return mNext; }
  inline void SetNext(CDataStreamContext* next) { mNext = next; }

private:
  CGuid mId;
  CDataStream& mStream;
  CDataStreamContext* mNext;
};
CHECK_SIZEOF(CDataStreamContext, 0x28);

// Data in memory that is read from front to back, always in the machine's own byte order.
class CDataStream {
public:
  // An asset's type and name. This struct's name is a guess.
  struct STag {
    uint mType;
    CObjectId mId;
  };

  CDataStream(const rstl::ncrc_ptr< uchar >& data, long size);
  CDataStream(const uchar* data, long size);
  ~CDataStream();

  void ResetData(const uchar* data, long size);
  void Resize(long size);

  bool ReadBool();
  uchar ReadUInt8();
  int ReadInt32();
  long ReadInt64();
  short ReadInt16();
  ushort ReadUInt16();
  uint ReadUint32();
  uint ReadUInt32();
  ulong ReadUInt64();
  float ReadReal32();
  double ReadReal64();
  CVector2f ReadVector2f();
  CVector3f ReadVector3f();
  CVector3d ReadVector3d();
  CQuaternion ReadQuaternion();
  CQuaternionD ReadQuaternionD();
  CTransform4f ReadTransform4f();
  CTransform4d ReadTransform4d();
  CCoords ReadCoords();
  CCoordsD ReadCoordsD();
  CCoordsNoScale ReadCoordsNoScale();
  rstl::string ReadString();
  CFilePath ReadFilePath();
  CGuid ReadGuid();
  CNamedId ReadNamedId();
  STag ReadTag();
  CFourCC ReadStringFourCC();
  void Read(void* out, int size);
  rstl::optional_object< CGuid > ReadGuidOptional();

  // Of the data bags; null: no such one.
  const CDataClass* ReadClass();
  const CDataDescr* ReadDescr();
  const CGroupDataDescr* ReadGroupDescr();
  CDataBag* ReadDataBag(const CStringHashedCase* name);
  CDataBagManager* ResolveManagerPtr() const;

  int GetPosition32() const;
  void SetPosition(long position);

  void PushContext(CDataStreamContext* context);
  void PopContext(const CGuid& id);
  CDataStreamContext* GetContextById(const CGuid& id); // null: none

  inline const uchar* GetData() const { return mData; }
  inline long GetSize() const { return mSize; }
  inline long GetPosition() const { return mPosition; }
  inline long GetCapacity() const { return mCapacity; }
  inline CDataStreamContext* GetContexts() const { return mContexts; }

private:
  template < typename T >
  inline T Get() {
    const T value = *reinterpret_cast< const T* >(mData + mPosition);
    mPosition += sizeof(T);
    return value;
  }
  template < typename T >
  inline const T& GetObject() {
    const T& value = *reinterpret_cast< const T* >(mData + mPosition);
    mPosition += sizeof(T);
    return value;
  }

  const uchar* mData;
  long mSize;
  long mPosition;
  long mCapacity;
  rstl::ncrc_ptr< uchar > mOwnedData;
  CDataStreamContext* mContexts;
  mutable rstl::single_ptr< CDataBagManagerRef > mManager;
};
CHECK_SIZEOF(CDataStream, 0x40);

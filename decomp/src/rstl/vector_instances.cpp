#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector3i.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/string.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"

// The game has these wherever they were first used.
namespace rstl {

typedef shared_owned_memory_allocator< rmemory_allocator > TShared;
template < int Category >
using TTracked = tracked_allocator< IAllocator::ECategory(Category), IAllocator::EHint(0), 8ul >;

template < typename T, typename Alloc = rmemory_allocator >
using TAt = typename vector< T, Alloc >::iterator;
template < typename T, typename Alloc = rmemory_allocator >
using TConstIt = typename vector< T, Alloc >::const_iterator;
template < typename T, int N >
using TGrowable = growable_reserved_vector< T, N, rmemory_allocator >;

#define MPR_ASSIGN(T, Alloc) template vector< T, Alloc >& vector< T, Alloc >::operator=(const vector< T, Alloc >&);
#define MPR_RESERVE(T, Alloc) template void vector< T, Alloc >::reserve(ulong);
#define MPR_READ(T, Alloc, All) template void vector< T, Alloc >::push_back(CInputStream&, All);
#define MPR_PUSH(T, Alloc) template void vector< T, Alloc >::push_back(T&&);
#define MPR_REPEAT(T, Param) template void vector< T >::assign(ulong, Param);
#define MPR_EMPLACE(T) template TAt< T > vector< T >::emplace< T >(TAt< T >, T&&);
#define MPR_INSERT(T, Alloc, ...)                                                                  \
  template void vector< T, Alloc >::insert_into< __VA_ARGS__ >(TAt< T, Alloc >, ulong, __VA_ARGS__);
#define MPR_NUMBER(T)                                                                              \
  MPR_REPEAT(T, T) MPR_EMPLACE(T) MPR_INSERT(T, rmemory_allocator, const_counting_iterator< T >)
#define MPR_OBJECT(T)                                                                              \
  MPR_REPEAT(T, const T&) MPR_EMPLACE(T)                                                           \
  MPR_INSERT(T, rmemory_allocator, const_counting_iterator< T >)

MPR_NUMBER(bool)
MPR_NUMBER(int)
MPR_NUMBER(uint)
MPR_NUMBER(float)
MPR_ASSIGN(short, rmemory_allocator)
MPR_ASSIGN(uint, rmemory_allocator)
MPR_ASSIGN(float, rmemory_allocator)
MPR_READ(bool, rmemory_allocator, true_type)
MPR_READ(uchar, rmemory_allocator, true_type)
MPR_READ(ushort, rmemory_allocator, false_type)
MPR_READ(int, rmemory_allocator, false_type)
MPR_READ(uint, rmemory_allocator, false_type)
MPR_READ(ulong, rmemory_allocator, false_type)
MPR_READ(float, rmemory_allocator, false_type)
MPR_INSERT(ulong, rmemory_allocator, const_counting_iterator< ulong >)
MPR_INSERT(uint, rmemory_allocator, TConstIt< uint >)
MPR_INSERT(uint, rmemory_allocator, const_pointer_iterator< uint, TGrowable< uint, 16 >, rmemory_allocator >)

MPR_OBJECT(CObjectId)
MPR_READ(CObjectId, rmemory_allocator, false_type)
MPR_INSERT(CObjectId, rmemory_allocator, TConstIt< CObjectId >)
MPR_INSERT(CObjectId, rmemory_allocator, TAt< CObjectId >)
MPR_RESERVE(CGuid, rmemory_allocator)
MPR_READ(CGuid, rmemory_allocator, false_type)
MPR_EMPLACE(CGuid)
MPR_INSERT(CGuid, rmemory_allocator, const_counting_iterator< CGuid >)
MPR_INSERT(CGuid, rmemory_allocator, TConstIt< CGuid >)
MPR_INSERT(CGuid, rmemory_allocator, const_pointer_iterator< CGuid, TGrowable< CGuid, 24 >, rmemory_allocator >)

MPR_OBJECT(TUniqueId)
MPR_ASSIGN(TUniqueId, rmemory_allocator)
template void vector< TUniqueId >::assign(TAt< TUniqueId >, TAt< TUniqueId >);
MPR_INSERT(TUniqueId, rmemory_allocator, TAt< TUniqueId >)
MPR_INSERT(TUniqueId, rmemory_allocator, TConstIt< TUniqueId, TShared >)
MPR_INSERT(TUniqueId, rmemory_allocator, pointer_iterator< TUniqueId, TGrowable< TUniqueId, 32 >, rmemory_allocator >)
MPR_INSERT(TUniqueId, rmemory_allocator, const_pointer_iterator< TUniqueId, TGrowable< TUniqueId, 32 >, rmemory_allocator >)
MPR_INSERT(TUniqueId, rmemory_allocator, const_pointer_iterator< TUniqueId, TGrowable< TUniqueId, 128 >, rmemory_allocator >)
MPR_INSERT(TAreaId, rmemory_allocator, const_counting_iterator< TAreaId >)

MPR_REPEAT(CVector2f, const CVector2f&)
MPR_READ(CVector2f, rmemory_allocator, false_type)
MPR_ASSIGN(CVector3f, rmemory_allocator)
MPR_READ(CVector3f, rmemory_allocator, false_type)
MPR_INSERT(CVector3f, rmemory_allocator, const_pointer_iterator< CVector3f, TGrowable< CVector3f, 64 >, rmemory_allocator >)
MPR_READ(CVector3i, rmemory_allocator, false_type)
template void vector< CVector3i >::PutTo(COutputStream&) const;
MPR_READ(CAABox, rmemory_allocator, false_type)
MPR_INSERT(CTransform4f, rmemory_allocator, const_pointer_iterator< CTransform4f, TGrowable< CTransform4f, 16 >, rmemory_allocator >)
MPR_ASSIGN(CCollisionMaterial, rmemory_allocator)
MPR_REPEAT(CCollisionMaterial, const CCollisionMaterial&)
MPR_READ(CCollisionMaterial, rmemory_allocator, false_type)

MPR_RESERVE(string, rmemory_allocator)
MPR_READ(string, rmemory_allocator, false_type)
MPR_INSERT(string, rmemory_allocator, const_counting_iterator< string >)
MPR_RESERVE(u16string, rmemory_allocator)
MPR_ASSIGN(u16string, rmemory_allocator)

// with the first block from an arena
MPR_ASSIGN(bool, TShared)
MPR_ASSIGN(uchar, TShared)
MPR_ASSIGN(int, TShared)
MPR_ASSIGN(uint, TShared)
MPR_ASSIGN(float, TShared)
MPR_ASSIGN(CObjectId, TShared)
MPR_ASSIGN(CGuid, TShared)
MPR_ASSIGN(CVector3f, TShared)
MPR_PUSH(int, TShared)
MPR_PUSH(uint, TShared)
MPR_PUSH(CObjectId, TShared)
MPR_PUSH(CMayaSplineKnot, TShared)
MPR_READ(bool, TShared, true_type)
MPR_READ(uint, TShared, false_type)
MPR_READ(CMayaSplineKnot, TShared, false_type)
MPR_RESERVE(string, TShared)
template vector< uint, TShared >::vector(const vector< uint, TShared >&);
template vector< CMayaSplineKnot, TShared >::vector(const vector< CMayaSplineKnot, TShared >&);

// counted by category in other builds
MPR_READ(uchar, TTracked< 36 >, true_type)
MPR_READ(ushort, TTracked< 36 >, false_type)
MPR_READ(uint, TTracked< 36 >, false_type)
MPR_INSERT(ulong, TTracked< 7 >, const_counting_iterator< ulong >)
MPR_READ(int, TTracked< 15 >, false_type)
MPR_READ(float, TTracked< 15 >, false_type)
MPR_READ(CVector3f, TTracked< 15 >, false_type)
MPR_READ(uchar, TTracked< 34 >, true_type)
MPR_READ(uint, TTracked< 34 >, false_type)
MPR_READ(CObjectId, TTracked< 34 >, false_type)
MPR_ASSIGN(uchar, TTracked< 34 >)
MPR_ASSIGN(uint, TTracked< 34 >)
MPR_ASSIGN(uchar, TTracked< 37 >)
MPR_INSERT(uint, TTracked< 34 >, TConstIt< uint, TTracked< 34 > >)
MPR_INSERT(uint, TTracked< 34 >, const_counting_iterator< uint >)

} // namespace rstl

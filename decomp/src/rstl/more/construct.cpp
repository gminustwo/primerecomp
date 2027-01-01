// The game has these wherever they were first used.
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CVisorFlareMP1.hpp"
#include "MetroidPrime/Enemies/CDroneMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "rstl/construct.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"

template void rstl::construct<CDroneMP1, CPatternedMP1::EFlavorType, CEntityInfoMP1, CTransform4f const&, CModelDataMP1 const&, CPatternedInfoMP1, CActorParametersMP1 const&, CPatternedMP1::EMovementType, CPatternedMP1::EColliderType, CBodyStateInfoMP1::EBodyType, CDamageInfoMP1, CObjectId const&, CDamageInfoMP1, float const&, CObjectId const&, rstl::vector<CVisorFlareMP1::CFlareDefMP1, rstl::rmemory_allocator>&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, CObjectId const&, float const&, float const&, float const&, float const&, CObjectId const&, bool const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, rstl::single_ptr<CParticleGen, rstl::single_ptr_details::default_traits> >(CDroneMP1*, CPatternedMP1::EFlavorType&&, CEntityInfoMP1&&, CTransform4f const&, CModelDataMP1 const&, CPatternedInfoMP1&&, CActorParametersMP1 const&, CPatternedMP1::EMovementType&&, CPatternedMP1::EColliderType&&, CBodyStateInfoMP1::EBodyType&&, CDamageInfoMP1&&, CObjectId const&, CDamageInfoMP1&&, float const&, CObjectId const&, rstl::vector<CVisorFlareMP1::CFlareDefMP1, rstl::rmemory_allocator>&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, CObjectId const&, float const&, float const&, float const&, float const&, CObjectId const&, bool const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, rstl::single_ptr<CParticleGen, rstl::single_ptr_details::default_traits>&&);

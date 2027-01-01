#include "MetroidPrime/Typedefs/PickupSelector/CPickupSelector_Generic.hpp"

#include "Kyoto/CDataEnumObject.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"

CPickupSelector_Generic::CPickupSelector_Generic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPickupSelector(properties) {}

CPickupSelector_Generic::~CPickupSelector_Generic() {}

TYPEDEF_CLASS_SOURCE(PickupSelector_Generic, 0x5108ccd0)
TYPEDEF_CLASS_BUILDS(PickupSelector_Generic, PickupSelector)

void CPickupSelector_Generic::Initialize(CStateManager& mgr, const CEntityGOC& entity) {
  const rstl::optional_object< TLockedToken< CDataEnumObject > > type =
      CDataEnumObject::GetFromStore(GetData().mPickups.GetType(), entity.GetAreaAssetId());
  if (!type.valid()) {
    return;
  }
  rstl::vector< CDataEnumValue > values;
  (*type)->GetAllValues(values);
  for (const CDataEnumValue& value : values) {
    if (GetData().mPickups.IsBitSet(value)) {
      mPickups.reserve_by_double_for_push_back_if_overflowed();
      mPickups.push_back(value);
    }
  }
}

const CDataEnumValue& CPickupSelector_Generic::SelectPickup(CStateManager& mgr, CEntityGOC& entity) {
  const int count = mPickups.size();
  if (count < 1) {
    return CDataEnumValue::Invalid();
  }
  return mPickups[entity.GetArea()->Random().RangeI(0, count - 1)];
}

void CPickupSelector_Generic::OnPickupSpawned(CStateManager& mgr, CEntityGOC& entity, const CDataEnumValue& pickup) {}

void CPickupSelector_Generic::OnPickupDespawned(CStateManager& mgr, CEntityGOC& entity, const CDataEnumValue& pickup) {}

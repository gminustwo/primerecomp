#include "MetroidPrime/NCreatureUtils.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"

// Every kind of attack as the editor and as the animations know it.
struct SAttackType {
  CDataEnumValue mValue;
  NCreaturePasDefs::EAttackType mType;
};

static const SAttackType skAttackTypes[] = {
    {CDataEnumValue(0xe31ae0ec), NCreaturePasDefs::EAttackType(1)},
    {CDataEnumValue(0x9d899e7a), NCreaturePasDefs::EAttackType(2)},
    {CDataEnumValue(0x4695d7f9), NCreaturePasDefs::EAttackType(3)},
    {CDataEnumValue(0x63894a71), NCreaturePasDefs::EAttackType(4)},
    {CDataEnumValue(0x5afe07dd), NCreaturePasDefs::EAttackType(5)},
    {CDataEnumValue(0x3991820b), NCreaturePasDefs::EAttackType(6)},
    {CDataEnumValue(0xaee18cfe), NCreaturePasDefs::EAttackType(7)},
    {CDataEnumValue(0x894788c6), NCreaturePasDefs::EAttackType(8)},
    {CDataEnumValue(0xfd1d18fc), NCreaturePasDefs::EAttackType(25)},
    {CDataEnumValue(0x85874bc3), NCreaturePasDefs::EAttackType(26)},
    {CDataEnumValue(0xba387781), NCreaturePasDefs::EAttackType(27)},
    {CDataEnumValue(0xd9faa7b2), NCreaturePasDefs::EAttackType(9)},
    {CDataEnumValue(0xd5a1486e), NCreaturePasDefs::EAttackType(13)},
    {CDataEnumValue(0xc30124d0), NCreaturePasDefs::EAttackType(14)},
    {CDataEnumValue(0xa5ee2dc3), NCreaturePasDefs::EAttackType(15)},
    {CDataEnumValue(0x28ff7b14), NCreaturePasDefs::EAttackType(16)},
    {CDataEnumValue(0x29814d00), NCreaturePasDefs::EAttackType(17)},
    {CDataEnumValue(0x15d24e96), NCreaturePasDefs::EAttackType(18)},
    {CDataEnumValue(0xc4e8474c), NCreaturePasDefs::EAttackType(19)},
    {CDataEnumValue(0x615a6ec1), NCreaturePasDefs::EAttackType(20)},
    {CDataEnumValue(0x4a1fde47), NCreaturePasDefs::EAttackType(24)},
    {CDataEnumValue(0x4c6b9406), NCreaturePasDefs::EAttackType(21)},
    {CDataEnumValue(0x80395cee), NCreaturePasDefs::EAttackType(22)},
    {CDataEnumValue(0x89fc43b2), NCreaturePasDefs::EAttackType(23)},
    {CDataEnumValue(0xf8c316a7), NCreaturePasDefs::EAttackType(10)},
    {CDataEnumValue(0x41abd89e), NCreaturePasDefs::EAttackType(11)},
    {CDataEnumValue(0xd66dd800), NCreaturePasDefs::EAttackType(12)},
    {CDataEnumValue(0x9f84668c), NCreaturePasDefs::EAttackType(28)},
    {CDataEnumValue(0x9ed6a7d7), NCreaturePasDefs::EAttackType(29)},
    {CDataEnumValue(0x92f4acbc), NCreaturePasDefs::EAttackType(30)},
};

void NCreatureUtils::QueueScriptMsgsAndNotify(NScriptMsg::EScriptEvent event, CStateManager& mgr,
                                              CGameObjectComponent& component) {
  component.QueueScriptMsgs(event, mgr);
  const TUniqueId id = component.EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureBase));
  if (id != kInvalidUniqueId) {
    if (CCreatureBaseGOC* const creature = static_cast< CCreatureBaseGOC* >(mgr.ObjectManager().ComponentById(id))) {
      creature->NotifyScriptEvent(event, mgr);
    }
  }
}

NCreaturePasDefs::EAttackType NCreatureUtils::attack_type_pasdef_enum_from_data_enum(const CDataEnumValue& value) {
  for (const SAttackType& attack : skAttackTypes) {
    if (attack.mValue == value) {
      return attack.mType;
    }
  }
  return NCreaturePasDefs::EAttackType(-1);
}

const CDataEnumValue& NCreatureUtils::attack_type_data_enum_from_pasdef_enum(NCreaturePasDefs::EAttackType type) {
  for (const SAttackType& attack : skAttackTypes) {
    if (attack.mType == type) {
      return attack.mValue;
    }
  }
  return CDataEnumValue::Invalid();
}

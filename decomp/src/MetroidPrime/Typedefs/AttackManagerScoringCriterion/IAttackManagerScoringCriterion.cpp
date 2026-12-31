#include "MetroidPrime/Typedefs/AttackManagerScoringCriterion/IAttackManagerScoringCriterion.hpp"

IAttackManagerScoringCriterion::IAttackManagerScoringCriterion(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IAttackManagerScoringCriterion::~IAttackManagerScoringCriterion() {}

TYPEDEF_INTERFACE_SOURCE(AttackManagerScoringCriterion)

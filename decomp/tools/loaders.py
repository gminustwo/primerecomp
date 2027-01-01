"""The functions a level's file makes components with (Load…GOC): what tools/goc.py writes for them.

All of them construct their component with NScriptLoader::ConstructComponent; many first look at the properties and make
none, mostly when the model, sound or animation set the component is there for isn't in the game. TESTS has what they look
at: the statements before, and the condition for making none. `from` is the component's properties."""
import re

import capstone

from check import game

NONE, CHARACTER = "'----'", "'CHPR'"
TYPE = 'gpResourceFactory->GetTypeById({})'.format
PATTERNED = ['const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);']
ANIMATED = ['const CAnimationParametersMP1 anim = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(from.mAnimSet);']
PATTERNED_FILE, ANIMATED_FILE = 'patterned.GetAnimationParameters().GetACSFile()', 'anim.GetACSFile()'
NO_CHARACTER = f'{PATTERNED_FILE} == CObjectId::Invalid()'
INVALID = '{} == CObjectId::Invalid()'.format

TESTS = {
    'CActorKeyframeMP1GOC': ([], 'from.mAnimation.empty()'),
    'CActorMP1GOC': (['const CObjectId model = from.mModel;', f'const uint modelType = {TYPE("model")};'] + ANIMATED + [
        f'const uint animType = {TYPE(ANIMATED_FILE)};',
        'const bool noExtent = close_enough(NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(from.mCollisionExtent), CVector3f::skZeroVector, 0.0001f);'],
        f'modelType == {NONE} && animType == {NONE} && noExtent'),
    'CAreaAttributesMP1GOC': ([], 'from.x24_ != 1'),
    'CAScriptBeamMP1GOC': (['const CObjectId desc = from.mWeaponDescId;'], f'{TYPE("desc")} == {NONE}'),
    'CContraptionMP1GOC': ([], f'{TYPE("CObjectId(from.mAnimSet.mACSFile)")} == {NONE}'),
    'CDebrisMP1GOC': ([], f'{TYPE("from.mModel")} == {NONE}'),
    'CDroneMP1GOC': (PATTERNED, f'{TYPE(PATTERNED_FILE)} != {CHARACTER}'),
    'CEffectMP1GOC': (['const CObjectId part = from.mPartId;', 'const CObjectId elsc = from.mElscId;', 'if (part == CObjectId::Invalid() && elsc == part) {', '  return nullptr;', '}',
                       f'const uint partType = {TYPE("part")};', f'const uint elscType = {TYPE("elsc")};'], f'partType == {NONE} && elscType == {NONE}'),
    'CFishCloudMP1GOC': ([f'const uint modelType = {TYPE("from.mModel")};'] + ANIMATED + [f'const uint animType = {TYPE(ANIMATED_FILE)};'], f'modelType == {NONE} && animType != {CHARACTER}'),
    'CFlaahgraMP1GOC': (PATTERNED + [f'const CObjectId& file = {PATTERNED_FILE};'], 'file == CObjectId::Invalid() && from.mAnimationParameters.mACSFile == file'),
    'CGarBeetleMP1GOC': (PATTERNED, f'{NO_CHARACTER} || (from.mFlavor == 1 && {TYPE("from.mTailModel")} == {NONE})'),
    'CMetroidPrimeRelayMP1GOC': ([PATTERNED[0].replace('from.', 'from.mMetroidPrimeData.')], NO_CHARACTER),
    'CMetroidMP1GOC': (PATTERNED, f'{NO_CHARACTER} || from.x4e8_ == 1'),
    'CPickupMP1GOC': (ANIMATED + [f'const uint modelType = {TYPE("from.mModel")};', f'const uint animType = {TYPE(ANIMATED_FILE)};'], f'modelType == {NONE} && animType == {NONE}'),
    'CPlatformMP1GOC': (['const CObjectId model = from.mModel;'] + ANIMATED + [f'const uint modelType = {TYPE("model")};', f'const uint animType = {TYPE(ANIMATED_FILE)};'],
                        f'modelType == {NONE} && animType == {NONE}'),
    'CSoundMP1GOC': ([], INVALID('from.mSoundId')),
    'CSpecialFunctionMP1GOC': ([], 'from.mSpecialFunction == 0x2f'),
    'CVisorGooMP1GOC': ([], 'from.mParticle == CObjectId::Invalid() && from.mElectric == from.mParticle'),
}
HEADERS = (('NTypedefToMP1Type', 'MetroidPrime/NTypedefToMP1Type.hpp'), ('gpResourceFactory', 'Kyoto/IFactory.hpp'), ('close_enough', 'Kyoto/Math/CloseEnough.hpp'),
           ('CPatternedInfoMP1', 'MetroidPrime/Enemies/CPatternedInfoMP1.hpp'), ('CAnimationParametersMP1', 'MetroidPrime/CAnimationParametersMP1.hpp'))


def calls_of(g, symbol):
    """The names of what a function calls, and the resource types it compares with."""
    at, md = g.addr[symbol], capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    code = list(md.disasm(g.image[at:at + g.size[symbol]], at))
    ops = [i.op_str for i in code if i.mnemonic in ('b', 'bl')]
    halves = {i.op_str.split('#')[1].split(',')[0] for i in code if i.mnemonic == 'movk'}
    return ([g.entry[t] for t in (int(x[1:], 16) for x in ops if re.fullmatch('#0x[0-9a-f]+', x)) if t in g.entry],
            [name for half, name in (('0x4348', CHARACTER), ('0x2d2d', NONE)) if half in halves])


def loader(c):
    """The function's source and the headers it needs, or nothing."""
    if c == 'CExplosionGOC':        # constructed with an argument more
        return '', []
    symbol = f'_Z{len(c) + 3}Load{c[1:]}R12CInputStreamR16SGOComponentInfo'
    if symbol not in game().addr:
        return '', []
    calls, types = calls_of(game(), symbol)

    def test(file):
        return f'{TYPE(file)} {"!=" if types[0] == CHARACTER else "=="} {types[0]}' if types else INVALID(file)
    if c in TESTS:
        before, none = TESTS[c]
    elif any('SLdrPatterned_MP1TypedefToPatternedInfoMP1' in x for x in calls):
        before, none = PATTERNED, test(PATTERNED_FILE)
    elif any('SLdrAnimSet_MP1TypedefToAnimationParametersMP1' in x for x in calls):
        before, none = ANIMATED, test(ANIMATED_FILE)
    elif c.endswith('MP1GOC') or all('ConstructComponent' in x or 'C2ER16SGOComponentInfo' in x or 'C1ER16SGOComponentInfo' in x or x.startswith('_Znw') for x in calls):
        before, none = [], ''
    else:
        return '', []
    out = [f'CGameObjectComponent* Load{c[1:]}(CInputStream& in, SGOComponentInfo& info) {{']
    if none:
        s = f'SLdr{c[1:-3]}'
        out += [f'  const {s}& from = static_cast< const {s}& >(*info.mProperties);'] + ['  ' + x for x in before] + [f'  if ({none}) {{', '    return nullptr;', '  }']
    text = '\n'.join(out + [f'  return NScriptLoader::ConstructComponent< {c} >(in, info);', '}', ''])
    return text, [h for w, h in HEADERS if w in text] + ([f'MetroidPrime/ScriptLoader/SLdr{c[1:-3]}.hpp'] if none else [])

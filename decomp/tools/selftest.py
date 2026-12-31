"""Break the C++ on purpose and make sure check.py stops calling it done: one small mutation per run, in parallel."""
import ast
import concurrent.futures as cf
import os
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BOX, PLAYER = 'Kyoto/Math/CAABox.cpp', 'MetroidPrime/Player/CPlayerStateMP1.cpp'
BLOOM = 'Kyoto/Graphics/CRenderPass_Bloom.cpp'
FILTER, BAG, SOLVER = 'Kyoto/DataBag/CCharFilterSet.cpp', 'Kyoto/DataBag/CDataBag.cpp', 'Kyoto/Animation/CSolverIK.cpp'
# A vector's push_back with its growth written out. The growth behind a reserve is dead code: only runs that are forced into it can see a mistake there.
GROWS = '''
template < typename T >
static inline void PushGrown(rstl::vector< T >& list, const T& item) {
  struct Raw {
    int mCount, mCapacity;
    T* mItems;
  };
  Raw& raw = reinterpret_cast< Raw& >(list);
  if (raw.mCount >= raw.mCapacity) {
    const int capacity = raw.mCapacity == 0 ? 4 : raw.mCapacity * 2;
    T* items;
    rstl::rmemory_allocator::allocate(items, ulong(capacity));
    rstl::uninitialized_move_n(raw.mItems, ulong(raw.mCount), items);
    rstl::destroy_n(raw.mItems, ulong(raw.mCount));
    rstl::rmemory_allocator::deallocate(raw.mItems);
    raw.mItems = items;
    raw.mCapacity = capacity;
  }
  ::new (static_cast< void* >(raw.mItems + raw.mCount++)) T(item);
}
'''
# {unit: what both versions have in place of the file's own call}
PREPARED = {
    FILTER: ('set->mIds.push_back(in.ReadGuid());', 'PushGrown< CGuid >(set->mIds, in.ReadGuid());'),
    BAG: ('list->Add(item ? item->CreateInstance(nullptr) : nullptr);',
          'PushGrown< CDataBag* >(list->mItems, item ? item->CreateInstance(nullptr) : nullptr);'),
    SOLVER: ('solver->AddNode(kneeR);', 'solver->mNodes.reserve_back(1);\n  PushGrown< CNodeIK* >(solver->mNodes, kneeR);'),
}
MUTANTS = [
    (BOX, 'GetPoint', 'points[(point >> 2) & 1]->GetY()', 'points[(point >> 1) & 1]->GetY()'),
    (BOX, 'PointInside', 'return point.GetZ() <= mMax.GetZ();', 'return point.GetZ() < mMax.GetZ();'),
    (BOX, 'DoBoundsOverlapERK', 'vsetq_lane_u32(0, apart, 3)', 'vsetq_lane_u32(0, apart, 2)'),
    (BOX, 'GetTransformedAABox', '0x3f80000000000000ul', '0x4000000000000000ul'),
    (BOX, 'GetCenterBottom', '* 0.5f, mMin.GetY(),', '* 0.5f, mMax.GetY(),'),
    (BOX, 'InsidePlane', '>=\n           plane.GetConstant()', '>\n           plane.GetConstant()'),
    (PLAYER, 'IncrPickUp', 'IncrPickUp(kIT_HealthRefill, 9999)', 'IncrPickUp(kIT_HealthRefill, 99)'),
    (PLAYER, 'GetItemAmount', '  case kIT_Flamethrower:\n  case kIT_SpaceJumpBoots:', '  case kIT_SpaceJumpBoots:'),
    (PLAYER, 'GetCurrNumPercentageItems', 'powerBombs > 3', 'powerBombs > 4'),
    (PLAYER, 'UpdateVisorTransition', 'mActiveVisorChanged.Send(mgr, visor);', ''),
    (PLAYER, 'StartTransitionToVisor', 'Send(mgr, previous, visor)', 'Send(mgr, visor, previous)'),
    (PLAYER, 'Kill', 'mDeath.Send(mgr);', ''),
    # the function in float instead of the one in double, as four functions of this file had it
    ('MetroidPrime/Cameras/Behaviors/CInterpolationCameraBehavior.cpp', '19InterpolatePositionEf', 'float(acos(double(CMath::Clamp(-1.f, cosAngle, 1.f))))',
     'acosf(CMath::Clamp(-1.f, cosAngle, 1.f))', 8),
    # a number that the called function only hands back
    (BLOOM, 'BrightPassER', 'params(exposure, data.mThreshold);\n  material.BindTextureData(NMaterialBloom::get_bloom_texture_data_id(), source.GetColorAttachment(0));\n  material.BindColorData(NMaterialBloom::get_bloom_bright',
     'params(exposure * 2.f, data.mThreshold);\n  material.BindTextureData(NMaterialBloom::get_bloom_texture_data_id(), source.GetColorAttachment(0));\n  material.BindColorData(NMaterialBloom::get_bloom_bright'),
    # one way agreed and another one, never tried or not mentioned, saw it (Dec 31): the wrong question, a count too small, a call left out that only walks an empty list
    ('MetroidPrime/NCover.cpp', 'GetFiringFromCoverTransformForEntity', 'cover->IsOnCoverPoint(mgr)', 'cover->HasCoverPoint(mgr)', 8),
    ('MetroidPrime/CAnimationControllerProxy.cpp', 'CAnimationControllerProxy12IsAnimActive', 'CPASAnimParmData(state, all[0], all[1], all[2], all[3], all[4], all[5], all[6], all[7])', 'CPASAnimParmData(state, all)', 8),
    ('MetroidPrime/Components/CMIDIResponderChordMakerGOC.cpp', 'ChordMakerGOC21ProcessChannelMessage', '    if (!Properties< SLdrMIDIResponderChordMaker >().x61_) {\n      return;\n    }\n', '    return;\n', 8),
    # old elements go one place too far; the last one isn't moved; the new block isn't stored; one push of 17: the old block isn't freed
    (FILTER, 'CCharFilterSet4Load', 'ulong(raw.mCount), items);', 'ulong(raw.mCount), items + 1);'),
    (FILTER, 'CCharFilterSet4Load', 'uninitialized_move_n(raw.mItems, ulong(raw.mCount)', 'uninitialized_move_n(raw.mItems, ulong(raw.mCount) - 1'),
    (BAG, 'CDataListBag14CreateInstance', '    raw.mItems = items;\n', ''),
    (SOLVER, 'CSolverIK5Build', '    rstl::rmemory_allocator::deallocate(raw.mItems);\n', '', 15),
    # what a sample of planted mistakes got through with (Dec 31): a nested loader that never wrote, -1 and -2 that both look like NaN, a failure of ours alone
    ('MetroidPrime/ScriptLoader/SLdrTwk_GuiColors_MP1Typedef.cpp', 'SLdrTwk_GuiColors_MP1Typedef4Load', 'Load(to.mEnergyBarShadow4', 'Load(to.mEnergyBarEmpty2', 8),
    ('MetroidPrime/Typedefs/CreatureActionPattern/CCreatureActionPatternSequence.cpp', 'CCreatureActionPatternSequenceC', 'mCurrentAction(-1)', 'mCurrentAction(-2)', 5),
    ('MetroidPrime/CPlayerControls.cpp', 'ConstructGameControls', 'count += !properties.x80_;', 'count -= !properties.x80_;', 8),
    # a chunk's type compared without the byte swap, and another type: no collision mesh was ever read, and nothing showed it
    ('Collision/CAABoxCollisionTree.cpp', 'CAABoxCollisionTreeC2ER12CInputStream', '__builtin_bswap32(chunk.GetType().GetValue())', 'chunk.GetType().GetValue()', 8),
    ('Collision/COBBoxCollisionTree.cpp', 'COBBoxCollisionTreeC2ER12CInputStream', '__builtin_bswap32(chunk.GetType().GetValue())', 'chunk.GetType().GetValue()', 8),
    # six const CObjectId& that were one object in a large world: the first of them was taken for the second
    ('MetroidPrime/Enemies/COmegaPirateMP1.cpp', 'COmegaPirateMP1C2', 'mSkeletonModelId(skeletonModel)', 'mSkeletonModelId(thermalSpot)', 10),
]


def run(m):
    unit, fn, old, new, *seconds = m
    with tempfile.TemporaryDirectory() as tmp:
        dst = os.path.join(tmp, 'src', unit)
        os.makedirs(os.path.dirname(dst))
        text = open(os.path.join(ROOT, 'src', unit)).read()
        if unit in PREPARED:
            call, written_out = PREPARED[unit]
            top = text.index('\n', text.rindex('#include')) + 1
            if text.count(call) != 1:
                return m, 'the call to replace is gone'
            text = text[:top] + GROWS + text[top:].replace(call, written_out)
        if text.count(old) != 1:
            return m, 'mutation no longer applies'
        env = dict(os.environ, MPR_SRC=os.path.join(tmp, 'src'), MPR_OBJ=os.path.join(tmp, 'obj'))
        seen = []
        for version in (text, text.replace(old, new)):      # unbroken it must pass, or its failing proves nothing
            with open(dst, 'w') as f:
                f.write(version)
            p = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'check.py'), unit, '--jobs', '1', '--fn', fn,
                                *(('--seconds', str(seconds[0])) if seconds else ())],
                               capture_output=True, text=True, env=env)
            first = p.stdout + p.stderr if not seen else first
            seen.append([ln.split()[0] for ln in p.stdout.splitlines() if fn in ln and ln.startswith('  ')])
        if not seen[0] or not set(seen[0]) <= {'exact', 'equivalent', 'mocked'}:
            return m, f'unbroken it does not pass: {seen[0]} {first[-300:]}'
        return m, None if set(seen[1]) & {'WRONG', 'partial', 'untested'} else f'not noticed: {seen[1]}'


def twice():
    """The names tools/shapes.py defines more than once: the last one wins, for whoever uses the others as well."""
    with open(os.path.join(ROOT, 'tools', 'shapes.py'), encoding='utf-8') as f:
        body = ast.parse(f.read()).body
    names = [n.name for n in body if isinstance(n, (ast.FunctionDef, ast.ClassDef))]
    return sorted({n for n in names if names.count(n) > 1})


if __name__ == '__main__':
    with cf.ThreadPoolExecutor(12) as ex:
        res = list(ex.map(run, MUTANTS))
    for (unit, fn, *_), why in res:
        print(f'{"caught" if not why else "MISSED"}  {fn}' + (f': {why}' if why else ''))
    for n in twice():
        print(f'TWICE   {n} is defined more than once in tools/shapes.py: rename one')
    sys.exit(any(w for _, w in res) or bool(twice()))

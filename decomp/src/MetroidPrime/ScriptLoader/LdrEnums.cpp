// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnumEntry.hpp"

ELdrAABoxFace LdrToEnum_AABoxFace(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x1bda660d, 5},
      {0x61d8c1fa, 4},
      {0x91bd1e02, 3},
      {0xa3e71509, 0},
      {0xa8d1d4c2, 1},
      {0xbbfc9605, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrAABoxFace(0);
  }
  return ELdrAABoxFace(value);
}

ELdrAIGeneratorSelectionMethod LdrToEnum_AIGeneratorSelectionMethod(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x217fe240, 0},
      {0x63cc5856, 2},
      {0xa9ba57bd, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrAIGeneratorSelectionMethod(2);
  }
  return ELdrAIGeneratorSelectionMethod(value);
}

ELdrAcousticBoundsType LdrToEnum_AcousticBoundsType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x46226312, 1},
      {0xdbc557ac, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrAcousticBoundsType(0);
  }
  return ELdrAcousticBoundsType(value);
}

ELdrAcousticEffectBoundsType LdrToEnum_AcousticEffectBoundsType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x3e5a3ac8, 1},
      {0x9a0c731d, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrAcousticEffectBoundsType(0);
  }
  return ELdrAcousticEffectBoundsType(value);
}

ELdrAcousticEffectType LdrToEnum_AcousticEffectType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0da0a9c1, 0},
      {0x2d57426d, 4},
      {0x387d0c50, 2},
      {0x8f89b55d, 5},
      {0xb862fcef, 7},
      {0xc57febd9, 8},
      {0xe076d7c1, 1},
      {0xe3374aa7, 3},
      {0xf7c15124, 6},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 9)) {
    return ELdrAcousticEffectType(0);
  }
  return ELdrAcousticEffectType(value);
}

ELdrActionAnimationChannel LdrToEnum_ActionAnimationChannel(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x8028e239, 0},
      {0xcffc2f8c, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrActionAnimationChannel(0);
  }
  return ELdrActionAnimationChannel(value);
}

ELdrActionOnDeath LdrToEnum_ActionOnDeath(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0a9d5ac0, 0},
      {0x3d19502a, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrActionOnDeath(1);
  }
  return ELdrActionOnDeath(value);
}

ELdrActionSequenceAnim LdrToEnum_ActionSequenceAnim(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0900da7f, 2},
      {0x0b6f8a09, 7},
      {0x0ba9f54f, 9},
      {0x0cc6b233, 4},
      {0x104893be, 13},
      {0x27526764, 6},
      {0x29ff82b9, 15},
      {0x2fa9f7b1, 11},
      {0x4e64b2e2, 17},
      {0x5bb3fab3, 0},
      {0x680fc82b, 8},
      {0x823b6e63, 16},
      {0x8643d509, 3},
      {0x8bb884ba, 1},
      {0xb61fc24e, 10},
      {0xbf43cc21, 5},
      {0xf1e38ad9, 12},
      {0xfe8c0ec7, 14},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 18)) {
    return ELdrActionSequenceAnim(0);
  }
  return ELdrActionSequenceAnim(value);
}

ELdrAlignmentMode LdrToEnum_AlignmentMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x1c431c87, 0},
      {0x65846000, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrAlignmentMode(1);
  }
  return ELdrAlignmentMode(value);
}

ELdrAnalogControlType LdrToEnum_AnalogControlType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x18d835d1, 0},
      {0x1daf9fcc, 1},
      {0x49ae5a65, 2},
      {0x88ba3dac, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrAnalogControlType(0);
  }
  return ELdrAnalogControlType(value);
}

ELdrAngleCompareObjectType LdrToEnum_AngleCompareObjectType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x1ee22096, 1},
      {0x33873f40, 6},
      {0x434744a7, 5},
      {0xa23228b1, 3},
      {0xacefd4ff, 4},
      {0xd6dbf103, 2},
      {0xdfaa5cbd, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 7)) {
    return ELdrAngleCompareObjectType(0);
  }
  return ELdrAngleCompareObjectType(value);
}

ELdrAngleCompareVectorType LdrToEnum_AngleCompareVectorType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0ae212de, 0},
      {0x790d83af, 5},
      {0x852cfb1f, 4},
      {0xb9d15bfc, 2},
      {0xc9008fed, 6},
      {0xf299551c, 3},
      {0xf7b31b72, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 7)) {
    return ELdrAngleCompareVectorType(0);
  }
  return ELdrAngleCompareVectorType(value);
}

ELdrAnimatedSpriteSourceType LdrToEnum_AnimatedSpriteSourceType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0xa139bba2, 2},
      {0xaa47949c, 0},
      {0xe2cda312, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrAnimatedSpriteSourceType(0);
  }
  return ELdrAnimatedSpriteSourceType(value);
}

ELdrArpeggiatorMode LdrToEnum_ArpeggiatorMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0136ca4e, 0},
      {0x09b3e9d7, 5},
      {0x1bf29321, 6},
      {0x72de04dc, 4},
      {0x79b467ed, 7},
      {0x8eb90c1c, 2},
      {0xa98508a0, 1},
      {0xf07df12e, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 8)) {
    return ELdrArpeggiatorMode(0);
  }
  return ELdrArpeggiatorMode(value);
}

ELdrAttackManagerTargetType LdrToEnum_AttackManagerTargetType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x559644c8, 1},
      {0xba9d6a58, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrAttackManagerTargetType(0);
  }
  return ELdrAttackManagerTargetType(value);
}

ELdrAttackPriority LdrToEnum_AttackPriority(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x19d29a99, 2},
      {0x55fe2079, 0},
      {0x747f9a9d, 3},
      {0xae4bfe17, 4},
      {0xe90d13e7, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrAttackPriority(0);
  }
  return ELdrAttackPriority(value);
}

ELdrAudioAuxBus LdrToEnum_AudioAuxBus(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x385d3d21, 2},
      {0xa1a1b52d, 0},
      {0xb6f2bfdc, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrAudioAuxBus(0);
  }
  return ELdrAudioAuxBus(value);
}

ELdrAudioBusDriverPolicy LdrToEnum_AudioBusDriverPolicy(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x37a1eec4, 0},
      {0x85cd9b70, 1},
      {0xbbc9f92a, 2},
      {0xec1878e7, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrAudioBusDriverPolicy(1);
  }
  return ELdrAudioBusDriverPolicy(value);
}

ELdrAudioBusParameterType LdrToEnum_AudioBusParameterType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x09e268f2, 5},
      {0x2b9b7da2, 4},
      {0x4b440ec0, 0},
      {0x89b1f37b, 2},
      {0x914d06bc, 6},
      {0xd9efb840, 3},
      {0xf714eb0d, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 7)) {
    return ELdrAudioBusParameterType(0);
  }
  return ELdrAudioBusParameterType(value);
}

ELdrAudioBusSettingsApplyMode LdrToEnum_AudioBusSettingsApplyMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0xd2a4cc31, 0},
      {0xffa34c00, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrAudioBusSettingsApplyMode(0);
  }
  return ELdrAudioBusSettingsApplyMode(value);
}

ELdrAudioCrossfadeMode LdrToEnum_AudioCrossfadeMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x9217eb6d, 1},
      {0xb86e816b, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrAudioCrossfadeMode(1);
  }
  return ELdrAudioCrossfadeMode(value);
}

ELdrAudioEffectSplineType LdrToEnum_AudioEffectSplineType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x77ae54cf, 1},
      {0xa147afd7, 2},
      {0xe16bf6ed, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrAudioEffectSplineType(0);
  }
  return ELdrAudioEffectSplineType(value);
}

ELdrAudioObstructionType LdrToEnum_AudioObstructionType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x56b9dd64, 1},
      {0x5b176e27, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrAudioObstructionType(0);
  }
  return ELdrAudioObstructionType(value);
}

ELdrAudioPhaseSampleMode LdrToEnum_AudioPhaseSampleMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x7bd9993d, 0},
      {0x9859bc68, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrAudioPhaseSampleMode(0);
  }
  return ELdrAudioPhaseSampleMode(value);
}

ELdrAudioSamplerPositionSource LdrToEnum_AudioSamplerPositionSource(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x61ad87f9, 2},
      {0x951e4c52, 1},
      {0xd143592f, 0},
      {0xe36fb03f, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrAudioSamplerPositionSource(0);
  }
  return ELdrAudioSamplerPositionSource(value);
}

ELdrAutoExposureFluidVisibilityEnum LdrToEnum_AutoExposureFluidVisibilityEnum(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x2e32a658, 0},
      {0xabccc097, 2},
      {0xe1fee72e, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrAutoExposureFluidVisibilityEnum(0);
  }
  return ELdrAutoExposureFluidVisibilityEnum(value);
}

ELdrBlend_Mode_MP1Enum LdrToEnum_Blend_Mode_MP1Enum(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x2f4e040f, 0},
      {0x43aae80b, 3},
      {0x754d6cdc, 5},
      {0xb902f13f, 4},
      {0xc42be4b0, 1},
      {0xecfd1695, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrBlend_Mode_MP1Enum(0);
  }
  return ELdrBlend_Mode_MP1Enum(value);
}

ELdrBooleanOverride LdrToEnum_BooleanOverride(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x6575bfa1, 1},
      {0x8860f92c, 0},
      {0x958b5ac6, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrBooleanOverride(0);
  }
  return ELdrBooleanOverride(value);
}

ELdrBounceJumpType LdrToEnum_BounceJumpType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x14227690, 1},
      {0x898e999e, 3},
      {0xa7aed25e, 2},
      {0xd82189bc, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrBounceJumpType(0);
  }
  return ELdrBounceJumpType(value);
}

ELdrBoundsSplineType LdrToEnum_BoundsSplineType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x02637dc1, 3},
      {0x10987914, 2},
      {0x87b5b2a5, 1},
      {0xd0df2c32, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrBoundsSplineType(0);
  }
  return ELdrBoundsSplineType(value);
}

ELdrCalculateDurationOption LdrToEnum_CalculateDurationOption(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x253ecfb1, 1},
      {0x368994cd, 2},
      {0x6060272a, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrCalculateDurationOption(0);
  }
  return ELdrCalculateDurationOption(value);
}

ELdrCameraDataInputDisplacementType LdrToEnum_CameraDataInputDisplacementType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x11f22ea8, 1},
      {0x13195797, 5},
      {0x266c15b6, 6},
      {0x3350d300, 4},
      {0x38706bd5, 2},
      {0x42adc3bd, 3},
      {0x4a44387a, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 7)) {
    return ELdrCameraDataInputDisplacementType(0);
  }
  return ELdrCameraDataInputDisplacementType(value);
}

ELdrCameraDataInputPositionType LdrToEnum_CameraDataInputPositionType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0ea6ca02, 1},
      {0x2f6ff6f4, 2},
      {0xa1c9200b, 3},
      {0xe84cfc59, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrCameraDataInputPositionType(1);
  }
  return ELdrCameraDataInputPositionType(value);
}

ELdrCameraFilterType LdrToEnum_CameraFilterType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x18e1b43c, 5},
      {0x198af433, 2},
      {0x5d35a8ac, 3},
      {0x773d457f, 0},
      {0x85c0909c, 4},
      {0xc0e6a45b, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrCameraFilterType(4);
  }
  return ELdrCameraFilterType(value);
}

ELdrCameraShakeShape LdrToEnum_CameraShakeShape(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x57b87986, 1},
      {0xc3161a10, 2},
      {0xea694f28, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrCameraShakeShape(0);
  }
  return ELdrCameraShakeShape(value);
}

ELdrCameraShakerOverrideTypeMP1 LdrToEnum_CameraShakerOverrideTypeMP1(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x642ffb66, 3},
      {0x68778858, 2},
      {0x85cf34a1, 1},
      {0xf0e8cd93, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrCameraShakerOverrideTypeMP1(0);
  }
  return ELdrCameraShakerOverrideTypeMP1(value);
}

ELdrCameraShakerRotationOverrideDirection LdrToEnum_CameraShakerRotationOverrideDirection(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x45d88964, 3},
      {0x6cd011f0, 0},
      {0x8b64dd0e, 1},
      {0xcd836be4, 4},
      {0xe3ccaf94, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrCameraShakerRotationOverrideDirection(0);
  }
  return ELdrCameraShakerRotationOverrideDirection(value);
}

ELdrCameraTargetPriority LdrToEnum_CameraTargetPriority(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x20cb0056, 4},
      {0x376de13d, 0},
      {0xa1357b5f, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrCameraTargetPriority(3);
  }
  return ELdrCameraTargetPriority(value);
}

ELdrChordHoldMode LdrToEnum_ChordHoldMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x543c7863, 1},
      {0xdc4dcc51, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrChordHoldMode(1);
  }
  return ELdrChordHoldMode(value);
}

ELdrChoreographyColor LdrToEnum_ChoreographyColor(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x24a9f189, 4},
      {0x3078b836, 2},
      {0x45461c42, 5},
      {0x52568d7d, 3},
      {0xb4c49210, 6},
      {0xc0a3320e, 0},
      {0xdece2d53, 7},
      {0xeb5714dd, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 8)) {
    return ELdrChoreographyColor(0);
  }
  return ELdrChoreographyColor(value);
}

ELdrChoreographyPlaybackType LdrToEnum_ChoreographyPlaybackType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x3bab7619, 0},
      {0xb6899449, 1},
      {0xd909428f, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrChoreographyPlaybackType(0);
  }
  return ELdrChoreographyPlaybackType(value);
}

ELdrCollisionProbeOrientation LdrToEnum_CollisionProbeOrientation(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x24baf0fe, 5},
      {0x4aeea1b3, 6},
      {0x688c343e, 4},
      {0x89d9ac0c, 0},
      {0x98951a92, 1},
      {0xa30ce538, 2},
      {0xae7eda8a, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 7)) {
    return ELdrCollisionProbeOrientation(0);
  }
  return ELdrCollisionProbeOrientation(value);
}

ELdrColorModifierMode LdrToEnum_ColorModifierMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x209ea819, 2},
      {0x586d50a4, 3},
      {0x6e1abcf4, 0},
      {0xd2fd45bc, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrColorModifierMode(0);
  }
  return ELdrColorModifierMode(value);
}

ELdrConditionEntity LdrToEnum_ConditionEntity(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x4f823e43, 1},
      {0x7df97ffb, 2},
      {0xc388eb47, 0},
      {0xf30dd12c, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrConditionEntity(0);
  }
  return ELdrConditionEntity(value);
}

ELdrContextInteractionInterruptType LdrToEnum_ContextInteractionInterruptType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x53454077, 1},
      {0xbf8c920c, 0},
      {0xbfb3c82f, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrContextInteractionInterruptType(2);
  }
  return ELdrContextInteractionInterruptType(value);
}

ELdrContextInteractionState LdrToEnum_ContextInteractionState(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x2fc5d3ff, 4},
      {0x63be2176, 3},
      {0x8a1d20c3, 0},
      {0xa9c81d6b, 6},
      {0xbf26cdba, 5},
      {0xe735256a, 2},
      {0xe7ae83cd, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 7)) {
    return ELdrContextInteractionState(0);
  }
  return ELdrContextInteractionState(value);
}

ELdrContextInteractionType LdrToEnum_ContextInteractionType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x638f99a6, 0},
      {0xe8fc2d09, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrContextInteractionType(0);
  }
  return ELdrContextInteractionType(value);
}

ELdrControlSpline LdrToEnum_ControlSpline(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x081981df, 4},
      {0x2c190809, -1},
      {0x32abaf0f, 1},
      {0x36fda7a4, 6},
      {0x461c9c02, 5},
      {0x8fbc1835, 3},
      {0xe9d91c7f, 0},
      {0xf473d82e, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 8)) {
    return ELdrControlSpline(0);
  }
  return ELdrControlSpline(value);
}

ELdrCounterBoundsBehavior LdrToEnum_CounterBoundsBehavior(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x1201c9af, 2},
      {0x3191180c, 0},
      {0x595e9b8c, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrCounterBoundsBehavior(0);
  }
  return ELdrCounterBoundsBehavior(value);
}

ELdrCoverType LdrToEnum_CoverType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x06cf50c0, 1},
      {0xdab3df6a, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrCoverType(0);
  }
  return ELdrCoverType(value);
}

ELdrCreatureCondition_ComparisonType LdrToEnum_CreatureCondition_ComparisonType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0313b501, 4},
      {0x51ccc4c4, 5},
      {0x6af51a75, 1},
      {0x893a25ca, 3},
      {0xaebb03e1, 0},
      {0xcb2d88b2, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrCreatureCondition_ComparisonType(3);
  }
  return ELdrCreatureCondition_ComparisonType(value);
}

ELdrCreatureCondition_Direction LdrToEnum_CreatureCondition_Direction(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x01fe8e1d, 1},
      {0x18812935, 3},
      {0x37c64e4e, 4},
      {0xa011fb51, 0},
      {0xd8e14ff1, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrCreatureCondition_Direction(0);
  }
  return ELdrCreatureCondition_Direction(value);
}

ELdrCreatureCondition_Participant LdrToEnum_CreatureCondition_Participant(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x16042b90, 0},
      {0x9616659e, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrCreatureCondition_Participant(0);
  }
  return ELdrCreatureCondition_Participant(value);
}

ELdrCreatureCondition_TargetVelocityQuery LdrToEnum_CreatureCondition_TargetVelocityQuery(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x30b64021, 0},
      {0xa4f86a8b, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrCreatureCondition_TargetVelocityQuery(0);
  }
  return ELdrCreatureCondition_TargetVelocityQuery(value);
}

ELdrCreditsStyle LdrToEnum_CreditsStyle(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x184acba3, 0},
      {0x53d53045, 2},
      {0xadfb282b, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrCreditsStyle(0);
  }
  return ELdrCreditsStyle(value);
}

ELdrDamageResult LdrToEnum_DamageResult(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x14814d1e, 2},
      {0x1bbb0980, 1},
      {0x3b3173aa, 0},
      {0x7c2e1cd8, 3},
      {0x8d4705f1, 4},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrDamageResult(0);
  }
  return ELdrDamageResult(value);
}

ELdrDamageSource LdrToEnum_DamageSource(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x567e5d0d, 0},
      {0x5894e889, 2},
      {0x8a638140, 3},
      {0x91e83c86, 6},
      {0xa6946b92, 1},
      {0xb8709e5e, 5},
      {0xfa81102b, 4},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 7)) {
    return ELdrDamageSource(0);
  }
  return ELdrDamageSource(value);
}

ELdrDamageType LdrToEnum_DamageType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x253c841b, 2},
      {0x89bca1c4, 0},
      {0xbe3fae67, 1},
      {0xcb8bc99a, 4},
      {0xce94bf27, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrDamageType(0);
  }
  return ELdrDamageType(value);
}

ELdrDamageVulnerabilityResponse LdrToEnum_DamageVulnerabilityResponse(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x54ff4f49, 1},
      {0x5bb82ac4, 2},
      {0x7f6c9d41, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrDamageVulnerabilityResponse(0);
  }
  return ELdrDamageVulnerabilityResponse(value);
}

ELdrDirection LdrToEnum_Direction(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x43ca99da, 4},
      {0x695e6bff, 3},
      {0xa05332f9, 0},
      {0xaf04f440, 2},
      {0xd8d94edf, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrDirection(0);
  }
  return ELdrDirection(value);
}

ELdrDistanceCompareAxis LdrToEnum_DistanceCompareAxis(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0444d60f, 4},
      {0x2dbb0566, 2},
      {0x3ad1b9af, 3},
      {0x3c7a31d0, 5},
      {0x9b6cea57, 6},
      {0xbcedd269, 0},
      {0xefe49ff6, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 7)) {
    return ELdrDistanceCompareAxis(0);
  }
  return ELdrDistanceCompareAxis(value);
}

ELdrDistanceCompareDistanceType LdrToEnum_DistanceCompareDistanceType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x8e147228, 1},
      {0xb318bbcd, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrDistanceCompareDistanceType(0);
  }
  return ELdrDistanceCompareDistanceType(value);
}

ELdrDistanceCompareObjectType LdrToEnum_DistanceCompareObjectType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x372ef1c4, 1},
      {0x39079960, 2},
      {0x535fb591, 0},
      {0x5cad596b, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrDistanceCompareObjectType(0);
  }
  return ELdrDistanceCompareObjectType(value);
}

ELdrDistortionType LdrToEnum_DistortionType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x114f4884, 0},
      {0x8f918d03, 1},
      {0xba1f2926, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrDistortionType(0);
  }
  return ELdrDistortionType(value);
}

ELdrDynamicResolutionMode LdrToEnum_DynamicResolutionMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x5cbf801d, 1},
      {0x7d20e4d2, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrDynamicResolutionMode(2);
  }
  return ELdrDynamicResolutionMode(value);
}

ELdrDynamicResolutionTransition LdrToEnum_DynamicResolutionTransition(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x38c2da57, 0},
      {0xfa0833c5, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrDynamicResolutionTransition(0);
  }
  return ELdrDynamicResolutionTransition(value);
}

ELdrEffectProcessor LdrToEnum_EffectProcessor(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x54c950b8, 1},
      {0x8e0676ac, 2},
      {0xe1a8388c, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrEffectProcessor(0);
  }
  return ELdrEffectProcessor(value);
}

ELdrFacingOtherDirection LdrToEnum_FacingOtherDirection(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0xb4cb4733, 1},
      {0xc892399c, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrFacingOtherDirection(0);
  }
  return ELdrFacingOtherDirection(value);
}

ELdrFogShapeMode LdrToEnum_FogShapeMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x39012199, 1},
      {0x7c690fb0, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrFogShapeMode(0);
  }
  return ELdrFogShapeMode(value);
}

ELdrFrameGroundPathCompareObject LdrToEnum_FrameGroundPathCompareObject(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x8ea42261, 1},
      {0x9b256798, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrFrameGroundPathCompareObject(0);
  }
  return ELdrFrameGroundPathCompareObject(value);
}

ELdrGameVariableAccessType LdrToEnum_GameVariableAccessType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x026f73ca, 0},
      {0x2cd1c922, 4},
      {0x2e074f25, 1},
      {0x3db98ac4, 7},
      {0x4f7d5189, 6},
      {0x63dcdbf3, 9},
      {0x8030cf96, 5},
      {0x9a2dc83e, 3},
      {0xe6467875, 2},
      {0xf1708f0e, 8},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 10)) {
    return ELdrGameVariableAccessType(0);
  }
  return ELdrGameVariableAccessType(value);
}

ELdrGeneratorLocations LdrToEnum_GeneratorLocations(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x2c056b39, 3},
      {0x885a946c, 2},
      {0xe7b2aa82, 1},
      {0xea370390, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrGeneratorLocations(0);
  }
  return ELdrGeneratorLocations(value);
}

ELdrGeneratorRotationOverride LdrToEnum_GeneratorRotationOverride(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x00823c5b, 7},
      {0x0d00fa9a, 4},
      {0x57569679, 3},
      {0x708caf4a, 1},
      {0x7a7ddc29, 6},
      {0xce42f93d, 2},
      {0xf18f6877, 0},
      {0xf6b1587d, 5},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 8)) {
    return ELdrGeneratorRotationOverride(1);
  }
  return ELdrGeneratorRotationOverride(value);
}

ELdrGlobalStateMonitorType LdrToEnum_GlobalStateMonitorType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x02a973f6, 4},
      {0x0367ce35, 3},
      {0x1b30248d, 0},
      {0x589efce1, 6},
      {0x73a6ef35, 2},
      {0xb8e9011c, 5},
      {0xdc2e5194, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 7)) {
    return ELdrGlobalStateMonitorType(0);
  }
  return ELdrGlobalStateMonitorType(value);
}

ELdrGlobalWindDirection LdrToEnum_GlobalWindDirection(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x613adc83, 1},
      {0xf49891a8, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrGlobalWindDirection(0);
  }
  return ELdrGlobalWindDirection(value);
}

ELdrHUDBillboardEffectTypeMP1 LdrToEnum_HUDBillboardEffectTypeMP1(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x2cc216d1, 2},
      {0x466be389, 3},
      {0xa293ba2c, 0},
      {0xae9b4978, 1},
      {0xcf1295ca, 4},
      {0xf9623a3f, 5},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrHUDBillboardEffectTypeMP1(0);
  }
  return ELdrHUDBillboardEffectTypeMP1(value);
}

ELdrHealthDisplayMode LdrToEnum_HealthDisplayMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x4f463d61, 0},
      {0x62d433dd, 1},
      {0xaee280da, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrHealthDisplayMode(1);
  }
  return ELdrHealthDisplayMode(value);
}

ELdrIgnoreListMode LdrToEnum_IgnoreListMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x59b9aa0c, 1},
      {0xa4290f4a, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrIgnoreListMode(0);
  }
  return ELdrIgnoreListMode(value);
}

ELdrIgnoreOffscreenDamage LdrToEnum_IgnoreOffscreenDamage(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0xb3f2153f, 1},
      {0xc4b58bc4, 0},
      {0xe2a9f4ae, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrIgnoreOffscreenDamage(0);
  }
  return ELdrIgnoreOffscreenDamage(value);
}

ELdrImpulseDriverConditionThresholdDirection LdrToEnum_ImpulseDriverConditionThresholdDirection(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x5cd03544, 0},
      {0x9662e49d, 2},
      {0xc877b1bf, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrImpulseDriverConditionThresholdDirection(0);
  }
  return ELdrImpulseDriverConditionThresholdDirection(value);
}

ELdrInterpolationControlType LdrToEnum_InterpolationControlType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x27e19660, 7},
      {0x3224e9c7, 3},
      {0x335f4821, 4},
      {0x3f1cb4cb, 1},
      {0x44eea562, 0},
      {0x9d6c3c22, 2},
      {0xcb976b4d, 6},
      {0xfa17b0fd, 5},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 8)) {
    return ELdrInterpolationControlType(0);
  }
  return ELdrInterpolationControlType(value);
}

ELdrInterpolationFOVType LdrToEnum_InterpolationFOVType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x1312d199, 1},
      {0x87576fbb, 0},
      {0xb302083e, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrInterpolationFOVType(0);
  }
  return ELdrInterpolationFOVType(value);
}

ELdrInterpolationMotionType LdrToEnum_InterpolationMotionType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x28fec4f7, 3},
      {0x783ba972, 1},
      {0x8e6f734e, 2},
      {0xb33ed595, 6},
      {0xb816e016, 0},
      {0xbce27411, 4},
      {0xcec05460, 8},
      {0xdeae9143, 5},
      {0xe3c7e92a, 7},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 9)) {
    return ELdrInterpolationMotionType(0);
  }
  return ELdrInterpolationMotionType(value);
}

ELdrInterpolationOrientationType LdrToEnum_InterpolationOrientationType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x3da5fdcf, 6},
      {0x41bf7e01, 0},
      {0x5a8fb7e4, 8},
      {0x6ecdabb0, 7},
      {0x7bb11962, 4},
      {0x83f66b25, 2},
      {0x87cb16cf, 3},
      {0x9c0cb480, 5},
      {0xc0e263f0, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 9)) {
    return ELdrInterpolationOrientationType(0);
  }
  return ELdrInterpolationOrientationType(value);
}

ELdrLabelPositionId LdrToEnum_LabelPositionId(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x112cb9a9, 12},
      {0x11634868, 4},
      {0x16034703, 20},
      {0x1a88cd8a, 14},
      {0x2a22b878, 0},
      {0x34d5f48d, 7},
      {0x50de3e8c, 13},
      {0x5b7f38cf, 10},
      {0x6422e784, 6},
      {0x646104d3, 8},
      {0x68a557ec, 15},
      {0x7b57c21b, 16},
      {0x7f640d07, 19},
      {0x94f76102, 1},
      {0x95fc2ce0, 11},
      {0xaa72818d, 9},
      {0xaca95ae5, 21},
      {0xc3346f42, 3},
      {0xcb75f7df, 5},
      {0xd510b67d, 18},
      {0xd82f1a58, 2},
      {0xd88e1066, 17},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 22)) {
    return ELdrLabelPositionId(0);
  }
  return ELdrLabelPositionId(value);
}

ELdrLightDistanceAttenuationType LdrToEnum_LightDistanceAttenuationType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x5e3252a0, 2},
      {0xf75d18cf, 1},
      {0xfd044671, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrLightDistanceAttenuationType(3);
  }
  return ELdrLightDistanceAttenuationType(value);
}

ELdrLightHintType LdrToEnum_LightHintType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x724542c4, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 1)) {
    return ELdrLightHintType(0);
  }
  return ELdrLightHintType(value);
}

ELdrLinkedAudioListenerType LdrToEnum_LinkedAudioListenerType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x12bbdb40, 1},
      {0x1cf0b4a6, 0},
      {0x6563ce29, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrLinkedAudioListenerType(0);
  }
  return ELdrLinkedAudioListenerType(value);
}

ELdrLocomotionAnimation LdrToEnum_LocomotionAnimation(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x5075e1da, 1},
      {0x6af87d00, 4},
      {0x96d96099, 2},
      {0xc467004b, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrLocomotionAnimation(0);
  }
  return ELdrLocomotionAnimation(value);
}

ELdrLogicGateType LdrToEnum_LogicGateType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x11af554d, 0},
      {0x1772162a, 2},
      {0x3e21710d, 6},
      {0x3f11ecad, 9},
      {0x44f1418d, 7},
      {0x483a76c9, 4},
      {0x97acb02c, 1},
      {0x9fa74f0e, 5},
      {0xa388ccb4, 3},
      {0xb4a46226, 8},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 10)) {
    return ELdrLogicGateType(0);
  }
  return ELdrLogicGateType(value);
}

ELdrLookAtType LdrToEnum_LookAtType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x1be2d101, 2},
      {0x3465e40f, 0},
      {0x6d18c047, 1},
      {0x8fb63221, 6},
      {0xc1a26136, 5},
      {0xf618895f, 4},
      {0xfacd1fb0, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 7)) {
    return ELdrLookAtType(0);
  }
  return ELdrLookAtType(value);
}

ELdrMIDIControllerMessage LdrToEnum_MIDIControllerMessage(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x2396b4ca, 17},
      {0x3d9d7d01, 127},
      {0x4a73c003, 126},
      {0x55681280, 120},
      {0x5cee0a31, 123},
      {0x62d0eadc, 10},
      {0x64f3e012, 84},
      {0x66b96075, 11},
      {0x75d5bb46, 64},
      {0x92c6cce3, 2},
      {0x9ef2dada, 7},
      {0xb64bd31d, 16},
      {0xb6d8ad20, 3},
      {0xc058663f, 121},
      {0xd302a6db, 65},
      {0xe578aeed, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 16)) {
    return ELdrMIDIControllerMessage(64);
  }
  return ELdrMIDIControllerMessage(value);
}

ELdrMIDIStepSize LdrToEnum_MIDIStepSize(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x290b8eb4, 2},
      {0x4ad1884e, 0},
      {0x972bd7d0, 3},
      {0x9bf46f21, 4},
      {0xff240feb, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrMIDIStepSize(1);
  }
  return ELdrMIDIStepSize(value);
}

ELdrMIDITransmitterMode LdrToEnum_MIDITransmitterMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x881b5e14, 0},
      {0xb0a8300b, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrMIDITransmitterMode(1);
  }
  return ELdrMIDITransmitterMode(value);
}

ELdrMaterialDataOverrideColorChoice LdrToEnum_MaterialDataOverrideColorChoice(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0xf09ab5ff, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 1)) {
    return ELdrMaterialDataOverrideColorChoice(0);
  }
  return ELdrMaterialDataOverrideColorChoice(value);
}

ELdrMaterialDataOverrideTexture2DChoice LdrToEnum_MaterialDataOverrideTexture2DChoice(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x09b414a1, 0},
      {0x526983fb, 1},
      {0xb77c32c7, 4},
      {0xca0a67f4, 3},
      {0xd0299cbd, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrMaterialDataOverrideTexture2DChoice(3);
  }
  return ELdrMaterialDataOverrideTexture2DChoice(value);
}

ELdrMaterialDataOverrideTextureCubeChoice LdrToEnum_MaterialDataOverrideTextureCubeChoice(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0xebebaab3, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 1)) {
    return ELdrMaterialDataOverrideTextureCubeChoice(0);
  }
  return ELdrMaterialDataOverrideTextureCubeChoice(value);
}

ELdrMaterialDataOverrideType LdrToEnum_MaterialDataOverrideType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x1c43bc13, 2},
      {0x78fb3426, 0},
      {0xf0f5ee72, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrMaterialDataOverrideType(0);
  }
  return ELdrMaterialDataOverrideType(value);
}

ELdrMaterialTypeEnum LdrToEnum_MaterialTypeEnum(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x093baa6a, 2},
      {0x0a78f109, 18},
      {0x1604f085, 5},
      {0x1a4954ba, 7},
      {0x28540a98, 27},
      {0x337445dd, 6},
      {0x3c0bfef7, 13},
      {0x47461e50, 29},
      {0x4c13af22, 32},
      {0x4ed8958b, 24},
      {0x54b7a28a, 23},
      {0x5d9858f4, 4},
      {0x65ac19e4, 21},
      {0x67807915, 1},
      {0x6e460218, 30},
      {0x7e2b6377, 0},
      {0x7f0f964f, 3},
      {0x8ca5dba7, 11},
      {0x8e89be26, 25},
      {0x922469ee, 15},
      {0x97f9d3c4, 9},
      {0x9a0bb57e, 16},
      {0x9c1842e6, 22},
      {0xa3f3e1b8, 20},
      {0xa6c566d9, 14},
      {0xb1ed81f6, 31},
      {0xc519062e, 12},
      {0xcc9de917, 19},
      {0xdc1ae23e, 17},
      {0xe8ad9482, 28},
      {0xf070ab09, 8},
      {0xf35b28d0, 26},
      {0xff177ce0, 10},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 33)) {
    return ELdrMaterialTypeEnum(0);
  }
  return ELdrMaterialTypeEnum(value);
}

ELdrMeterMode LdrToEnum_MeterMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x71cee8bd, 0},
      {0x83d4cbd0, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrMeterMode(0);
  }
  return ELdrMeterMode(value);
}

ELdrMixStateSynchronization LdrToEnum_MixStateSynchronization(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x414a8f84, 1},
      {0x7b879133, 0},
      {0xde71c86d, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrMixStateSynchronization(0);
  }
  return ELdrMixStateSynchronization(value);
}

ELdrMixStateType LdrToEnum_MixStateType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x083cddf2, 12},
      {0x0df20a9e, 18},
      {0x1662629d, 20},
      {0x17b12ac2, 15},
      {0x23b24667, 19},
      {0x297864c0, 2},
      {0x2d989aca, 31},
      {0x34e57951, 22},
      {0x4c8b8acb, 3},
      {0x515114eb, 4},
      {0x5ff35748, 9},
      {0x61a4c24a, 17},
      {0x6bc53557, 28},
      {0x701eb399, 30},
      {0x71e7bac3, 8},
      {0x894f577b, 25},
      {0x8ad0d4c4, 1},
      {0x8d08fa68, 27},
      {0x8ec32ad3, 29},
      {0x94a1aae2, 23},
      {0x9e74e730, 33},
      {0x9edf398a, 26},
      {0xa406e897, 35},
      {0xa4cc0d0d, 16},
      {0xb2560f94, 0},
      {0xbdc537c5, 6},
      {0xc5731efa, 24},
      {0xd29d5664, 10},
      {0xd44ffa7b, 34},
      {0xdeb31d61, 14},
      {0xe41438dd, 32},
      {0xe588f629, 7},
      {0xe9b68fea, 13},
      {0xf069c4a5, 11},
      {0xfd913e84, 5},
      {0xfe932cb0, 21},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 36)) {
    return ELdrMixStateType(5);
  }
  return ELdrMixStateType(value);
}

ELdrMovementContext LdrToEnum_MovementContext(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0e3f83c9, 4},
      {0x15e7951b, 1},
      {0x361b519f, 2},
      {0xb37859b1, 0},
      {0xde65c47b, 3},
      {0xf6d3fb1a, 5},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrMovementContext(0);
  }
  return ELdrMovementContext(value);
}

ELdrMovementDirection LdrToEnum_MovementDirection(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0632e543, 4},
      {0x0ed52426, 1},
      {0x25a3cb91, 0},
      {0x64d8a655, 5},
      {0x8bb632f5, 3},
      {0xbaa2c3c0, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrMovementDirection(0);
  }
  return ELdrMovementDirection(value);
}

ELdrMusicDataRetronomeTrack LdrToEnum_MusicDataRetronomeTrack(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0dfb1961, 5},
      {0x0ef94cb3, 1},
      {0x17488d65, 16},
      {0x1eb33111, 8},
      {0x2b2c5ac0, 3},
      {0x3fd93bf3, 17},
      {0x472c001a, 10},
      {0x55a1344b, 2},
      {0x59b9160e, 0},
      {0x635d1280, 15},
      {0x693d86c1, 12},
      {0x74791903, 6},
      {0x74e1f500, 18},
      {0x94507ca4, 13},
      {0x96d30ebe, 20},
      {0xbb6e020b, 19},
      {0xe088a4b7, 7},
      {0xedb4c8d6, 14},
      {0xfa582a8c, 11},
      {0xfcf10303, 9},
      {0xfdffd48f, 4},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 21)) {
    return ELdrMusicDataRetronomeTrack(0);
  }
  return ELdrMusicDataRetronomeTrack(value);
}

ELdrMusicFadeTimeUnitType LdrToEnum_MusicFadeTimeUnitType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0b85bc2a, 2},
      {0x2f88764c, 1},
      {0x8a37137c, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrMusicFadeTimeUnitType(0);
  }
  return ELdrMusicFadeTimeUnitType(value);
}

ELdrNoteIntervalType LdrToEnum_NoteIntervalType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x612c1c3e, 1},
      {0xa6d2bef3, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrNoteIntervalType(0);
  }
  return ELdrNoteIntervalType(value);
}

ELdrObjectFollowApplyOrientation LdrToEnum_ObjectFollowApplyOrientation(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x6ded0c31, 1},
      {0x71ba08f2, 0},
      {0xfe44580c, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrObjectFollowApplyOrientation(1);
  }
  return ELdrObjectFollowApplyOrientation(value);
}

ELdrObjectFollowInitialOffsetSpace LdrToEnum_ObjectFollowInitialOffsetSpace(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x07acb6d2, 4},
      {0x1f7e10d9, 0},
      {0x566fdfb0, 1},
      {0x8e9bdd7a, 3},
      {0xb6bce6be, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrObjectFollowInitialOffsetSpace(1);
  }
  return ELdrObjectFollowInitialOffsetSpace(value);
}

ELdrObjectFollowMovementDirectionPlaneConstraint LdrToEnum_ObjectFollowMovementDirectionPlaneConstraint(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x47f1b590, 3},
      {0x4ec1ff95, 0},
      {0xbd40bf7b, 1},
      {0xde67eea3, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrObjectFollowMovementDirectionPlaneConstraint(0);
  }
  return ELdrObjectFollowMovementDirectionPlaneConstraint(value);
}

ELdrObjectFollowOrientation LdrToEnum_ObjectFollowOrientation(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x033c4454, 3},
      {0x0a142868, 1},
      {0x4b09f336, 4},
      {0x7f879fc2, 0},
      {0xa2f257de, 2},
      {0xde02b0f6, 5},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrObjectFollowOrientation(0);
  }
  return ELdrObjectFollowOrientation(value);
}

ELdrObjectFollowOrientationAxis LdrToEnum_ObjectFollowOrientationAxis(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x2f98d32b, 3},
      {0x55273baf, 0},
      {0x5dc05f5b, 2},
      {0xfa3d6b51, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrObjectFollowOrientationAxis(0);
  }
  return ELdrObjectFollowOrientationAxis(value);
}

ELdrObjectFollowRelativeOrientationType LdrToEnum_ObjectFollowRelativeOrientationType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0xba748fc3, 0},
      {0xf6957d6f, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrObjectFollowRelativeOrientationType(0);
  }
  return ELdrObjectFollowRelativeOrientationType(value);
}

ELdrObjectFollowRelativeTranslation LdrToEnum_ObjectFollowRelativeTranslation(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x36eac70d, 0},
      {0x72d5ab0b, 3},
      {0x95e59460, 1},
      {0xc31342a7, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrObjectFollowRelativeTranslation(2);
  }
  return ELdrObjectFollowRelativeTranslation(value);
}

ELdrObjectFollowType LdrToEnum_ObjectFollowType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x247be1e9, 1},
      {0x2b588a28, 6},
      {0x48a5f7f3, 2},
      {0x81cca293, 0},
      {0x9b3e1d28, 5},
      {0xa3a3d82f, 3},
      {0xcec8d9a7, 4},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 7)) {
    return ELdrObjectFollowType(0);
  }
  return ELdrObjectFollowType(value);
}

ELdrOptimizationVelocityType LdrToEnum_OptimizationVelocityType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x3dd024c6, 0},
      {0x6defe6f0, 1},
      {0xf5f39241, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrOptimizationVelocityType(2);
  }
  return ELdrOptimizationVelocityType(value);
}

ELdrOrientSplineReferenceEntity LdrToEnum_OrientSplineReferenceEntity(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x4d8bddc3, 1},
      {0xbf8bcebc, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrOrientSplineReferenceEntity(0);
  }
  return ELdrOrientSplineReferenceEntity(value);
}

ELdrOriginatorVelocityOptions LdrToEnum_OriginatorVelocityOptions(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x143df245, 5},
      {0x4d2c24be, 4},
      {0x7d0f26bf, 2},
      {0x87a57d30, 3},
      {0xd3a1704f, 0},
      {0xefdf4fb3, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrOriginatorVelocityOptions(0);
  }
  return ELdrOriginatorVelocityOptions(value);
}

ELdrOverrideKnockbackCalculation LdrToEnum_OverrideKnockbackCalculation(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x228f11e3, 5},
      {0x2788de00, 1},
      {0x6730640c, 4},
      {0xaa90cd90, 3},
      {0xdf141233, 2},
      {0xefd20e75, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrOverrideKnockbackCalculation(0);
  }
  return ELdrOverrideKnockbackCalculation(value);
}

ELdrPIDType LdrToEnum_PIDType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0xc18ded34, 1},
      {0xc7cd87e9, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrPIDType(0);
  }
  return ELdrPIDType(value);
}

ELdrPathFindBuilderType LdrToEnum_PathFindBuilderType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x08a2873f, 0},
      {0x91e43c49, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrPathFindBuilderType(0);
  }
  return ELdrPathFindBuilderType(value);
}

ELdrPathFindObstructionType LdrToEnum_PathFindObstructionType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x38136cd5, 5},
      {0x4b1d1bba, 1},
      {0xa9fab38b, 0},
      {0xbd06377c, 2},
      {0xd1304a4a, 4},
      {0xe253e159, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrPathFindObstructionType(0);
  }
  return ELdrPathFindObstructionType(value);
}

ELdrPathOffsetMethod LdrToEnum_PathOffsetMethod(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x45988d1c, 0},
      {0x95a5cb0d, 1},
      {0xb4f19a5b, 3},
      {0xc3b929c5, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrPathOffsetMethod(0);
  }
  return ELdrPathOffsetMethod(value);
}

ELdrPathPositionMethod LdrToEnum_PathPositionMethod(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x140f251a, 3},
      {0x75c15cd9, 1},
      {0x8e45b358, 0},
      {0xb223aa8a, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrPathPositionMethod(0);
  }
  return ELdrPathPositionMethod(value);
}

ELdrPatternMatcherTokens LdrToEnum_PatternMatcherTokens(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x17de05fe, 0},
      {0x48188f85, 1},
      {0x4f4604ff, 8},
      {0x6817d75b, 3},
      {0x70d97a4b, 6},
      {0x79998894, 9},
      {0x8ed40304, 2},
      {0x9409aa32, 7},
      {0xd78ad277, 5},
      {0xeae8f7e7, 4},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 10)) {
    return ELdrPatternMatcherTokens(0);
  }
  return ELdrPatternMatcherTokens(value);
}

ELdrPhysicalControlEnum LdrToEnum_PhysicalControlEnum(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x041ec4c2, 141},
      {0x04a65359, 113},
      {0x04d2e3ff, 29},
      {0x05de1ed6, 116},
      {0x078646f6, 133},
      {0x0abf6ae0, 98},
      {0x0e56105f, 30},
      {0x0f6e6861, 28},
      {0x0fbfc73e, 142},
      {0x13e790ed, 17},
      {0x16439b01, 108},
      {0x1bc51ea0, 94},
      {0x1c4607f6, 74},
      {0x1cc0ebd3, 70},
      {0x1df5e8f2, 80},
      {0x1ebd91d9, 136},
      {0x1ec6c3cd, 65},
      {0x244e48e7, 103},
      {0x26771e41, 126},
      {0x271ea239, 90},
      {0x28fe27d3, 127},
      {0x2a8688f1, 54},
      {0x2b1e52e8, 38},
      {0x2d13edb8, 72},
      {0x2f677142, 114},
      {0x30431b6b, 109},
      {0x312289ad, 82},
      {0x3361f856, 100},
      {0x33af8bdd, 18},
      {0x341f95b7, 89},
      {0x34e8af39, 86},
      {0x3635d07f, 20},
      {0x366c6406, 97},
      {0x37879741, 111},
      {0x392f9747, 102},
      {0x3a0945a6, 85},
      {0x3c560e26, 71},
      {0x3d2a82f7, 87},
      {0x3d5e3442, 104},
      {0x3f3db49a, 124},
      {0x40d9a999, 63},
      {0x42d7d267, 146},
      {0x459251e6, 61},
      {0x46938816, 110},
      {0x499a6889, 58},
      {0x4d2df537, 19},
      {0x4e896f41, 73},
      {0x4f119abb, 105},
      {0x50026eb3, 91},
      {0x551e8c80, 122},
      {0x5bc2b8bd, 46},
      {0x5c1aada8, 55},
      {0x61db3c46, 118},
      {0x634e3db3, 59},
      {0x6407cca9, 47},
      {0x69cb94b3, 56},
      {0x6d262e55, 84},
      {0x6d660dee, 68},
      {0x6e38920a, 76},
      {0x6f78fd40, 53},
      {0x7026f32b, 95},
      {0x70b775b5, 101},
      {0x745bbe33, 67},
      {0x7594eed8, 66},
      {0x761e4314, 26},
      {0x76ab1dd9, 120},
      {0x78128764, 78},
      {0x795b8bed, 48},
      {0x79e9107d, 88},
      {0x7c0e2922, 130},
      {0x7e6f098d, 107},
      {0x7f1dcee9, 35},
      {0x8016727a, 79},
      {0x84afad23, 134},
      {0x84b16bf2, 128},
      {0x86318507, 37},
      {0x88f82c2a, 83},
      {0x8c46e20b, 112},
      {0x9143a44c, 140},
      {0x91e9fe9e, 57},
      {0x95b04473, 69},
      {0x982e5daa, 132},
      {0x99168c3d, 145},
      {0x9b771597, 99},
      {0x9d5bacf1, 45},
      {0x9f36eaec, 42},
      {0xa1d48c1b, 24},
      {0xa3efe172, 121},
      {0xa41ac70d, 96},
      {0xa42f9a53, 64},
      {0xa438cd4c, 52},
      {0xaa20d665, 23},
      {0xab81a605, 137},
      {0xac0c6e6c, 51},
      {0xad35d5bd, 125},
      {0xad8a0d7a, 22},
      {0xb5697cef, 129},
      {0xb5aca92e, 41},
      {0xb7333a33, 60},
      {0xb74d363c, 139},
      {0xb9747617, 117},
      {0xbdfdc276, 119},
      {0xbf800a8b, 93},
      {0xc0b998d0, 92},
      {0xc1f85208, 16},
      {0xc23fda29, 106},
      {0xc2c6ea57, 15},
      {0xcb504723, 81},
      {0xcb8b5060, 25},
      {0xcc924b3b, 31},
      {0xce95a7c2, 75},
      {0xd1791a14, 143},
      {0xd3a43de8, 33},
      {0xd566a2fe, 50},
      {0xd57131c9, 39},
      {0xd588c0c4, 135},
      {0xde404d8e, 44},
      {0xdebd13f7, 27},
      {0xe0c6b192, 43},
      {0xe0d5cf58, 49},
      {0xe2f74403, 138},
      {0xe4c77d06, 144},
      {0xe9ff7cdf, 34},
      {0xeda7767c, 40},
      {0xef1340a8, 131},
      {0xef196b58, 77},
      {0xefe3ba4d, 115},
      {0xf5c56a8a, 123},
      {0xfcbe252d, 32},
      {0xfdbc99e2, 36},
      {0xfeef5b17, 21},
      {0xff6a42f7, 62},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 132)) {
    return ELdrPhysicalControlEnum(16);
  }
  return ELdrPhysicalControlEnum(value);
}

ELdrPhysicsDriverMotionJumpCalculation LdrToEnum_PhysicsDriverMotionJumpCalculation(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x2160d6cd, 1},
      {0x4a34c3ea, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrPhysicsDriverMotionJumpCalculation(0);
  }
  return ELdrPhysicsDriverMotionJumpCalculation(value);
}

ELdrPhysicsLandedThisFrameComparisonType LdrToEnum_PhysicsLandedThisFrameComparisonType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0ab3e465, 2},
      {0x1eef6fb3, 0},
      {0x21fb55a1, 1},
      {0x424368af, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrPhysicsLandedThisFrameComparisonType(0);
  }
  return ELdrPhysicsLandedThisFrameComparisonType(value);
}

ELdrPickupDropEvent LdrToEnum_PickupDropEvent(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x7c100732, 1},
      {0x9627649c, 0},
      {0xff655cb8, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrPickupDropEvent(0);
  }
  return ELdrPickupDropEvent(value);
}

ELdrPickupMovement LdrToEnum_PickupMovement(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x13a67659, 1},
      {0x60294489, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrPickupMovement(0);
  }
  return ELdrPickupMovement(value);
}

ELdrPickupTossState LdrToEnum_PickupTossState(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x29221461, 2},
      {0x38767b3f, 1},
      {0x8c588e04, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrPickupTossState(0);
  }
  return ELdrPickupTossState(value);
}

ELdrPlayAcquiredEffects LdrToEnum_PlayAcquiredEffects(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x67a08baa, 1},
      {0x78ff44ec, 2},
      {0x95c22d91, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrPlayAcquiredEffects(0);
  }
  return ELdrPlayAcquiredEffects(value);
}

ELdrPlayerIndex LdrToEnum_PlayerIndex(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0xdd7847ae, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 1)) {
    return ELdrPlayerIndex(0);
  }
  return ELdrPlayerIndex(value);
}

ELdrPlayerMorphBallStateMP1 LdrToEnum_PlayerMorphBallStateMP1(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x5b561c97, 3},
      {0xecb0cf1f, 0},
      {0xf9e6326b, 1},
      {0xfaae721f, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrPlayerMorphBallStateMP1(0);
  }
  return ELdrPlayerMorphBallStateMP1(value);
}

ELdrPlayerSubWeapon LdrToEnum_PlayerSubWeapon(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0633341e, 0},
      {0x13c15416, 3},
      {0x64b002dc, 1},
      {0x79fb451a, 2},
      {0x7c5dba0e, 4},
      {0x94027be9, 5},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrPlayerSubWeapon(1);
  }
  return ELdrPlayerSubWeapon(value);
}

ELdrPlayerVisorMP1 LdrToEnum_PlayerVisorMP1(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x2c95bb8d, 1},
      {0x6fcca46d, 2},
      {0x98ff7e5f, 0},
      {0xa6ada97b, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrPlayerVisorMP1(0);
  }
  return ELdrPlayerVisorMP1(value);
}

ELdrPositionOffsetType LdrToEnum_PositionOffsetType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x5bd91a4c, 5},
      {0x5d1b268c, 0},
      {0x5d64c83f, 2},
      {0x60289def, 3},
      {0xeb240000, 1},
      {0xf4b97bfa, 4},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrPositionOffsetType(0);
  }
  return ELdrPositionOffsetType(value);
}

ELdrPosture LdrToEnum_Posture(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x01762d98, 8},
      {0x161faeb3, 1},
      {0x18c700c1, 6},
      {0x5e175ef2, 4},
      {0xa06961d4, 5},
      {0xa12964cf, 0},
      {0xb45ed32f, 7},
      {0xdfec0e1a, 2},
      {0xf104ca27, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 9)) {
    return ELdrPosture(0);
  }
  return ELdrPosture(value);
}

ELdrPresetCollisionFilter LdrToEnum_PresetCollisionFilter(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0956f6a3, 1},
      {0x3618aaea, 4},
      {0x5e07b492, 5},
      {0x618abc56, 2},
      {0x7e69457d, 0},
      {0xe8f95a21, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrPresetCollisionFilter(0);
  }
  return ELdrPresetCollisionFilter(value);
}

ELdrProductionWorkStageEnum LdrToEnum_ProductionWorkStageEnum(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x56a08354, 2},
      {0x6828457a, 3},
      {0x9a0233b2, 0},
      {0xa6d588b5, 4},
      {0xd699a72d, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrProductionWorkStageEnum(0);
  }
  return ELdrProductionWorkStageEnum(value);
}

ELdrProjectileCollisionEntityTypeFilter LdrToEnum_ProjectileCollisionEntityTypeFilter(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x2b463aa4, 2},
      {0x5d2b46d7, 1},
      {0x5e771522, 4},
      {0xa4b64c53, 0},
      {0xe2cc16bc, 5},
      {0xf921f854, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrProjectileCollisionEntityTypeFilter(0);
  }
  return ELdrProjectileCollisionEntityTypeFilter(value);
}

ELdrProjectileLaunchDirection LdrToEnum_ProjectileLaunchDirection(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x1f639f4a, 0},
      {0x25262061, 3},
      {0x2acea9f2, 12},
      {0x3993549f, 1},
      {0x5f04c046, 8},
      {0x87106db2, 5},
      {0x8a99ab5d, 10},
      {0xbf809a0a, 11},
      {0xca1c9712, 9},
      {0xdab18043, 4},
      {0xf4e2afcc, 7},
      {0xf4e74a86, 2},
      {0xf9cdd384, 6},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 13)) {
    return ELdrProjectileLaunchDirection(0);
  }
  return ELdrProjectileLaunchDirection(value);
}

ELdrProjectileLaunchDirectionSpace LdrToEnum_ProjectileLaunchDirectionSpace(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x7ecff9a4, 3},
      {0x80cbd010, 0},
      {0x93900c43, 2},
      {0xd90270d8, 4},
      {0xf8775465, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrProjectileLaunchDirectionSpace(0);
  }
  return ELdrProjectileLaunchDirectionSpace(value);
}

ELdrProjectileLauncherTargetInaccuracy LdrToEnum_ProjectileLauncherTargetInaccuracy(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x06a4e280, 0},
      {0x45559e4a, 2},
      {0x7efca893, 3},
      {0x93565550, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrProjectileLauncherTargetInaccuracy(0);
  }
  return ELdrProjectileLauncherTargetInaccuracy(value);
}

ELdrProjectileOrientation LdrToEnum_ProjectileOrientation(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x48e3b12d, 1},
      {0x816fe91b, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrProjectileOrientation(0);
  }
  return ELdrProjectileOrientation(value);
}

ELdrProjectileOrientationDirection LdrToEnum_ProjectileOrientationDirection(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x09f56f39, 0},
      {0x5db53abf, 2},
      {0xbedb3099, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrProjectileOrientationDirection(2);
  }
  return ELdrProjectileOrientationDirection(value);
}

ELdrProjectilePhysicsTargetCalculatedValue LdrToEnum_ProjectilePhysicsTargetCalculatedValue(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x16db42fa, 2},
      {0x2f6b109a, 1},
      {0x3b1814a3, 4},
      {0xdde58284, 0},
      {0xed4e681a, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrProjectilePhysicsTargetCalculatedValue(2);
  }
  return ELdrProjectilePhysicsTargetCalculatedValue(value);
}

ELdrProjectilePhysicsTargetType LdrToEnum_ProjectilePhysicsTargetType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x07bb4dfe, 4},
      {0x35b38c2b, 3},
      {0x37364263, 9},
      {0x38118d46, 7},
      {0x8e02c2bd, 8},
      {0x90c33bce, 2},
      {0xaad2a32a, 1},
      {0xb487dd88, 0},
      {0xce5448f7, 6},
      {0xf682acbb, 5},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 10)) {
    return ELdrProjectilePhysicsTargetType(1);
  }
  return ELdrProjectilePhysicsTargetType(value);
}

ELdrProjectileSplineSpace LdrToEnum_ProjectileSplineSpace(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x30c39271, 0},
      {0x58f39203, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrProjectileSplineSpace(0);
  }
  return ELdrProjectileSplineSpace(value);
}

ELdrProjectileSplineTargetType LdrToEnum_ProjectileSplineTargetType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x1a8dde8a, 0},
      {0x80043d46, 1},
      {0xfc0b9025, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrProjectileSplineTargetType(1);
  }
  return ELdrProjectileSplineTargetType(value);
}

ELdrRadialForceConstraintPlane LdrToEnum_RadialForceConstraintPlane(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x5f5d9e5c, 0},
      {0x67cc9a89, 2},
      {0x84d15977, 3},
      {0x8bf2a4a2, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrRadialForceConstraintPlane(0);
  }
  return ELdrRadialForceConstraintPlane(value);
}

ELdrRadiusDamageTest LdrToEnum_RadiusDamageTest(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x88380f97, 0},
      {0xa8207d01, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrRadiusDamageTest(1);
  }
  return ELdrRadiusDamageTest(value);
}

ELdrRealNumberFunctionType LdrToEnum_RealNumberFunctionType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x758a9e56, 3},
      {0x90069a9c, 2},
      {0xae6328a2, 0},
      {0xbfdda370, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrRealNumberFunctionType(0);
  }
  return ELdrRealNumberFunctionType(value);
}

ELdrReceiveDecal LdrToEnum_ReceiveDecal(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x32b806f6, 0},
      {0x982de9f6, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrReceiveDecal(0);
  }
  return ELdrReceiveDecal(value);
}

ELdrReceiveShadowDecal_MP1Enum LdrToEnum_ReceiveShadowDecal_MP1Enum(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0c2b841a, 1},
      {0x1d3dd88e, 2},
      {0x6f41d88b, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrReceiveShadowDecal_MP1Enum(0);
  }
  return ELdrReceiveShadowDecal_MP1Enum(value);
}

ELdrRelationalOperator LdrToEnum_RelationalOperator(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x3f8f7b62, 1},
      {0x59534f05, 0},
      {0x69c1df15, 5},
      {0xca3c59fc, 4},
      {0xe68748f3, 3},
      {0xf156ed56, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrRelationalOperator(0);
  }
  return ELdrRelationalOperator(value);
}

ELdrRelayConditional_ArithmeticTest LdrToEnum_RelayConditional_ArithmeticTest(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x355178ae, 7},
      {0x4dbbd1d3, 6},
      {0x761ec84a, 3},
      {0xab995a55, 4},
      {0xb9300091, 2},
      {0xceb7cbc6, 5},
      {0xcf3424e3, 1},
      {0xdf08310f, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 8)) {
    return ELdrRelayConditional_ArithmeticTest(0);
  }
  return ELdrRelayConditional_ArithmeticTest(value);
}

ELdrRelayConditional_BooleanTest LdrToEnum_RelayConditional_BooleanTest(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x51281500, 2},
      {0x7805c47e, 1},
      {0x853d1f05, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrRelayConditional_BooleanTest(0);
  }
  return ELdrRelayConditional_BooleanTest(value);
}

ELdrRelayConditional_Input LdrToEnum_RelayConditional_Input(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x1a377bcd, 5},
      {0x2f20343b, 9},
      {0x3e631196, 0},
      {0x45cba273, 6},
      {0x4bf1377b, 1},
      {0x526e5e7b, 3},
      {0x6677c796, 4},
      {0x6bb41602, 2},
      {0x8a15f883, 10},
      {0x916e557e, 7},
      {0xf7c0eee1, 8},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 11)) {
    return ELdrRelayConditional_Input(0);
  }
  return ELdrRelayConditional_Input(value);
}

ELdrRelayConditional_ProductionFlags LdrToEnum_RelayConditional_ProductionFlags(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x684c6e33, 5},
      {0x98ab24ad, 0},
      {0xb3fe20e4, 3},
      {0xd42ad2f8, 1},
      {0xdc9bb990, 4},
      {0xfb1e2118, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrRelayConditional_ProductionFlags(0);
  }
  return ELdrRelayConditional_ProductionFlags(value);
}

ELdrRenderGroupType LdrToEnum_RenderGroupType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x43bc4b7f, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 1)) {
    return ELdrRenderGroupType(0);
  }
  return ELdrRenderGroupType(value);
}

ELdrRenderTargetScene LdrToEnum_RenderTargetScene(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x90130085, 1},
      {0x986d766d, 2},
      {0xf6eeb57b, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrRenderTargetScene(0);
  }
  return ELdrRenderTargetScene(value);
}

ELdrResponse LdrToEnum_Response(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x30dfeb5c, 1},
      {0x8fac639f, 0},
      {0xd1f67cb5, 3},
      {0xd74466f3, 5},
      {0xe69c7133, 2},
      {0xe9bc7d6e, 4},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrResponse(0);
  }
  return ELdrResponse(value);
}

ELdrRetronomePulseType LdrToEnum_RetronomePulseType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x072724b1, 49},
      {0x0b0c8208, 53},
      {0x12ed3882, 65},
      {0x134e5d41, 66},
      {0x161a0b5f, 3},
      {0x1a140c45, 18},
      {0x20114456, 44},
      {0x2175d30c, 58},
      {0x22307c13, 11},
      {0x22e3b52b, 52},
      {0x267eab42, 37},
      {0x2761e010, 9},
      {0x2842d530, 7},
      {0x2eff7e93, 48},
      {0x350f86d6, 34},
      {0x367284b8, 51},
      {0x40af2f0e, 14},
      {0x40c55151, 1},
      {0x419aca22, 42},
      {0x48426e7b, 16},
      {0x49a1b2a2, 13},
      {0x4a91e57a, 6},
      {0x4b0d3bf8, 0},
      {0x4ea75377, 22},
      {0x5054016f, 57},
      {0x527f9b09, 33},
      {0x5adfe429, 41},
      {0x677bb0ad, 31},
      {0x687aeea7, 35},
      {0x6c99c7f5, 59},
      {0x6fb0c9c1, 40},
      {0x7007b6c3, 60},
      {0x7233bcd6, 55},
      {0x78a63528, 45},
      {0x7a26a242, 47},
      {0x84401225, 10},
      {0x8adff3e5, 63},
      {0x9076ec67, 5},
      {0x9315b6fb, 4},
      {0x944e4a04, 24},
      {0x9fb8d243, 32},
      {0xa102ed6e, 21},
      {0xac1b277a, 61},
      {0xacd362d2, 56},
      {0xb30ab34c, 43},
      {0xbbe5bfe5, 46},
      {0xbe66d83a, 20},
      {0xc113ed48, 19},
      {0xc459791a, 26},
      {0xcb6514cf, 30},
      {0xd154a5db, 2},
      {0xd271d4ad, 64},
      {0xd8826d22, 17},
      {0xd9854a16, 8},
      {0xd99ef73e, 12},
      {0xdb7a95f4, 15},
      {0xe0615362, 36},
      {0xe4119a45, 28},
      {0xe4b2b707, 38},
      {0xe520ec0e, 50},
      {0xe70bd174, 62},
      {0xef3f8c00, 25},
      {0xf053c9c9, 29},
      {0xf3d9f290, 23},
      {0xf4008714, 39},
      {0xf716d07f, 27},
      {0xfb13b4d3, 54},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 67)) {
    return ELdrRetronomePulseType(0);
  }
  return ELdrRetronomePulseType(value);
}

ELdrReverbEarlyMode LdrToEnum_ReverbEarlyMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x1b7c8145, 4},
      {0x55c96a51, 1},
      {0xa2e16f9b, 0},
      {0xac2ec09d, 2},
      {0xe2c981d6, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrReverbEarlyMode(0);
  }
  return ELdrReverbEarlyMode(value);
}

ELdrReverbLateMode LdrToEnum_ReverbLateMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x6c403e75, 5},
      {0x89a7fef1, 4},
      {0x98f4dddf, 2},
      {0xa4d37043, 1},
      {0xf7753156, 3},
      {0xfb7cca29, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrReverbLateMode(5);
  }
  return ELdrReverbLateMode(value);
}

ELdrRotationOrder LdrToEnum_RotationOrder(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x49ec61c5, 1},
      {0xa389fd1d, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrRotationOrder(0);
  }
  return ELdrRotationOrder(value);
}

ELdrScanStateEventMP1 LdrToEnum_ScanStateEventMP1(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x88e60ea4, 1},
      {0x8b261938, 2},
      {0x9f090a65, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrScanStateEventMP1(0);
  }
  return ELdrScanStateEventMP1(value);
}

ELdrScreenShotType LdrToEnum_ScreenShotType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x8618e5d9, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 1)) {
    return ELdrScreenShotType(0);
  }
  return ELdrScreenShotType(value);
}

ELdrScriptedMotionCoordinateSpace LdrToEnum_ScriptedMotionCoordinateSpace(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x3bfdf9d8, 1},
      {0x4c9fd435, 2},
      {0xbee28dc0, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrScriptedMotionCoordinateSpace(0);
  }
  return ELdrScriptedMotionCoordinateSpace(value);
}

ELdrScriptedMotionDirection LdrToEnum_ScriptedMotionDirection(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x15c026a5, 1},
      {0x8d7fd103, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrScriptedMotionDirection(0);
  }
  return ELdrScriptedMotionDirection(value);
}

ELdrScriptedMotionMovedObjects LdrToEnum_ScriptedMotionMovedObjects(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0230b2b2, 1},
      {0x6e4df0e5, 2},
      {0x89c38895, 3},
      {0xb0d25345, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrScriptedMotionMovedObjects(0);
  }
  return ELdrScriptedMotionMovedObjects(value);
}

ELdrScriptedMotionReachedTimeDirection LdrToEnum_ScriptedMotionReachedTimeDirection(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x2f42c885, 0},
      {0x39417106, 2},
      {0x6862efa8, 1},
      {0x74b37b2f, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrScriptedMotionReachedTimeDirection(0);
  }
  return ELdrScriptedMotionReachedTimeDirection(value);
}

ELdrScriptedMotionRelativeAxis LdrToEnum_ScriptedMotionRelativeAxis(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x59944d23, 2},
      {0x64e1c8ea, 1},
      {0xcfa61f79, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrScriptedMotionRelativeAxis(0);
  }
  return ELdrScriptedMotionRelativeAxis(value);
}

ELdrScriptedMotionTarget LdrToEnum_ScriptedMotionTarget(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x6c24a5ed, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 1)) {
    return ELdrScriptedMotionTarget(0);
  }
  return ELdrScriptedMotionTarget(value);
}

ELdrSequenceRhythm LdrToEnum_SequenceRhythm(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x16ebd02c, 8},
      {0x71691857, 3},
      {0x7e24d55a, 4},
      {0x8f4a72b4, 7},
      {0xa088eaa6, 2},
      {0xb4856fdc, 5},
      {0xeb06d2aa, 6},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 7)) {
    return ELdrSequenceRhythm(8);
  }
  return ELdrSequenceRhythm(value);
}

ELdrSetTimeWithOffsetBase LdrToEnum_SetTimeWithOffsetBase(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x223ae1d2, 2},
      {0x2e423035, 0},
      {0x74f00b11, 3},
      {0xe6c0390e, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrSetTimeWithOffsetBase(0);
  }
  return ELdrSetTimeWithOffsetBase(value);
}

ELdrShadowMapCascadeCount LdrToEnum_ShadowMapCascadeCount(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x1822d994, 1},
      {0x2bdd2c43, 3},
      {0x4847c779, 2},
      {0xaf1d7936, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrShadowMapCascadeCount(3);
  }
  return ELdrShadowMapCascadeCount(value);
}

ELdrShadowMapCullMode LdrToEnum_ShadowMapCullMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x155d6264, 2},
      {0x1b2b371c, 1},
      {0x7269a523, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrShadowMapCullMode(2);
  }
  return ELdrShadowMapCullMode(value);
}

ELdrShadowTextureResolution LdrToEnum_ShadowTextureResolution(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x07572677, 4},
      {0x0c905fee, 2},
      {0x437a5be0, 3},
      {0x9bf23f85, 0},
      {0xc7d72939, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrShadowTextureResolution(4);
  }
  return ELdrShadowTextureResolution(value);
}

ELdrSidescrollTrackingPriority LdrToEnum_SidescrollTrackingPriority(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x1d4ebe77, 3},
      {0x7cf3c55f, 2},
      {0x95a253cb, 1},
      {0xfa36722e, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrSidescrollTrackingPriority(0);
  }
  return ELdrSidescrollTrackingPriority(value);
}

ELdrSlotSelectType LdrToEnum_SlotSelectType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0xa064d838, 1},
      {0xcc4f4662, 0},
      {0xd7802631, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrSlotSelectType(0);
  }
  return ELdrSlotSelectType(value);
}

ELdrSoundRoutingMode LdrToEnum_SoundRoutingMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x1305f5b2, 4},
      {0x37e2bafd, 1},
      {0x7ddddb48, 2},
      {0x8de349ac, 0},
      {0xdacedb17, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrSoundRoutingMode(4);
  }
  return ELdrSoundRoutingMode(value);
}

ELdrSpawnType LdrToEnum_SpawnType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x8ccd2141, 0},
      {0x9ca64951, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrSpawnType(0);
  }
  return ELdrSpawnType(value);
}

ELdrSplineAdvancementDirection LdrToEnum_SplineAdvancementDirection(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x50690788, 1},
      {0x96479d6f, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrSplineAdvancementDirection(1);
  }
  return ELdrSplineAdvancementDirection(value);
}

ELdrSplineRebuildOption LdrToEnum_SplineRebuildOption(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x6f24ba08, 1},
      {0xc7c21c1f, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrSplineRebuildOption(0);
  }
  return ELdrSplineRebuildOption(value);
}

ELdrSplineTargetType LdrToEnum_SplineTargetType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x05ce2be0, 4},
      {0x6996ffa3, 6},
      {0xb9ffd51b, 0},
      {0xd4a3d919, 3},
      {0xf6e09f04, 2},
      {0xfdd1b39b, 5},
      {0xfe1f1ce4, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 7)) {
    return ELdrSplineTargetType(0);
  }
  return ELdrSplineTargetType(value);
}

ELdrSplineType LdrToEnum_SplineType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x28745cd7, 1},
      {0x69eea715, 4},
      {0xb13635d6, 2},
      {0xb7ec7a51, 0},
      {0xd963888d, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrSplineType(0);
  }
  return ELdrSplineType(value);
}

ELdrSurfaceInputBehaviorType LdrToEnum_SurfaceInputBehaviorType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x4fa106db, 0},
      {0x97bc367d, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrSurfaceInputBehaviorType(0);
  }
  return ELdrSurfaceInputBehaviorType(value);
}

ELdrTeamAIAction LdrToEnum_TeamAIAction(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x013e1db7, 10},
      {0x1a5371ae, 1},
      {0x2798e626, 4},
      {0x764307c1, 2},
      {0xac258869, 9},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 5)) {
    return ELdrTeamAIAction(1);
  }
  return ELdrTeamAIAction(value);
}

ELdrTerrainAlignmentRotationTarget LdrToEnum_TerrainAlignmentRotationTarget(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x28d7a91f, 0},
      {0x8cc48fae, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrTerrainAlignmentRotationTarget(0);
  }
  return ELdrTerrainAlignmentRotationTarget(value);
}

ELdrTerrainAlignmentSurfaceType LdrToEnum_TerrainAlignmentSurfaceType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x80d0be65, 0},
      {0xdc193de2, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrTerrainAlignmentSurfaceType(0);
  }
  return ELdrTerrainAlignmentSurfaceType(value);
}

ELdrTerrainLODMeshExtent LdrToEnum_TerrainLODMeshExtent(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x21724fb9, 6},
      {0x52a9f39d, 1},
      {0x849c9de5, 3},
      {0x90556b2e, 2},
      {0x91363e74, 4},
      {0xe33540b3, 5},
      {0xfbfd48c4, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 7)) {
    return ELdrTerrainLODMeshExtent(4);
  }
  return ELdrTerrainLODMeshExtent(value);
}

ELdrTextPaneJustHorz LdrToEnum_TextPaneJustHorz(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x410873f7, 0},
      {0x745be276, 2},
      {0xe02dd896, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrTextPaneJustHorz(0);
  }
  return ELdrTextPaneJustHorz(value);
}

ELdrTextPaneJustVert LdrToEnum_TextPaneJustVert(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0c203375, 1},
      {0x1170d353, 0},
      {0x784cb6b1, 2},
      {0xbbc9c3d8, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrTextPaneJustVert(1);
  }
  return ELdrTextPaneJustVert(value);
}

ELdrTextPaneSourceTypes LdrToEnum_TextPaneSourceTypes(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x17b70b5d, 2},
      {0x282e5c61, 4},
      {0x2dbc223d, 14},
      {0x322c50d7, 5},
      {0x33c74df7, 9},
      {0x42789135, 11},
      {0x45108bbb, 7},
      {0x631a42c9, 13},
      {0x8d3d114d, 0},
      {0x919418fb, 3},
      {0x9983fb4c, 12},
      {0xc16fb0f9, 6},
      {0xcedc36c2, 10},
      {0xd74170a4, 1},
      {0xebb11bce, 8},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 15)) {
    return ELdrTextPaneSourceTypes(0);
  }
  return ELdrTextPaneSourceTypes(value);
}

ELdrTimerStopwatchEndBehavior LdrToEnum_TimerStopwatchEndBehavior(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x6ef88253, 2},
      {0xe5fdf978, 0},
      {0xf1b170da, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrTimerStopwatchEndBehavior(0);
  }
  return ELdrTimerStopwatchEndBehavior(value);
}

ELdrTouchBoundsSource LdrToEnum_TouchBoundsSource(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x04b81516, 0},
      {0x34cd6d44, 1},
      {0x4a40a36c, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrTouchBoundsSource(0);
  }
  return ELdrTouchBoundsSource(value);
}

ELdrTriggerProgressionType LdrToEnum_TriggerProgressionType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0d725ef7, 2},
      {0x46b46bff, 1},
      {0xdca1e3cc, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrTriggerProgressionType(0);
  }
  return ELdrTriggerProgressionType(value);
}

ELdrTutorialTypes LdrToEnum_TutorialTypes(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x6324c38b, 3},
      {0x714bea9c, 1},
      {0x96a66f52, 2},
      {0xee8f6b5c, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrTutorialTypes(0);
  }
  return ELdrTutorialTypes(value);
}

ELdrUIBoundingType LdrToEnum_UIBoundingType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x0015982d, 2},
      {0xad00ad6b, 3},
      {0xf7f18ffe, 1},
      {0xfc69dad8, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrUIBoundingType(0);
  }
  return ELdrUIBoundingType(value);
}

ELdrUIMenuScrollType LdrToEnum_UIMenuScrollType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0xba363933, 0},
      {0xd8e8bb80, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrUIMenuScrollType(0);
  }
  return ELdrUIMenuScrollType(value);
}

ELdrUITouchProcess LdrToEnum_UITouchProcess(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0xc129581b, 2},
      {0xd120e569, 0},
      {0xddeccf49, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrUITouchProcess(0);
  }
  return ELdrUITouchProcess(value);
}

ELdrUIWidgetAction LdrToEnum_UIWidgetAction(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x055cbde7, 6},
      {0x1c44ed45, 0},
      {0x5b3d0485, 2},
      {0x6aefcde6, 1},
      {0xa7f95ac8, 4},
      {0xcde76da1, 5},
      {0xf9027d46, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 7)) {
    return ELdrUIWidgetAction(0);
  }
  return ELdrUIWidgetAction(value);
}

ELdrUIWidgetState LdrToEnum_UIWidgetState(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x16779537, 2},
      {0x16790231, 0},
      {0x7cf6456a, 4},
      {0x984a534d, 5},
      {0xd1a11d7f, 3},
      {0xec25db43, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 6)) {
    return ELdrUIWidgetState(0);
  }
  return ELdrUIWidgetState(value);
}

ELdrVertexAnimationPlayDirection LdrToEnum_VertexAnimationPlayDirection(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x14d23dfc, 0},
      {0x5232c493, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrVertexAnimationPlayDirection(0);
  }
  return ELdrVertexAnimationPlayDirection(value);
}

ELdrVertexAnimationPlayWrapMode LdrToEnum_VertexAnimationPlayWrapMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x35add035, 0},
      {0x3cbd9782, 1},
      {0x93071909, 2},
      {0xe242623e, 3},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 4)) {
    return ELdrVertexAnimationPlayWrapMode(0);
  }
  return ELdrVertexAnimationPlayWrapMode(value);
}

ELdrVisorType LdrToEnum_VisorType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x2800fdc7, 1},
      {0x7c93d034, 2},
      {0xd498df76, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrVisorType(0);
  }
  return ELdrVisorType(value);
}

ELdrVoiceSpatialParameter LdrToEnum_VoiceSpatialParameter(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x64abf4e0, 2},
      {0x6fb160a7, 3},
      {0x6ffed322, 4},
      {0x70b40baf, 6},
      {0xb31a32cf, 1},
      {0xb6108511, 5},
      {0xbc477677, 0},
      {0xdb58f6c5, 7},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 8)) {
    return ELdrVoiceSpatialParameter(0);
  }
  return ELdrVoiceSpatialParameter(value);
}

ELdrVolumetricFogFluidVisibility LdrToEnum_VolumetricFogFluidVisibility(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x4ccba47b, 2},
      {0x8d6abe91, 0},
      {0xb33d20b9, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrVolumetricFogFluidVisibility(0);
  }
  return ELdrVolumetricFogFluidVisibility(value);
}

ELdrVolumetricFogRegionMode LdrToEnum_VolumetricFogRegionMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x3f843a1a, 1},
      {0x97699d49, 2},
      {0xb002c388, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrVolumetricFogRegionMode(0);
  }
  return ELdrVolumetricFogRegionMode(value);
}

ELdrWaterSortType LdrToEnum_WaterSortType(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x1d5f7c20, 0},
      {0x266701cd, 1},
      {0xcffa68c3, 2},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrWaterSortType(0);
  }
  return ELdrWaterSortType(value);
}

ELdrWaypointSpeedInterpolationMode LdrToEnum_WaypointSpeedInterpolationMode(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x51f194bd, 2},
      {0xa335cd6c, 0},
      {0xb1d48655, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrWaypointSpeedInterpolationMode(0);
  }
  return ELdrWaypointSpeedInterpolationMode(value);
}

ELdrWindImpulseChannel LdrToEnum_WindImpulseChannel(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x124390c6, 1},
      {0x6fc9b9cd, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 2)) {
    return ELdrWindImpulseChannel(0);
  }
  return ELdrWindImpulseChannel(value);
}

ELdrWindImpulsePosition LdrToEnum_WindImpulsePosition(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0x3c1d6ec1, 0},
      {0x8d511284, 2},
      {0xd9b87a42, 1},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 3)) {
    return ELdrWindImpulsePosition(0);
  }
  return ELdrWindImpulsePosition(value);
}

ELdrWorldTypeEnum LdrToEnum_WorldTypeEnum(CInputStream& in) {
  static const SLdrEnumEntry sEntries[] = {
      {0xdbaba8ac, 0},
  };
  int value;
  if (!NScriptLoader::LdrFindEnumEntry(&value, in.ReadUint32(), sEntries, 1)) {
    return ELdrWorldTypeEnum(0);
  }
  return ELdrWorldTypeEnum(value);
}

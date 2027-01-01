#pragma once

// What the animations of a creature are told apart by. The names of the types are the game's.
namespace NCreaturePasDefs {
enum EActionType : int;
enum EAnimationState : int;
enum EAttackType : int;
enum EDespawnVariation : int;
enum EEvadeDirection : int { // the values' names are guesses
  kED_Invalid = -1,
  kED_Forward = 1,
  kED_Backward,
  kED_Left, // +x
  kED_Right,
  kED_Up,
  kED_Down,
};
enum EEvadeStrength : int { kES_Normal = 1, kES_Major }; // the values' names are guesses
enum EFidgetType : int;
enum EFlinchType : int;
enum ELandLocomotionState : int;
enum ELocomotionAnimation : int;
enum EScriptedHeckleAnimation : int;
enum EScriptedOneShotAnimation : int;
} // namespace NCreaturePasDefs

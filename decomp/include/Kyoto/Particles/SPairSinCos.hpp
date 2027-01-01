#pragma once

// A parabola's sine and cosine of an angle, times a scale. The fields' names are guesses.
struct SPairSinCos {
  static SPairSinCos Build(float radians, float scale);

  float mSin;
  float mCos;
};

// Their sum and difference: the corners of a turned square.
struct SPairSinCos_Render {
  static SPairSinCos_Render Build(float radians, float scale);

  float mSum;
  float mDifference;
};

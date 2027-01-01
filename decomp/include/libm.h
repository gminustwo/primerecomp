#pragma once

// The C library functions the game's math imports.
extern "C" {
float sinf(float);
float cosf(float);
float tanf(float);
float acosf(float);
float asinf(float);
float atan2f(float, float);
float fmodf(float, float);
float powf(float, float);
float expf(float);
float exp2f(float);
float logf(float);
float log10f(float);
float log2f(float);
float nextafterf(float, float);
double sin(double);
double cos(double);
double acos(double);
double asin(double);
double atan(double);
double tan(double);
double atan2(double, double);
double modf(double, double*);
double pow(double, double);
}

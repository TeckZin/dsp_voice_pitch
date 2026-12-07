#include "pitch.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void make_window(double *w, int N, int hamming) {
  for (int n = 0; n < N; n++)
    w[n] = hamming ? 0.54 - 0.46 * cos(2.0 * M_PI * n / (N - 1)) : 1.0;
}

void prepare_frame(const float *s, const double *w, int N, double *re,
                   double *im, int nfft) {
  double mean = 0.0;
  for (int i = 0; i < N; i++)
    mean += s[i];
  mean /= N;

  for (int i = 0; i < nfft; i++) {
    re[i] = (i < N) ? (s[i] - mean) * w[i] : 0.0;
    im[i] = 0.0;
  }
}

void power_spectrum(const double *re, const double *im, double *pw, int nfft) {
  for (int k = 0; k < nfft; k++)
    pw[k] = re[k] * re[k] + im[k] * im[k];
}

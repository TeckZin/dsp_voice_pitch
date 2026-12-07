#include "fft.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

int next_pow2(int n) {
  int p = 1;
  while (p < n)
    p <<= 1;
  return p;
}

void fft(double *re, double *im, int n, int inverse) {
  for (int i = 1, j = 0; i < n; i++) {
    int bit = n >> 1;
    for (; j & bit; bit >>= 1)
      j ^= bit;
    j ^= bit;

    if (i < j) {
      double t;
      t = re[i];
      re[i] = re[j];
      re[j] = t;
      t = im[i];
      im[i] = im[j];
      im[j] = t;
    }
  }

  for (int len = 2; len <= n; len <<= 1) {
    double ang = 2.0 * M_PI / len * (inverse ? 1 : -1);
    double wr = cos(ang), wi = sin(ang);

    for (int i = 0; i < n; i += len) {
      double cr = 1.0, ci = 0.0;

      for (int k = 0; k < len / 2; k++) {
        int a = i + k;
        int b = i + k + len / 2;

        double tr = re[b] * cr - im[b] * ci;
        double ti = re[b] * ci + im[b] * cr;

        re[b] = re[a] - tr;
        im[b] = im[a] - ti;
        re[a] += tr;
        im[a] += ti;

        double nr = cr * wr - ci * wi;
        ci = cr * wi + ci * wr;
        cr = nr;
      }
    }
  }

  if (inverse) {
    for (int i = 0; i < n; i++) {
      re[i] /= n;
      im[i] /= n;
    }
  }
}

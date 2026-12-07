#ifndef PITCH_H
#define PITCH_H

void make_window(double *w, int N, int hamming);
void prepare_frame(const float *s, const double *w, int N, double *re,
                   double *im, int nfft);
void power_spectrum(const double *re, const double *im, double *pw, int nfft);

#endif

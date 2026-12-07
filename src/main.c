#include "fft.h"
#include "output.h"
#include "pitch.h"
#include "wav.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  if (argc < 3) {
    printf(
        "Usage: %s input.wav out_prefix [frame_ms] [hop_ms] [hamming|rect]\n",
        argv[0]);
    return 1;
  }

  const char *in_path = argv[1];
  const char *prefix = argv[2];
  double frame_ms = argc > 3 ? atof(argv[3]) : 40.0;
  double hop_ms = argc > 4 ? atof(argv[4]) : 10.0;
  int hamming = argc > 5 ? strcmp(argv[5], "rect") != 0 : 1;

  Audio a;
  if (wav_read(in_path, &a) != 0)
    return 1;

  int N = (int)(frame_ms * a.fs / 1000.0 + 0.5);
  int hop = (int)(hop_ms * a.fs / 1000.0 + 0.5);
  int nfft = next_pow2(2 * N);

  if (N < 2 || hop < 1) {
    printf("Bad frame_ms/hop_ms (got %s / %s ms)\n", argc > 3 ? argv[3] : "40",
           argc > 4 ? argv[4] : "10");
    wav_free(&a);
    return 1;
  }
  if (a.n < N) {
    printf("File shorter than one frame\n");
    wav_free(&a);
    return 1;
  }
  int nframes = (int)((a.n - N) / hop) + 1;

  double *w = malloc(N * sizeof(double));
  double *re = malloc(nfft * sizeof(double));
  double *im = malloc(nfft * sizeof(double));
  double *pw = malloc(nfft * sizeof(double));

  make_window(w, N, hamming);

  FILE *fspec = open_output(prefix, "spec.csv");
  if (!fspec)
    return 1;

  for (int fi = 0; fi < nframes; fi++) {
    const float *s = a.samples + (long)fi * hop;
    double t = (fi * hop + N / 2.0) / a.fs;

    prepare_frame(s, w, N, re, im, nfft);
    fft(re, im, nfft, 0);
    power_spectrum(re, im, pw, nfft);

    write_spec_row(fspec, t, pw, nfft / 2 + 1);
  }

  fclose(fspec);

  printf("%s: fs=%d Hz, %.2f s, %d frames, N=%d, hop=%d, NFFT=%d, %s window\n",
         in_path, a.fs, (double)a.n / a.fs, nframes, N, hop, nfft,
         hamming ? "Hamming" : "rectangular");

  free(w);
  free(re);
  free(im);
  free(pw);
  wav_free(&a);
  return 0;
}

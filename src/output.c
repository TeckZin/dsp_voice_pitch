#include "output.h"
#include <math.h>

FILE *open_output(const char *prefix, const char *suffix) {
  char path[1024];
  snprintf(path, sizeof path, "%s_%s", prefix, suffix);
  FILE *f = fopen(path, "w");
  if (!f)
    perror(path);
  return f;
}

void write_spec_row(FILE *f, double t, const double *pw, int nbins) {
  fprintf(f, "%.4f", t);
  for (int k = 0; k < nbins; k++)
    fprintf(f, ",%.2f", 10.0 * log10(pw[k] + 1e-12));
  fputc('\n', f);
}

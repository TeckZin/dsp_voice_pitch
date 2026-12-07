#ifndef OUTPUT_H
#define OUTPUT_H

#include <stdio.h>

FILE *open_output(const char *prefix, const char *suffix);
void write_spec_row(FILE *f, double t, const double *pw, int nbins);

#endif

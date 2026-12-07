#ifndef WAV_H
#define WAV_H

typedef struct {
  float *samples;
  long n;
  int fs;
} Audio;

int wav_read(const char *file_path, Audio *a);
void wav_free(Audio *a);

#endif

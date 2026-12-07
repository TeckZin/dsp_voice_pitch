#include "wav.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int wav_read(const char *file_path, Audio *a) {
  FILE *f = fopen(file_path, "rb"); // "rb" = read binary
  if (!f) {
    perror(file_path);
    return -1;
  }

  char id[4];
  uint32_t size;

  fread(id, 1, 4, f);
  if (memcmp(id, "RIFF", 4) != 0) {
    printf("Not RIFF\n");
    fclose(f);
    return -1;
  }
  fread(&size, 4, 1, f);
  fread(id, 1, 4, f);
  if (memcmp(id, "WAVE", 4) != 0) {
    printf("Not WAVE\n");
    fclose(f);
    return -1;
  }

  uint16_t format = 0, channels = 0, bits = 0;
  uint32_t fs = 0;

  while (fread(id, 1, 4, f) == 4 && fread(&size, 4, 1, f) == 1) {

    if (memcmp(id, "fmt ", 4) == 0) {
      fread(&format, 2, 1, f);
      fread(&channels, 2, 1, f);
      fread(&fs, 4, 1, f);
      fseek(f, 6, SEEK_CUR);
      fread(&bits, 2, 1, f);
      fseek(f, size - 16, SEEK_CUR);
    } else if (memcmp(id, "data", 4) == 0) {
      if (bits != 16) {
        printf("Need 16-bit PCM\n");
        fclose(f);
        return -1;
      }

      long frames = size / (2 * channels);
      int16_t *raw = malloc(size);
      a->samples = malloc(frames * sizeof(float));
      fread(raw, 2, frames * channels, f);

      for (long i = 0; i < frames; i++) {
        float sum = 0;
        for (int c = 0; c < channels; c++)
          sum += raw[i * channels + c];
        a->samples[i] = sum / (channels * 32768.0f);
      }
      free(raw);

      a->n = frames;
      a->fs = fs;
      fclose(f);
      return 0;
    } else {
      fseek(f, size + (size & 1), SEEK_CUR);
    }
  }

  printf("No data chunk found\n");
  fclose(f);
  return -1;
}

void wav_free(Audio *a) {
  free(a->samples);
  a->samples = NULL;
}

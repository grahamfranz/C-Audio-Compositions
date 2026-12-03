#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SAMPLE_RATE 44100
#define PI 3.14159265358979323846

int main(int argc, char *argv[]) {
  int duration = 120;

  // RANDOM SEED
  unsigned int seed = 112427;

  // DEFAULT PARTIALS
  int partials = 40;
  float change = 120 * SAMPLE_RATE;

  // PASS IN ARGUMENTS
  if (argc > 1 && strcmp(argv[1], "--help") == 0) {
    printf("Usage: %s [seed] [partials] [duration] [change_rate]\n", argv[0]);
    return 0;
  }

  if (argc > 1)
    seed = atoi(argv[1]);
  if (argc > 2)
    partials = atoi(argv[2]);
  if (argc > 3)
    duration = atoi(argv[3]);
  if (argc > 4)
    change = atof(argv[4]) * SAMPLE_RATE;

  if (partials < 1 || partials > 10000 || duration < 1 || change < 1) {
    fprintf(stderr, "Invalid arguments.\n");
    return 1;
  }

  // USE RANDOM SEED
  srand(seed);

  // GENERATE ARRAYS AFTER ARGS
  int freqs[2][partials];
  float amps[2][partials];
  float LFOs[2][partials];

  // DECLARE FILE
  FILE *f = fopen("manysines.wav", "wb");
  if (!f)
    return 1;
  int samples = SAMPLE_RATE * duration;
  int data_size = samples * 2 * sizeof(int16_t);

  // WAV header (44 bytes)
  fwrite("RIFF", 1, 4, f);
  uint32_t size = 36 + data_size;
  fwrite(&size, 4, 1, f);
  fwrite("WAVEfmt ", 1, 8, f);

  uint32_t fmt_size = 16;
  uint16_t format = 1;
  uint16_t channels = 2;
  uint32_t rate = SAMPLE_RATE;
  uint32_t byte_rate = SAMPLE_RATE * 2 * 2;
  uint16_t bits = 16;
  uint16_t align = 2 * 2;

  fwrite(&fmt_size, 4, 1, f);
  fwrite(&format, 2, 1, f);
  fwrite(&channels, 2, 1, f);
  fwrite(&rate, 4, 1, f);
  fwrite(&byte_rate, 4, 1, f);
  fwrite(&align, 2, 1, f);
  fwrite(&bits, 2, 1, f);
  fwrite("data", 1, 4, f);
  fwrite(&data_size, 4, 1, f);

  // RAW SAMPLE GENERATION
  float *samplel = calloc(samples, sizeof(float));
  float *sampler = calloc(samples, sizeof(float));

  if (!samplel || !sampler)
    return 1;

  float peak = 0.0;

  for (int i = 0; i < samples; i++) {
    double t = (double)i / SAMPLE_RATE;

    // GENERATE RANDOM PARTIALS EVERY CHANGE SAMPLES
    if (i % (int)change == 0) {
      for (int k = 0; k < partials; k++) {
        freqs[0][k] = (rand() % 22030 + 20);
        freqs[1][k] = (rand() % 22030 + 20);

        LFOs[0][k] = (rand() % 32767) / 65535.0;
        LFOs[1][k] = (rand() % 32767) / 65535.0;
      }
    }
    // CALCULATE AMPS AT SLOWER RATE
    if (i % 64 == 0) {
      for (int j = 0; j < partials; j++) {
        amps[0][j] = (((sin(2.0 * PI * LFOs[0][j] * t) + 1) / 2) / partials);
        amps[1][j] = (((sin(2.0 * PI * LFOs[1][j] * t) + 1) / 2) / partials);
      }
    }
    // CALCULATE PER SAMPLE
    for (int j = 0; j < partials; j++) {

      samplel[i] += sin(2.0 * PI * freqs[0][j] * t) * amps[0][j];
      sampler[i] += sin(2.0 * PI * freqs[1][j] * t) * amps[1][j];
    }

    if (fabs(samplel[i]) > peak)
      peak = fabs(samplel[i]);
    if (fabs(sampler[i]) > peak)
      peak = fabs(sampler[i]);
  }

  // CALCULATE GAIN, CONVERT TO 16-BIT, INTERLEAVE L/R
  float gain = 0.99 / peak;
  int16_t *out = malloc(samples * 2 * sizeof(int16_t));
  if (!out)
    return 1;

  for (int i = 0; i < samples; i++) {
    out[2 * i] = (int16_t)(samplel[i] * gain * 32767);
    out[2 * i + 1] = (int16_t)(sampler[i] * gain * 32767);
  }
  fwrite(out, sizeof(int16_t), samples * 2, f);
  free(out);

  fclose(f);
  free(samplel);
  free(sampler);
  return 0;
}

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SAMPLE_RATE 44100

struct beats {
  bool start;
  int position;
  int length;
  float *enginel;
  float *enginer;
  uint8_t beat[16];
  int *pattern;
  int intbeat;
  int *otherbeats;
};

// FUNCTION DECLARATIONS
void inttobinary(int n, uint8_t *bits) {
  for (int i = 0; i < 16; i++)
    bits[i] = (n >> (15 - i)) & 1;
}

int similarity(int beata, int beatb) {
  int weights[16] = {4, 1, 3, 2, 3, 1, 3, 2, 3, 1, 3, 2, 2, 1, 2, 2};
  uint8_t a[16];
  uint8_t b[16];
  inttobinary(beata, a);
  inttobinary(beatb, b);

  int distance = 0;
  for (int i = 0; i < 16; i++) {
    if (a[i] != b[i]) {
      distance += weights[i];
    }
  }
  int numeric_distance = abs(beatb - beata);

  return distance * 65536 + numeric_distance;
}

float costasl[508];
float costasr[508];
float bincostasl[256];
float bincostasr[256];
void generatecostas() {
  int p = 1;
  for (int i = 0; i < 508; i++) {
    costasl[i] = (p / 254.5f) - 1;
    p = (p * 3) % 509;
  }
  p = 1;
  for (int i = 0; i < 508; i++) {
    costasr[i] = (p / 254.5f) - 1;
    p = (p * 2) % 509;
  }
  p = 1;
  for (int i = 0; i < 256; i++) {

    bincostasl[i] = p <= 128 ? 0.5f : -0.5f;
    p = (p * 3) % 257;
  }
  p = 1;
  for (int i = 0; i < 256; i++) {

    bincostasr[i] = p <= 128 ? 0.5f : -0.5f;
    p = (p * 5) % 257;
  }
}

float beatstab(struct beats *in, bool lr) {
  if (in->start) {
    if (in->position < in->length) {
      if (lr == 0) {
        return in->enginel[in->position];
      } else {
        return in->enginer[in->position++];
      }
    } else {
    }

    in->start = false;
    in->position = 0;
  }

  return 0;
}

// GENERATES A TABLE OF EVERY VALUE SORTED BY SIMILARITY

typedef struct {
  int beat;
  float similarity;
} BeatSimilarity;

BeatSimilarity kickdistance[65536];
BeatSimilarity snaredistance[65536];
BeatSimilarity hatdistance[65536];

int compare_ints(const void *a, const void *b) {
  BeatSimilarity *x = (BeatSimilarity *)a;
  BeatSimilarity *y = (BeatSimilarity *)b;

  return (x->similarity > y->similarity) - (x->similarity < y->similarity);
}

void similaritytable(int beat, BeatSimilarity *distance) {
  for (int i = 0; i <= 65535; i++) {
    distance[i].beat = i;
    distance[i].similarity = similarity(beat, i);
  }
  qsort(distance, 65536, sizeof(BeatSimilarity), compare_ints);
}

float patterncalc(struct beats *in, int bars, BeatSimilarity *distance,
                  int skip) {
  in->pattern[0] = 0;
  in->otherbeats[0] = in->intbeat;

  for (int i = 1; i < bars; i++) {
    int x = rand() % 3;
    if (x == 1) {
      in->pattern[i] = in->pattern[i - 1] + 1;
    } else if (x == 2) {
      if (in->pattern[i - 1] > 0) {
        in->pattern[i] = in->pattern[i - 1] - 1;

      } else {
        in->pattern[i] = in->pattern[i - 1] + 1;
      }
    } else {
      in->pattern[i] = in->pattern[i - 1];
    }
    similaritytable(in->otherbeats[i - 1], distance);
    int idc = skip * in->pattern[i];
    if (idc > 65535)
      idc = 65535;
    in->otherbeats[i] = distance[idc].beat;
  }

  return 0;
}
int main(int argc, char *argv[]) {
  generatecostas();

  float tempo = 120;

  int duration = 120;
  int skip = 5;

  // RANDOM SEED
  unsigned int seed = 11222447;

  int bars = 8;

  struct beats kick = {.start = false,
                       .length = 4,
                       .enginel = (float[]){1, 0, -1, 0},
                       .enginer = (float[]){0, 1, 0, -1},
                       .position = 0,
                       .intbeat = 7445};

  struct beats snare = {.start = false,
                        .length = 508,
                        .enginel = costasl,
                        .enginer = costasr,
                        .position = 0,
                        .intbeat = 1005};

  struct beats hat = {.start = false,
                      .length = 256,
                      .enginel = bincostasl,
                      .enginer = bincostasr,
                      .position = 0,
                      .intbeat = 14556};

  // PASS IN ARGUMENTS
  if (argc > 1 && strcmp(argv[1], "--help") == 0) {
    printf("Usage: %s [seed] [tempo] [duration] [bars] [skip] [kick.intbeat] "
           "[snare.intbeat] [hat.intbeat]\n",
           argv[0]);
    return 0;
  }

  if (argc > 1)
    seed = atoi(argv[1]);
  if (argc > 2)
    tempo = atoi(argv[2]);
  if (argc > 3)
    duration = atoi(argv[3]);
  if (argc > 4)
    bars = atof(argv[4]);
  if (argc > 5)
    skip = atof(argv[5]) <= 65535 ? atof(argv[5]) : 65535;
  if (argc > 6)
    kick.intbeat = atof(argv[6]);
  if (argc > 7)
    snare.intbeat = atof(argv[7]);
  if (argc > 8)
    hat.intbeat = atof(argv[8]);

  if (tempo < 1 || tempo > 10000 || duration < 1 || bars < 1 || skip < 1 ||
      kick.intbeat < 0 || kick.intbeat > 65535 || snare.intbeat < 0 ||
      snare.intbeat > 65535 || hat.intbeat < 0 || hat.intbeat > 65535) {
    fprintf(stderr, "Invalid arguments.\n");
    return 1;
  }

  kick.otherbeats = malloc(bars * sizeof(int));
  snare.otherbeats = malloc(bars * sizeof(int));
  hat.otherbeats = malloc(bars * sizeof(int));
  kick.pattern = malloc(bars * sizeof(int));
  snare.pattern = malloc(bars * sizeof(int));
  hat.pattern = malloc(bars * sizeof(int));

  if (!kick.otherbeats || !snare.otherbeats || !hat.otherbeats ||
      !kick.pattern || !snare.pattern || !hat.pattern) {
    fprintf(stderr, "Out of memory.\n");
    return 1;
  }

  int step = round(((SAMPLE_RATE / (tempo / 60)) / 4));
  // USE RANDOM SEED
  srand(seed);

  // CALCULATE PATTERNS
  patterncalc(&kick, bars, kickdistance, skip);
  patterncalc(&snare, bars, snaredistance, skip);
  patterncalc(&hat, bars, hatdistance, skip);

  // DECLARE FILE
  FILE *f = fopen("treebeats.wav", "wb");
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
  int s = 0;
  int b = 0;
  for (int i = 0; i < samples; i++) {

    if (i % step == 0) {
      s = (i / step) % 16;
      if (s == 0) {
        inttobinary(kick.otherbeats[b % bars], kick.beat);
        inttobinary(snare.otherbeats[b % bars], snare.beat);
        inttobinary(hat.otherbeats[b % bars], hat.beat);

        b++;
      }
      // linear drumming: one voice per step
      if (kick.beat[s] == 1) {
        kick.start = true;
        kick.position = 0;
      } else if (snare.beat[s] == 1) {
        snare.start = true;
        snare.position = 0;
      } else if (hat.beat[s] == 1) {
        hat.start = true;
        hat.position = 0;
      }
    }

    // CALCULATE PER SAMPLE
    samplel[i] += beatstab(&kick, 0) + beatstab(&snare, 0) + beatstab(&hat, 0);
    sampler[i] += beatstab(&kick, 1) + beatstab(&snare, 1) + beatstab(&hat, 1);

    if (fabs(samplel[i]) > peak)
      peak = fabs(samplel[i]);
    if (fabs(sampler[i]) > peak)
      peak = fabs(sampler[i]);
  }

  // CALCULATE GAIN, CONVERT TO 16-BIT, INTERLEAVE L/R
  float gain = peak > 0 ? (0.99 / peak) : 0;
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
  free(kick.pattern);
  free(kick.otherbeats);

  free(snare.pattern);
  free(snare.otherbeats);

  free(hat.pattern);
  free(hat.otherbeats);
  return 0;
}

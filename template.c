#include <stdio.h>
#include <stdint.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define DURATION 5
#define PI 3.14159265358979323846

int main(void)
{
    FILE *f = fopen("output.wav", "wb");
    if (!f) return 1;

    int samples = SAMPLE_RATE * DURATION;
    int data_size = samples * 2;

    // WAV header (44 bytes)
    fwrite("RIFF", 1, 4, f);
    uint32_t size = 36 + data_size;
    fwrite(&size, 4, 1, f);
    fwrite("WAVEfmt ", 1, 8, f);

    uint32_t fmt_size = 16;
    uint16_t format = 1;
    uint16_t channels = 1;
    uint32_t rate = SAMPLE_RATE;
    uint32_t byte_rate = SAMPLE_RATE * 2;
    uint16_t align = 2;
    uint16_t bits = 16;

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
    for (int i = 0; i < samples; i++)
    {
        double t = (double)i / SAMPLE_RATE;

        // Write your signal here
        double sample = 0.0;

        // Example: sine wave
        sample = sin(2.0 * PI * 440.0 * t);

        int16_t output = (int16_t)(sample * 32767);

        fwrite(&output, sizeof(output), 1, f);
    }

    fclose(f);
    return 0;
}

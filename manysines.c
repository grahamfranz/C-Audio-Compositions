#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include <stdlib.h>

#define SAMPLE_RATE 44100
#define DURATION 120
#define PI 3.14159265358979323846


int main(void)
{
	
    FILE *f = fopen("manysines.wav", "wb");
    if (!f) return 1;
	
    int samples = SAMPLE_RATE * DURATION;
    int data_size = samples * 2 * 2;

    // WAV header (44 bytes)
    fwrite("RIFF", 1, 4, f);
    uint32_t size = 36 + data_size;
    fwrite(&size, 4, 1, f);
    fwrite("WAVEfmt ", 1, 8, f);

    uint32_t fmt_size = 16;
    uint16_t format = 1;
    uint16_t channels = 2;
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
    
    //RANDOM SEED
    unsigned int seed = 112427;
	srand(seed);
    
    //RANDOM PARTIALS
    int partials = 200;
	int freqs[2][partials];
	float amps[2][partials];
	int center = (rand () % 11200) + 20;
	int change = 441000;
	int width = 1000;
	
    // RAW SAMPLE GENERATION
    for (int i = 0; i < samples; i++)
    {
        double t = (double)i / SAMPLE_RATE;
        
        double samplel = 0.0;
		double sampler = 0.0;
		
		//GENERATE RANDOM PARTIALS EVERY CHANGE SAMPLES
		if (i % change == 0)
		{
			for (int k = 0; k < partials; k++)
			{
				freqs[0][k] = (rand() % 22030 + 20);
				freqs[1][k] = (rand() % 22030 + 20);
				
				amps[0][k] = (rand() % 65535)/65535.0;
				amps[1][k] = (rand() % 65535)/65535.0;
				
				printf("%f, %f \n %d, %d \n", amps[0][k],amps[1][k],freqs[0][k],freqs[1][k]);
			}
		}
		
		//CALCULATE PER SAMPLE
        for (int j = 0; j < partials; j++)
		{
			samplel += sin(2.0 * PI * freqs[0][j] * t)/(partials*amps[0][j]);
			sampler += sin(2.0 * PI * freqs[1][j] * t)/(partials*amps[0][j]);
		}
		
        int16_t outputl = (int16_t)(samplel * 32767);
        int16_t outputr = (int16_t)(sampler * 32767);
        fwrite(&outputl, sizeof(outputl), 1, f);
        fwrite(&outputr, sizeof(outputr), 1, f);
    }

    fclose(f);
    return 0;
}

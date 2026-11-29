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
    
    //RANDOM SEED
    unsigned int seed = 112427;
	srand(seed);
    
    //RANDOM PARTIALS
    int partials = 8;
	int freqs[2][partials];
	float amps[2][partials];
	float LFOs[2][partials];
	int center = (rand () % 11200) + 20;
	int change = 120*SAMPLE_RATE;
	int width = 1000;
	
    // RAW SAMPLE GENERATION
    
	float *samplel = malloc(samples * sizeof(float));
	float *sampler = malloc(samples * sizeof(float));
	float peak = 0.0;
	
    for (int i = 0; i < samples; i++)
    {
        double t = (double)i / SAMPLE_RATE;
        
		//GENERATE RANDOM PARTIALS EVERY CHANGE SAMPLES
		if (i % change == 0)
		{
			for (int k = 0; k < partials; k++)
			{
				freqs[0][k] = (rand() % 22030 + 20);
				freqs[1][k] = (rand() % 22030 + 20);
				
				amps[0][k] = (rand() % 65535)/65535.0;
				amps[1][k] = (rand() % 65535)/65535.0;
				
				LFOs[0][k] = (rand() % 65535)/65535.0;
				LFOs[1][k] = (rand() % 65535)/65535.0;
				
				printf("%f, %f \n %d, %d \n", amps[0][k],amps[1][k],freqs[0][k],freqs[1][k]);
			}
		}
		
		//CALCULATE PER SAMPLE
        for (int j = 0; j < partials; j++)
		{
			amps[0][j] = (((sin(2.0 * PI * LFOs[0][j] * t)/2)+1)/partials);
			amps[1][j] = (((sin(2.0 * PI * LFOs[1][j] * t)/2)+1)/partials);
			samplel[i] += sin(2.0 * PI * freqs[0][j] * t)*amps[0][j];
			sampler[i] += sin(2.0 * PI * freqs[1][j] * t)*amps[1][j];
			
		}
		
		
		if (fabs(samplel[i]) > peak) peak = fabs(samplel[i]);
		if (fabs(sampler[i]) > peak) peak = fabs(sampler[i]);
		

	}
	
	// Calculate gain
	float gain = 0.99 / peak;
	
    for (int i = 0; i < samples; i++){
		
		int16_t outputl = (int16_t)(samplel[i] * gain * 32767);
        int16_t outputr = (int16_t)(sampler[i] * gain * 32767);
        
        fwrite(&outputl, sizeof(outputl), 1, f);
        fwrite(&outputr, sizeof(outputr), 1, f);
	}

    fclose(f);
    free(samplel);
	free(sampler);
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.1415926535897932384626433832795
#define FRAME_SIZE 128
#define DFT_POINT 128

// Function prototypes
short *Read_File(int *length);
double *Generate_HW(void);
void Write_File(short *result_value, int length);

// Read binary input file
short *Read_File(int *length)
{
    short *Source;
    FILE *fr = fopen("input.raw", "rb");

    if (!fr)
    {
        printf("Error: Could not open input.raw file.\n");
        printf("Please make sure input.raw exists in the current directory.\n");
        printf("You can create a test file or provide your own audio data.\n");
        exit(EXIT_FAILURE);
    }

    fseek(fr, 0, SEEK_END);
    *length = ftell(fr) / sizeof(short);
    fseek(fr, 0, SEEK_SET);

    Source = (short *)malloc(sizeof(short) * (*length));
    if (!Source)
    {
        perror("Memory allocation failed for Source");
        fclose(fr);
        exit(EXIT_FAILURE);
    }

    fread(Source, sizeof(short), *length, fr);
    fclose(fr);

    return Source;
}

// Generate Hamming window
double *Generate_HW(void)
{
    int i;
    double *window = (double *)malloc(sizeof(double) * FRAME_SIZE);

    if (!window)
    {
        perror("Memory allocation failed for window");
        exit(EXIT_FAILURE);
    }

    for (i = 0; i < FRAME_SIZE; i++)
    {
        double temp = 0.54 - 0.46 * cos(2 * PI * i / FRAME_SIZE);
        window[i] = temp / 1.08;
    }

    return window;
}

// Write output binary file
void Write_File(short *result_value, int length)
{
    FILE *fw = fopen("result.raw", "wb");

    if (!fw)
    {
        perror("Error opening output file");
        exit(EXIT_FAILURE);
    }

    fwrite(result_value, sizeof(short), length, fw);
    fclose(fw);
}

// Main processing
int main(void)
{
    int i, j, k;
    int length;
    double difference_value = 0;

    short *Source = Read_File(&length);
    double *Hamming_window = Generate_HW();

    short *result_value = (short *)malloc(sizeof(short) * length);
    double *win_sig = (double *)malloc(sizeof(double) * FRAME_SIZE);
    double *IDFT_sig = (double *)malloc(sizeof(double) * FRAME_SIZE);
    double *real_value = (double *)malloc(sizeof(double) * FRAME_SIZE);
    double *imag_value = (double *)malloc(sizeof(double) * FRAME_SIZE);
    double *out_temp = (double *)malloc(sizeof(double) * length);

    if (!result_value || !win_sig || !IDFT_sig || !real_value || !imag_value || !out_temp)
    {
        perror("Memory allocation failed");
        // Free already allocated memory before exiting
        free(Source);
        free(Hamming_window);
        if (result_value) free(result_value);
        if (win_sig) free(win_sig);
        if (IDFT_sig) free(IDFT_sig);
        if (real_value) free(real_value);
        if (imag_value) free(imag_value);
        if (out_temp) free(out_temp);
        exit(EXIT_FAILURE);
    }

    // Initialize output
    for (i = 0; i < length; i++)
        out_temp[i] = 0;

    for (i = 0; i < length; i += FRAME_SIZE / 2)
    {
        // Windowing
        for (j = 0; j < FRAME_SIZE; j++)
        {
            if (i + j < length)
                win_sig[j] = Source[i + j] * Hamming_window[j];
            else
                win_sig[j] = 0;
        }

        if (i == 0)
        {
            for (j = 0; j < FRAME_SIZE / 2; j++)
                win_sig[j] += Source[i + j] * Hamming_window[j + FRAME_SIZE / 2];
        }

        // DFT
        for (j = 0; j < DFT_POINT; j++)
            real_value[j] = imag_value[j] = 0;

        for (j = 0; j < DFT_POINT; j++)
        {
            for (k = 0; k < DFT_POINT; k++)
            {
                real_value[j] += win_sig[k] * cos(2 * PI * j * k / DFT_POINT);
                imag_value[j] -= win_sig[k] * sin(2 * PI * j * k / DFT_POINT);
            }
        }

        // IDFT
        for (j = 0; j < DFT_POINT; j++)
            IDFT_sig[j] = 0;

        for (j = 0; j < DFT_POINT; j++)
        {
            for (k = 0; k < DFT_POINT; k++)
            {
                IDFT_sig[j] += real_value[k] * cos(2 * PI * j * k / DFT_POINT) / DFT_POINT;
                IDFT_sig[j] -= imag_value[k] * sin(2 * PI * j * k / DFT_POINT) / DFT_POINT;
            }
        }

        // Overlap-Add (OLA)
        for (j = 0; j < FRAME_SIZE; j++)
        {
            if (i + j < length)
                out_temp[i + j] += IDFT_sig[j];
        }
    }

    // Quantize to short
    for (i = 0; i < length; i++)
        result_value[i] = (short)(floor(out_temp[i] + 0.5));

    // Calculate difference
    for (i = 0; i < length; i++)
        difference_value += pow((double)result_value[i] - (double)Source[i], 2);

    printf("Total difference value: %.f\n", difference_value);

    // Write result to file
    Write_File(result_value, length);

    // Free allocated memory
    free(Source);
    free(result_value);
    free(out_temp);
    free(Hamming_window);
    free(win_sig);
    free(real_value);
    free(imag_value);
    free(IDFT_sig);

    return 0;
}
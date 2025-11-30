#ifndef FILTERS_H
#define FILTERS_H

#include "include/utils/image.h"
#include <math_constants.h>
#include <math.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

Image *rgb2gray(Image *image);
float *GaussianKernel(int dim, float stdev);
Image *Convolution(Image *image, float *kernel, int kdim);
Image *GaussianBlur(Image *image, int kdim, float stdev);
Image *Sobel(Image *image);

#ifdef __cplusplus
}
#endif

#endif
#include "include/filters/filters.h"

double now_ms(){
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1e6;
}

Image *rgb2gray(Image *image){
    double start = now_ms();

    Image *gray_image = createImg(image->width, image->height, 1);

    for(int i=0; i<image->height*image->width; i++){
        gray_image->data[i] =
            0.299*image->data[3*i] +
            0.587*image->data[3*i+1] +
            0.114*image->data[3*i+2];
    }

    double end = now_ms();
    printf("[CPU rgb2gray] Tiempo de ejecución: %f ms\n", end - start);

    return gray_image;
}

float *GaussianKernel(int dim, float stdev){
    float *kernel = (float *)malloc(dim*dim*sizeof(float));
    float vars = stdev*stdev;
    float frac = 1/(2*CUDART_PI_F*vars);

    int x,y;
    float sum = 0.0;
    for(x=-dim/2; x<=dim/2; x++){
        for(y=-dim/2; y<=dim/2; y++){
            kernel[(x+dim/2)*dim + (y+dim/2)] = frac * exp(-(x*x + y*y)/(2*vars));
            sum += kernel[(x+dim/2)*dim + (y+dim/2)];
        }
    }


    for(int i=0; i<dim*dim; i++){
        kernel[i] /= sum;
    }

    return kernel;
}

Image *Convolution(Image *image, float *kernel, int kdim){
    Image *output = createImg(image->width, image->height, image->channels);
    int khalf = kdim/2;

    int c,i,j,ki,kj,ni,nj;
    float sum;

    for(c=0; c<image->channels; c++){
        for(i=0; i<image->height; i++){
            for(j=0; j<image->width; j++){
                sum = 0.0;
                for(ki=-khalf; ki<=khalf; ki++){
                    for(kj=-khalf; kj<=khalf; kj++){
                        ni = i + ki;
                        nj = j + kj;
                        if(ni >= 0 && ni < image->height && nj >= 0 && nj < image->width){
                            sum += image->data[(ni*image->width + nj)*image->channels + c] * kernel[(ki+khalf)*kdim + (kj+khalf)];
                        }
                    }
                }
                output->data[(i*image->width + j)*image->channels + c] = CLAMP((int)(sum + 0.5f), 0, 255);
            }
        }
    }
    return output;
}

Image *GaussianBlur(Image *image, int kdim, float stdev){
    double start = now_ms();

    float *kernel = GaussianKernel(kdim, stdev);
    Image *blurred_image = Convolution(image, kernel, kdim);
    free(kernel);

    double end = now_ms();
    printf("[CPU GaussianBlur] Tiempo total: %f ms\n", end - start);

    return blurred_image;
}

Image *Sobel(Image *image){
    double start = now_ms();

    float gx_kernel[9] = {-1, 0, 1,
                          -2, 0, 2,
                          -1, 0, 1};

    float gy_kernel[9] = {-1, -2, -1,
                           0,  0,  0,
                           1,  2,  1};

    Image *gx = Convolution(image, gx_kernel, 3);
    Image *gy = Convolution(image, gy_kernel, 3);

    Image *sobel = createImg(image->width, image->height, 1);

    float g, h, mag;
    int i, j;

    for(i=0; i<image->height; i++){
        for(j=0; j<image->width; j++){
            g = gx->data[i*image->width + j];
            h = gy->data[i*image->width + j];
            mag = sqrt(g*g + h*h);
            sobel->data[i*image->width + j] = CLAMP((int)mag, 0, 255);
        }
    }

    freeImage(gx);
    freeImage(gy);

    double end = now_ms();
    printf("[CPU Sobel] Tiempo: %f ms\n", end - start);

    return sobel;
}


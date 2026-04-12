#include <stdio.h>
#include <stdlib.h>

#include <opencv/cv.h>
#include <opencv/highgui.h>

int main(int argc, char **argv) {

    if (argc != 2) {
        printf("Error: Usage %s image_file_name\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    IplImage* Img = cvLoadImage(argv[1], CV_LOAD_IMAGE_COLOR);

    // Always check if the program can find the image file
    if (!Img) {
        printf("Error: file %s not found\n", argv[1]);
        return EXIT_FAILURE;
    }

    cvNamedWindow(argv[1],  CV_WINDOW_AUTOSIZE);
    cvShowImage(argv[1], Img);
    cvWaitKey(0);
    
    IplImage* ImgSwap = cvCreateImage(cvSize(Img->width, Img->height), IPL_DEPTH_8U, 3);
    int midpoint = Img->height / 2;
    int row, col;

    for (row = 0; row < Img->height; row++) {
        // Pointer to the current row in the original image
        unsigned char *pSrc = (unsigned char *)Img->imageData + row * Img->widthStep;
        unsigned char *pDest;

        if (row < midpoint) {
            // Top half of Src goes to the Bottom half of Dest
            pDest = (unsigned char *)ImgSwap->imageData + (row + midpoint) * ImgSwap->widthStep;
        } else {
            // Bottom half of Src goes to the Top half of Dest
            pDest = (unsigned char *)ImgSwap->imageData + (row - midpoint) * ImgSwap->widthStep;
        }

        // Copy the entire row pixel by pixel (or using memcpy for speed)
        for (col = 0; col < Img->width * 3; col++) {
        pDest[col] = pSrc[col];
        }
    }

    
    cvNamedWindow("Swapped Image", CV_WINDOW_AUTOSIZE);
    cvShowImage("Swapped Image", ImgSwap);
    
    cvWaitKey(0);

    // must release both the original and the newly created image memory
    cvReleaseImage(&Img);
    cvReleaseImage(&ImgSwap);
    
    cvDestroyWindow(argv[1]);
    cvDestroyWindow("Swapped Image");
    
    return EXIT_SUCCESS;
}

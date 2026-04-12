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
    if (!Img) {
        printf("Error: file %s not found\n", argv[1]);
        return EXIT_FAILURE;
    }

    // composite image: width is same, height is x4
    IplImage* ImgComp = cvCreateImage(cvSize(Img->width, Img->height * 4), IPL_DEPTH_8U, 3);

    int row, col;

    for (row = 0; row < Img->height; row++) {
        
        unsigned char *pSrc = (unsigned char *)Img->imageData + row * Img->widthStep;
        
        // four destination pointers for the four 
        unsigned char *pOrig  = (unsigned char *)ImgComp->imageData + (row) * ImgComp->widthStep; //normal image
        unsigned char *pRed   = (unsigned char *)ImgComp->imageData + (row + Img->height) * ImgComp->widthStep; //red image (starts from the height of original)
        unsigned char *pGreen = (unsigned char *)ImgComp->imageData + (row + Img->height * 2) * ImgComp->widthStep; //green image (starts from double height)
        unsigned char *pBlue  = (unsigned char *)ImgComp->imageData + (row + Img->height * 3) * ImgComp->widthStep; //blue image (starts from triple height)

        for (col = 0; col < Img->width; col++) {
            
            // we dont need to read three times if we already stablished the height of each image that will compose our output
            unsigned char b = *pSrc++;
            unsigned char g = *pSrc++;
            unsigned char r = *pSrc++;

            //original
            *pOrig++ = b;
            *pOrig++ = g;
            *pOrig++ = r;

            //all red
            *pRed++ = 0; 
            *pRed++ = 0;
            *pRed++ = r;

            //all green
            *pGreen++ = 0; 
            *pGreen++ = g;
            *pGreen++ = 0;
            
            //all blue
            *pBlue++ = b;
            *pBlue++ = 0;
            *pBlue++ = 0;
        }
    }

    cvNamedWindow("Composite Image", CV_WINDOW_NORMAL); // Must use "Normal" so we don't have display issues
    cvShowImage("Composite Image", ImgComp);

    cvWaitKey(0);

    cvReleaseImage(&Img);
    cvReleaseImage(&ImgComp);
    cvDestroyWindow("Composite Image");

    return EXIT_SUCCESS;
}

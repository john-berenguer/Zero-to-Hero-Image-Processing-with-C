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

    // padding
    int borderY = 50; // arbitrary
    int borderX = 50; // arbitrary
    
    // calculate new dimensions of the image
    int newWidth = Img->width + (borderX * 2); // that is, we're adding 50 to the right and the left of the image
    int newHeight = Img->height + (borderY * 2); // that is, we're adding 50 upwards and downwards

    IplImage* ImgBorder = cvCreateImage(cvSize(newWidth, newHeight), IPL_DEPTH_8U, 3);

    int row, col;

    for (row = 0; row < ImgBorder->height; row++) {
        unsigned char *pDest = (unsigned char *)ImgBorder->imageData + row * ImgBorder->widthStep;
        for (col = 0; col < ImgBorder->width * 3; col++) {
            *pDest++ = 0; // the new image is all black, and then we will print the original image in this bigger image which will have a black padding
        }
    }

    for (row = 0; row < Img->height; row++) {
        
        unsigned char *pSrc = (unsigned char *)Img->imageData + row * Img->widthStep;        
        unsigned char *pDest = (unsigned char *)ImgBorder->imageData + (row + borderY) * ImgBorder->widthStep;
        // the sum allows us to respect the original dimension of the image meanwhile keeping the vertical black padding
   
        pDest += (borderX * 3); // the same for horizontal padding

        for (col = 0; col < Img->width; col++) {
            *pDest++ = *pSrc++; // Blue
            *pDest++ = *pSrc++; // Green
            *pDest++ = *pSrc++; // Red
        }
    }

    cvNamedWindow(argv[1], CV_WINDOW_AUTOSIZE);
    cvShowImage(argv[1], Img);

    cvNamedWindow("Central Image", CV_WINDOW_AUTOSIZE);
    cvShowImage("Central Image", ImgBorder);

    cvWaitKey(0);

    cvReleaseImage(&Img);
    cvReleaseImage(&ImgBorder);

    cvDestroyWindow(argv[1]);
    cvDestroyWindow("Central Image");

    return EXIT_SUCCESS;
}

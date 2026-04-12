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

        unsigned char *pSrc = (unsigned char *)Img->imageData + row * Img->widthStep;
        unsigned char *pDest; // must change destination pointer (swap halves); in OpenCV the upper half starts at (0,0)

        if (row < midpoint) { // if in the upper half
            pDest = (unsigned char *)ImgSwap->imageData + (row + midpoint) * ImgSwap->widthStep; // transfer to lower half
        } else {
            pDest = (unsigned char *)ImgSwap->imageData + (row - midpoint) * ImgSwap->widthStep; // else tranfer lower to upper
        }

        for (col = 0; col < Img->width; col++) {
            *pDest++ = *pSrc++; // Copy Blue
            *pDest++ = *pSrc++; // Copy Green
            *pDest++ = *pSrc++; // Copy Red        
        }
    }    

    IplImage* ImgHorizSwap = cvCreateImage(cvSize(Img->width, Img->height), IPL_DEPTH_8U, 3);
    
    midpoint = Img->width / 2; // midpoint is now based on WIDTH

    for (row = 0; row < Img->height; row++) {
        
        unsigned char *pSrc = (unsigned char *)Img->imageData + row * Img->widthStep;
        // two pointers for destination row
        unsigned char *pLeft  = (unsigned char *)ImgHorizSwap->imageData + row * ImgHorizSwap->widthStep;
        unsigned char *pRight = pLeft + midpoint * 3; 

        for (col = 0; col < Img->width; col++) {
            if (col < midpoint) {    // if we are reading in the left part, write in the right equivalent
                *pRight++ = *pSrc++; // B
                *pRight++ = *pSrc++; // G
                *pRight++ = *pSrc++; // R
            } else {                 // if we are reading in the right part, write in the left equivalent
                *pLeft++ = *pSrc++; // B
                *pLeft++ = *pSrc++; // G
                *pLeft++ = *pSrc++; // R
            }
        }

    }
    
    cvNamedWindow("Horizontal Swapped Image", CV_WINDOW_AUTOSIZE);
    cvShowImage("Horizontal Swapped Image", ImgHorizSwap);
    
    cvWaitKey(0);

    // must release both the original and the newly created image memory
    cvReleaseImage(&Img);
    cvReleaseImage(&ImgHorizSwap);

    cvDestroyWindow(argv[1]);
    cvDestroyWindow("Horizontal Swapped Image");
    
    return EXIT_SUCCESS;
}

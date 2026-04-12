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
    
    // 1. Create a 256x256 image with 1 single channel (Grayscale)
    IplImage* ImgGray = cvCreateImage(cvSize(256, 256), IPL_DEPTH_8U, 1);

    int row, col;

    for (row = 0; row < ImgGray->height; row++) {
        // 2. Get the pointer to the start of the row
        unsigned char *pRow = (unsigned char *)ImgGray->imageData + row * ImgGray->widthStep;

        for (col = 0; col < ImgGray->width; col++) {
            // 3. Set the pixel value equal to the row index
            // Since it's 1 channel, we just assign the value once and move the pointer once
            *pRow++ = (unsigned char)row;
        }
    }

    cvNamedWindow("Grayscale Gradient", CV_WINDOW_AUTOSIZE);
    cvShowImage("Grayscale Gradient", ImgGray);
    
    cvWaitKey(0);

    // must release both the original and the newly created image memory
    cvReleaseImage(&Img);
    cvReleaseImage(&ImgGray);

    cvDestroyWindow(argv[1]);
    cvDestroyWindow("Grayscale Gradient");
    
    return EXIT_SUCCESS;
}

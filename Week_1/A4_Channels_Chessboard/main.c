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

    int row, col;
    int size = 512;
    int square = 64; 

    // 1 channel chessboard
    IplImage* board1 = cvCreateImage(cvSize(size, size), IPL_DEPTH_8U, 1);
    
    for (row = 0; row < size; row++) {
        unsigned char *p = (unsigned char *)board1->imageData + row * board1->widthStep;
        for (col = 0; col < size; col++) {
            if (((row / square) + (col / square)) % 2 == 0) { // logic to define if a pixel is Black or White depending on which square its coordinates land
                *p++ = 255;
            } else {
                *p++ = 0;
            }    
        }
    }

    // 3 channel chessboard
    IplImage* board3 = cvCreateImage(cvSize(size, size), IPL_DEPTH_8U, 3);
    for (row = 0; row < size; row++) {
        unsigned char *p = (unsigned char *)board3->imageData + row * board3->widthStep;
        for (col = 0; col < size; col++) {
            
            unsigned char color; 
            
            if (((row / square) + (col / square)) % 2 == 0) { 
                color = 255; 
            } else { 
                color = 0;
            }
            
            *p++ = color; // B
            *p++ = color; // G
            *p++ = color; // R
        }
    }

    // 4 channel chessboard
    IplImage* board4 = cvCreateImage(cvSize(size, size), IPL_DEPTH_8U, 4);
    for (row = 0; row < size; row++) {
        unsigned char *p = (unsigned char *)board4->imageData + row * board4->widthStep;
        
        for (col = 0; col < size; col++) {
            
            unsigned char color; 
   
            if (((row / square) + (col / square)) % 2 == 0) {
                color = 255; 
            } else { 
                color = 0;
            }
            
            *p++ = color; // B
            *p++ = color; // G
            *p++ = color; // R
            *p++ = 255;   // Alpha ; in BGRA we use alpha to define a solid (255) or transparent (0) pixel
        }
    }

    cvNamedWindow(argv[1], CV_WINDOW_AUTOSIZE);
    cvShowImage(argv[1], Img);
    
    cvNamedWindow("1 Channel Board", CV_WINDOW_AUTOSIZE);
    cvShowImage("1 Channel Board", board1);

    cvNamedWindow("3 Channel Board", CV_WINDOW_AUTOSIZE);
    cvShowImage("3 Channel Board", board3);

    cvNamedWindow("4 Channel Board", CV_WINDOW_AUTOSIZE);
    cvShowImage("4 Channel Board", board4);

    cvWaitKey(0);

    cvReleaseImage(&Img);
    cvReleaseImage(&board1);
    cvReleaseImage(&board3);
    cvReleaseImage(&board4);

    cvDestroyWindow(argv[1]);
    cvDestroyWindow("1 Channel Board");
    cvDestroyWindow("3 Channel Board");
    cvDestroyWindow("4 Channel Board");

    return EXIT_SUCCESS;
}

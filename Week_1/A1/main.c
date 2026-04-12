#include <stdio.h>
#include <stdlib.h>

#include <opencv/cv.h>
#include <opencv/highgui.h>

int main(int argc, char **argv) {

    if (argc != 2) {
        printf("Error: Usage %s image_file_name\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    // Forces the image to be loaded as a 3-channel BGR color image
    IplImage* Img = cvLoadImage(argv[1], CV_LOAD_IMAGE_COLOR);

    //CV_LOAD_IMAGE_COLOR = 1 forces the resultant IplImage to be colour.
    //CV_LOAD_IMAGE_GRAYSCALE = 0 forces a greyscale IplImage.
    //CV_LOAD_IMAGE_UNCHANGED = -1

    // Always check if the program can find the image file
    if (!Img) {
        printf("Error: file %s not found\n", argv[1]);
        return EXIT_FAILURE;
    }

    cvNamedWindow(argv[1],  CV_WINDOW_AUTOSIZE);
    cvShowImage(argv[1], Img);
    cvWaitKey(0);
    
    IplImage* ImgBLUE = cvCreateImage(cvSize(Img->width, Img->height), IPL_DEPTH_8U, 3);
    
    int row, column;
    
    for (row = 0; row < Img->height; row++) {

        unsigned char *pImg = (unsigned char *) Img->imageData + row * Img->widthStep;
        unsigned char *pImgBLUE = (unsigned char *) ImgBLUE->imageData + row * ImgBLUE->widthStep;
        // BLUE image:  
        for (column = 0; column < Img->width; column++) {
            *pImgBLUE++ = *pImg++; // Copy Blue
            *pImgBLUE++ = 0;       // Set Green to 0
            pImg++;                // Skip original Green
            *pImgBLUE++ = 0;       // Set Red to 0
            pImg++;                // Skip original Red
        }
    }

    IplImage* ImgGREEN = cvCreateImage(cvSize(Img->width, Img->height), IPL_DEPTH_8U, 3);
        
    for (row = 0; row < Img->height; row++) {

        unsigned char *pImg = (unsigned char *) Img->imageData + row * Img->widthStep;
        unsigned char *pImgGREEN = (unsigned char *) ImgGREEN->imageData + row * ImgGREEN->widthStep;
        // GREEN image:  
        for (column = 0; column < Img->width; column++) {
            *pImgGREEN++ = 0;       // Set Blue to 0
            pImg++;                // Skip original Blue
            *pImgGREEN++ = *pImg++; // Copy Green
            *pImgGREEN++ = 0;       // Set Red to 0
            pImg++;                // Skip original Red
        }
    }

    IplImage* ImgRED = cvCreateImage(cvSize(Img->width, Img->height), IPL_DEPTH_8U, 3);
        
    for (row = 0; row < Img->height; row++) {

        unsigned char *pImg = (unsigned char *) Img->imageData + row * Img->widthStep;
        unsigned char *pImgRED = (unsigned char *) ImgRED->imageData + row * ImgRED->widthStep;
        // RED image:  
        for (column = 0; column < Img->width; column++) {
            *pImgRED++ = 0;       // Set Blue to 0
            pImg++;                // Skip original Blue
            *pImgRED++ = 0;       // Set Green to 0
            pImg++;                // Skip original Green
            *pImgRED++ = *pImg++; // Copy Red
        }
    }
    
    cvNamedWindow("Component BLUE", CV_WINDOW_AUTOSIZE);
    cvShowImage("Component BLUE", ImgBLUE);
    
    cvNamedWindow("Component GREEN", CV_WINDOW_AUTOSIZE);
    cvShowImage("Component GREEN", ImgGREEN);
    
    cvNamedWindow("Component RED", CV_WINDOW_AUTOSIZE);
    cvShowImage("Component RED", ImgRED);
    
    cvWaitKey(0);

    cvReleaseImage(&Img);
    cvReleaseImage(&ImgBLUE);
    cvReleaseImage(&ImgGREEN);
    cvReleaseImage(&ImgRED);

    cvDestroyWindow(argv[1]);
    cvDestroyWindow("Component BLUE");
    cvDestroyWindow("Component GREEN");
    cvDestroyWindow("Component RED");

    return EXIT_SUCCESS;
}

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
    
    // a visualization window is created with title: image file name; window is now set to AUTOSIZE (fits the image dimensions exactly)
    cvNamedWindow(argv[1],  CV_WINDOW_AUTOSIZE);
    // Img is shown in 'image' window
    cvShowImage(argv[1], Img);
    cvWaitKey(0);
    
    /* Memory allocation for a second image to store the result 
       IPL_DEPTH_8U means 8-bit unsigned, and 3 represents the BGR channels. 
       Objective: create a new "blue component" image  
     */
    
    IplImage* ImgBLUE = cvCreateImage(cvSize(Img->width, Img->height), IPL_DEPTH_8U, 3);
    
    int row, column;
    
   // double loop to traverse the image matrix row by row and column by column
    for (row = 0; row < Img->height; row++) {
        // calculate row pointers using widthStep to ensure correct memory alignment
        unsigned char *pImg = (unsigned char *) Img->imageData + row * Img->widthStep;
        unsigned char *pImgBLUE = (unsigned char *) ImgBLUE->imageData + row * ImgBLUE->widthStep;
        // BLUE image:  
        for (column = 0; column < Img->width; column++) {
            /* BGR Pixel Manipulation
               1. Copy the Blue channel from the original to the destination.
               2. Set the Green channel in the destination to zero.
               3. Set the Red channel in the destination to zero.
               The ++ operator moves the pointer to the next byte in memory. 
            */
            *pImgBLUE++ = *pImg++; // Copy Blue
            *pImgBLUE++ = 0;       // Set Green to 0
            pImg++;                // Skip original Green
            *pImgBLUE++ = 0;       // Set Red to 0
            pImg++;                // Skip original Red
        }
    }

    // create and display a separate window for the modified BLUE image
    cvNamedWindow("Componente BLUE", CV_WINDOW_AUTOSIZE);
    cvShowImage("Componente BLUE", ImgBLUE);

    cvWaitKey(0);

    // must release both the original and the newly created image memory
    cvReleaseImage(&Img);
    cvReleaseImage(&ImgBLUE);

    // must destroy both windows created during execution
    cvDestroyWindow(argv[1]);
    cvDestroyWindow("Componente BLUE");

    return EXIT_SUCCESS;
}

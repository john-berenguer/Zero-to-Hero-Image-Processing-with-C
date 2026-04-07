/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   main.c
 * Author: johnp
 *
 * Created on 04 April 2026, 18:17
 */

// ATTENTION;

// This template serves as the foundation for all subsequent algorithm (educational)

#include <stdio.h>
#include <stdlib.h>

#include <opencv/cv.h> // Main header with data structures like IplImage and vision algorithms
#include <opencv/highgui.h> // GUI header that allows creating windows + displaying images + specific keyboard inputs to facilitate our lives

int main(int argc, char** argv) {
    
    // if argc != 2; the user didn't provide the image file name as an argument
    if (argc != 2) {
        printf("Usage: %s image_file_name\n", argv[0]); // error msg
        return EXIT_FAILURE; // terminates the program with an error code (1)
    }

    /* 
     cvLoadImage: Loads the image file from disk into the RAM
     argv[1]: The second command-line argument (the path/name of the image)
     IplImage*: Pointer to the structure that manages the image in memory
     */
 

    IplImage* Img1 = cvLoadImage(argv[1], CV_LOAD_IMAGE_UNCHANGED);
   
    // remember: 
    //CV_LOAD_IMAGE_COLOR = 1 forces the resultant IplImage to be colour
    //CV_LOAD_IMAGE_GRAYSCALE = 0 forces a greyscale IplImage
    //CV_LOAD_IMAGE_UNCHANGED = -1 loads the image with its original channels and depth
    
    // null pointer check: if Img1 is NULL you have the wrong path or format
    if (!Img1) {
        // Informs the user that the file was not found or could not be read.
        printf("Error: Could NOT read the file %s \n", argv[1]);
        // Exits the program with an error code.
        return EXIT_FAILURE;
    }
    
    // a visualization window is created with title 'image'
    cvNamedWindow(argv[1], CV_WINDOW_NORMAL);
    // argv[1]: The window title will be the name of the image file.
    // CV_WINDOW_NORMAL : Allows the user to manually resize the window.
    
    // img is shown in 'image' window
    cvShowImage(argv[1], Img1);
    cvWaitKey(0); // wait indefinitely until the user presses ANY KEY

    // memory release for img before exiting the application
    cvReleaseImage(&Img1); // takes the pointer address (&Img1) to free the image bytes and set the pointer to NULL (prevents memory leaks)

    // Self-explanatory
    cvDestroyWindow(argv[1]);

    return EXIT_SUCCESS;

}

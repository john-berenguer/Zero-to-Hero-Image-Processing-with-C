# Zero-to-Hero-Image-Processing-with-C
Implementation of image processing algorithms and parallel architectures in C, using OpenCV 3.0.0 and POSIX environments (Cygwin). Focus on efficient memory management and hardware optimization.

# Setup: Netbeans 8.2

## 1. OpenCV Image Library: 

Obtain the opencv3.0.0.zip file.

## 2. Cygwin C CompilerDownload: 

Obtain the cygwin64.zip file.

## 3. Environment Variables (PATH):

To allow Windows to locate necessary compiled functions (DLLs) during execution, you must add the following directories to your system's PATH variable: 
C:\opencv3.0.0\x64 C:\cygwin64\bin 

Note: These paths are critical because functions like cvLoadImage reside in external files such as opencv_world300.dll rather than the executable itself.
You must associate Cygwin with NetBeans by navigating to the Tool Collection Manager and adding a new collection pointing to the C:\cygwin64\bin base directory.

## 4. Project SETUP (C Application Project):

Properties > C Compiler > Include Directories > c:/opencv/include
Linker > Libraries > Add library file > opencv(...)300.dll
Linker > Adittional Library Directory > c:/opencv/x64

Note: Move the image (input) to the project's path.

## 5. For each algorithm:

Export this repository or copy+paste the desired algorithm into your project's Source files > main.c

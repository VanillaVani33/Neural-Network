#pragma once
#include <cstdio>
#include "uint2byte.h"
#include "../Values/Vec3.h"
#include "float2color.h"


/*
* image layed out as follows :
*
* Calculated output
* ------------------------>
* |
* |
* | Expected output          sample 0
* |
* |
* \/
* --------------------------
* |
* |
* |                          sample 1
* |
* |
* \/
* --------------------------
*/


// along the width (i) is the calculated output for a given sample
// along the height (j) is the sample provided for each possible input, going down for each training image used

// takes in the scaled image pixel index being calculated and return the color the pixel should be
Vec3 ScaleImageAt(float* Neurons, int OutputSize, int SampleSize, int scale, int i0, int j0) {
    unsigned int i = i0 / scale;
    unsigned int j = j0 / scale;

    // expected output
    unsigned int expect = (j % OutputSize);
    unsigned int sample = (j - expect) / OutputSize;
    unsigned int offset = (sample + expect * SampleSize) * OutputSize;
    return float2color((Neurons + offset)[i]);
}


// takes in final layer of neurons, and prints an image
void GenerateBitmap(float* Neurons, int OutputSize, int SampleSize, int scale, const char* filename) {

    // build generated frame into a bmp file -------------------------------------------------------------------------

    // Scan Lines go bottom up, and left to right
    // after every horiontal line is complete, width % 4 extra values are added
    //std::string asf = "f";

    //char* filename = "Images\\0.bmp";


    unsigned int height = OutputSize * SampleSize * scale;
    unsigned int width = OutputSize * scale;

    std::FILE* bin = 0;
    //std::fopen(filename, "wb");

    fopen_s(&bin, filename, "wb");

    if (bin == 0) throw "File Error; Cannot Generate Bitmap";

    // Header -----------------------------------------------------------
    const char* Signature = "BM";
    //BYTE a;


    unsigned char* FileSize = new unsigned char[4] { char(0), char(0), char(0), char(0) };
    char* Reserved = new char[4] { char(0), char(0), char(0), char(0) };
    char* Offset = new char[4] { char(54), char(0), char(0), char(0) };

    // Info Header ------------------------------------------------------
    char* Size = new char[4] { char(40), char(0), char(0), char(0) };
    //char* Width = new char[4] { char(6), char(0), char(0), char(0) };
    //char* Height = new char[4] { char(6), char(0), char(0), char(0) };


    char* Planes = new char[2] { char(1), char(0) };
    char* BPP = new char[2] { char(24), char(0) };

    char* Compress = new char[4] { char(0), char(0), char(0), char(0) };
    char* ImageSize = new char[4] { char(0), char(0), char(0), char(0) };

    char* XPixelsPM = new char[4] { char(0), char(0), char(0), char(0) };
    char* YPixelsPM = new char[4] { char(0), char(0), char(0), char(0) };
    char* Colors = new char[4] { char(0), char(0), char(0), char(0) };
    char* ImpColors = new char[4] { char(0), char(0), char(0), char(0) };



    int imgW = height;
    int imgH = width;
    int padding = (width % 4);
    int imgLength = height * width * 3 + (width % 4) * height;
    //char* Width = new char[4] { char(6), char(0), char(0), char(0) };
    //char* Height = new char[4] { char(6), char(0), char(0), char(0) };

    char* Width = uint2byte(width);       //new char[4] { char(w00), char(0), char(0), char(0) };
    char* Height = uint2byte(height);     //new char[4] { char(h00), char(0), char(0), char(0) };



    char* PixelData = new char[imgLength];

    int mul;
    int index = 0;
    Vec3 pix;
    for (int i = height - 1; i >= 0; i--) {
        mul = i * width;

        for (int j = 0; j < width; j++) {
            pix = ScaleImageAt(Neurons, OutputSize, SampleSize, scale, i, j);
            for (int color = 2; color >= 0; color--) {
                PixelData[index++] = char(int(pix.xyz[color]));
            }
        }
        for (int k = 0; k < padding; k++) PixelData[index++] = char(0);
    }





    // Header -----------------------------------------------------------
    fwrite(Signature, 2 * sizeof(char), 1, bin);
    fwrite(FileSize, 4 * sizeof(char), 1, bin);
    fwrite(Reserved, 4 * sizeof(char), 1, bin);
    fwrite(Offset, 4 * sizeof(char), 1, bin);

    // Info Header ------------------------------------------------------
    fwrite(Size, 4 * sizeof(char), 1, bin);
    fwrite(Width, 4 * sizeof(char), 1, bin);
    fwrite(Height, 4 * sizeof(char), 1, bin);

    fwrite(Planes, 2 * sizeof(char), 1, bin);
    fwrite(BPP, 2 * sizeof(char), 1, bin);

    fwrite(Compress, 4 * sizeof(char), 1, bin);
    fwrite(ImageSize, 4 * sizeof(char), 1, bin);

    fwrite(XPixelsPM, 4 * sizeof(char), 1, bin);
    fwrite(YPixelsPM, 4 * sizeof(char), 1, bin);
    fwrite(Colors, 4 * sizeof(char), 1, bin);
    fwrite(ImpColors, 4 * sizeof(char), 1, bin);
    fwrite(PixelData, imgLength * sizeof(char), 1, bin);




    std::fclose(bin);
}

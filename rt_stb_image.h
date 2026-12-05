#pragma once

#include <cstdlib>
#include <iostream>
#include "stb_image.h"

class Image
{
public :
	Image() {}

	Image(const char* imageFileName)
	{

		std::string fileName = std::string(imageFileName);
		//auto imageDir = getenv("assets");

           // Hunt for the image file in some likely locations.
           if (load("assets/" + fileName)) return;
           if (load(fileName)) return;
           if (load("images/" + fileName)) return;
           if (load("../images/" + fileName)) return;
           if (load("../../images/" + fileName)) return;
           if (load("../../../images/" + fileName)) return;
           if (load("../../../../images/" + fileName)) return;
           if (load("../../../../../images/" + fileName)) return;
           if (load("../../../../../../images/" + fileName)) return;

           std::cerr << "ERROR: Could not load image file '" << imageFileName << "'.\n";

	}

    ~Image()
    {
        delete[] bdata;
        stbi_image_free(fdata);
    }

    bool load(const std::string& filename)
    {
        auto n = bytesPerPixel;

        fdata = stbi_loadf(filename.c_str(), &imageWidth, &imageHeight, &n, bytesPerPixel);
        if (fdata == nullptr) return false;

        bytesPerScanline = imageWidth * bytesPerPixel;
        ConvertToBytes();

        return true;
    }
    
    int width()  const { return (fdata == nullptr) ? 0 : imageWidth; }
    int height() const { return (fdata == nullptr) ? 0 : imageHeight; }


    const unsigned char* PixelData(int x, int y) const
    {
        static unsigned char magenta[] = { 255, 0, 255 };
        if (bdata == nullptr) return magenta;

        x = clamp(x, 0, imageWidth);
        y = clamp(y, 0, imageHeight);

        return bdata + y * bytesPerScanline + x * bytesPerPixel;
    }

private:
    const int bytesPerPixel = 3;
    float* fdata = nullptr;
    unsigned char* bdata = nullptr;
    int imageWidth = 0;
    int imageHeight = 0;
    int bytesPerScanline = 0;



    static int clamp(int x, int low, int high) 
    {
        if (x < low) return low;
        if (x < high) return x;
        return high - 1;
    }

    static unsigned char FloatToByte(float value) 
    {
        if (value <= 0.0)
            return 0;
        if (1.0 <= value)
            return 255;
        return static_cast<unsigned char>(256.0 * value);
    }

    void ConvertToBytes() {
        // Convert the linear floating point pixel data to bytes, storing the resulting byte
        // data in the `bdata` member.

        int total_bytes = imageWidth * imageHeight * bytesPerPixel;
        bdata = new unsigned char[total_bytes];

        // Iterate through all pixel components, converting from [0.0, 1.0] float values to
        // unsigned [0, 255] byte values.

        auto* bptr = bdata;
        auto* fptr = fdata;
        for (auto i = 0; i < total_bytes; i++, fptr++, bptr++)
            *bptr = FloatToByte(*fptr);
    }

};
#ifndef IMAGEBMP_H
#define IMAGEBMP_H
#include "ImageBase.h"

class ImageBMP : public ImageBase
{
public:
    ImageBMP(/* args */);
    ~ImageBMP();

    bool LoadImage(std::string &path) override;
    bool DrawImage() override;

private:
    /* data */
};


#endif
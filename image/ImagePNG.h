#ifndef IMAGEPNG_H
#define IMAGEPNG_H
#include "ImageBase.h"

class ImagePNG : public ImageBase
{
public:
    ImagePNG();
    ~ImagePNG();

    bool LoadImage(std::string &path) override;

    bool DrawImage(struct fb_var_screeninfo *vinfo,
                      struct fb_fix_screeninfo *finfo,
                      unsigned char *fb,  int blend, int pos_x = 0, int pos_y = 0);
private:
    ImageRGBA img;
};


#endif
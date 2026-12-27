#ifndef IMAGEBASE_H
#define IMAGEBASE_H
#include <string>
#include <png.h>

typedef struct {
    int width;
    int height;
    png_bytep *rows;   // 每行 RGBA 数据（4 字节/像素）
} ImageRGBA;

class ImageBase
{
public:
    ImageBase(/* args */){};
    ~ImageBase(){};

    virtual bool LoadImage(std::string path){return true;};
    virtual bool DrawImage(){return true;};
    virtual bool DrawImage(struct fb_var_screeninfo *vinfo,
                      struct fb_fix_screeninfo *finfo,
                      unsigned char *fb,  int blend, int pos_x = 0, int pos_y = 0){return true;};

private:
    /* data */
};




#endif
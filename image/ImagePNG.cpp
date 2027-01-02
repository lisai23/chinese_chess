#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <linux/fb.h>
#include "ImagePNG.h"

ImagePNG::ImagePNG()
{
    this->img.rows = nullptr;
}

ImagePNG::~ImagePNG()
{
    // if (nullptr != this->img.rows)
    // {
    //     for (int y = 0; y < this->img.height; y++)
    //     {
    //         if (nullptr != this->img.rows[y])
    //         {
    //             free(this->img.rows[y]);
    //             this->img.rows[y] = nullptr;
    //         }
    //     }
            
    //     free(this->img.rows);
    //     this->img.rows = nullptr;
    // }
    Debug_log("Image free success");
}

bool ImagePNG::LoadImage(std::string &path)
{
    FILE *fp = fopen(path.c_str(), "rb");
    if (!fp) { Debug_log("fopen png error: %s", path.c_str()); return false; }

    png_structp png = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
    if (!png) { fclose(fp); return false; }

    png_infop info = png_create_info_struct(png);
    if (!info) { png_destroy_read_struct(&png, NULL, NULL); fclose(fp); return false; }

    if (setjmp(png_jmpbuf(png))) {
        png_destroy_read_struct(&png, &info, NULL);
        fclose(fp);
        Debug_log("PNG decode error\n");
        return false;
    }

    png_init_io(png, fp);
    png_read_info(png, info);

    int width      = png_get_image_width(png, info);
    int height     = png_get_image_height(png, info);
    int color_type = png_get_color_type(png, info);
    int bit_depth  = png_get_bit_depth(png, info);

    if (bit_depth == 16) png_set_strip_16(png);
    if (color_type == PNG_COLOR_TYPE_PALETTE) png_set_palette_to_rgb(png);
    if (color_type == PNG_COLOR_TYPE_GRAY && bit_depth < 8)
        png_set_expand_gray_1_2_4_to_8(png);
    if (png_get_valid(png, info, PNG_INFO_tRNS)) png_set_tRNS_to_alpha(png);
    if (color_type == PNG_COLOR_TYPE_RGB ||
        color_type == PNG_COLOR_TYPE_GRAY ||
        color_type == PNG_COLOR_TYPE_PALETTE)
        png_set_filler(png, 0xFF, PNG_FILLER_AFTER);
    if (color_type == PNG_COLOR_TYPE_GRAY ||
        color_type == PNG_COLOR_TYPE_GRAY_ALPHA)
        png_set_gray_to_rgb(png);

    png_read_update_info(png, info);

    size_t rowbytes = png_get_rowbytes(png, info);
    this->img.width  = width;
    this->img.height = height;
    this->img.rows   = (png_bytep *)malloc(height * sizeof(png_bytep));
    for (int y = 0; y < height; y++)
        this->img.rows[y] = (png_bytep)malloc(rowbytes);

    png_read_image(png, this->img.rows);

    png_destroy_read_struct(&png, &info, NULL);
    fclose(fp);
    return true;
}

// 顺时针旋转90° + 以屏幕右上角为原点(0,0)绘制
// blend = 1 时 Alpha 混合，blend = 0 时直接覆盖
bool ImagePNG::DrawImage(fb_var_screeninfo *vinfo, fb_fix_screeninfo *finfo, 
    unsigned char *fb, int blend, int pos_x, int pos_y)
{
    int bytes_pp = vinfo->bits_per_pixel / 8;
    int screen_w = vinfo->xres;
    int screen_h = vinfo->yres;

    for (int y = 0; y < this->img.height; y++) {
        for (int x = 0; x < this->img.width; x++) {
            // 原逆时针90°坐标取反，再绕中心180°
            int sx = screen_w - this->img.height + y - pos_y;
            int sy = this->img.width - 1 - x + pos_x;

            if (sx < 0 || sx >= screen_w || sy < 0 || sy >= screen_h)
                continue;

            png_bytep px = &this->img.rows[y][x * 4];
            unsigned char *dst = fb + sy * finfo->line_length + sx * bytes_pp;

            int a = px[3];
            if (blend && a == 0) continue;

            if (bytes_pp == 4) {
                unsigned char r = px[0], g = px[1], b = px[2];
                if (blend && a < 255) {
                    int inv = 255 - a;
                    r = (r * a + dst[2] * inv) / 255;
                    g = (g * a + dst[1] * inv) / 255;
                    b = (b * a + dst[0] * inv) / 255;
                }
                dst[0] = b;
                dst[1] = g;
                dst[2] = r;
                dst[3] = 0xFF;
            } else if (bytes_pp == 2) {
                unsigned short bg = *(unsigned short *)dst;
                int br = ((bg >> 11) & 0x1F) * 255 / 31;
                int bg_g = ((bg >> 5) & 0x3F) * 255 / 63;
                int bb = (bg & 0x1F) * 255 / 31;

                int r = px[0], g = px[1], b = px[2];
                if (blend && a < 255) {
                    int inv = 255 - a;
                    r = (r * a + br * inv) / 255;
                    g = (g * a + bg_g * inv) / 255;
                    b = (b * a + bb * inv) / 255;
                }
                unsigned short out = ((r * 31 / 255) << 11) |
                                     ((g * 63 / 255) << 5)  |
                                      (b * 31 / 255);
                *(unsigned short *)dst = out;
            }
        }
    }
    return 0;
    return false;
}

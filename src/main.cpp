#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <linux/fb.h>
#include <png.h>
#include "ImagePNG.h"

// typedef struct {
//     int width;
//     int height;
//     png_bytep *rows;   // 每行 RGBA 数据（4 字节/像素）
// } ImageRGBA;

// static int load_png_rgba(const char *filename, ImageRGBA *img) {
//     FILE *fp = fopen(filename, "rb");
//     if (!fp) { perror("fopen png"); return -1; }

//     png_structp png = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
//     if (!png) { fclose(fp); return -1; }

//     png_infop info = png_create_info_struct(png);
//     if (!info) { png_destroy_read_struct(&png, NULL, NULL); fclose(fp); return -1; }

//     if (setjmp(png_jmpbuf(png))) {
//         png_destroy_read_struct(&png, &info, NULL);
//         fclose(fp);
//         fprintf(stderr, "PNG decode error\n");
//         return -1;
//     }

//     png_init_io(png, fp);
//     png_read_info(png, info);

//     int width      = png_get_image_width(png, info);
//     int height     = png_get_image_height(png, info);
//     int color_type = png_get_color_type(png, info);
//     int bit_depth  = png_get_bit_depth(png, info);

//     if (bit_depth == 16) png_set_strip_16(png);
//     if (color_type == PNG_COLOR_TYPE_PALETTE) png_set_palette_to_rgb(png);
//     if (color_type == PNG_COLOR_TYPE_GRAY && bit_depth < 8)
//         png_set_expand_gray_1_2_4_to_8(png);
//     if (png_get_valid(png, info, PNG_INFO_tRNS)) png_set_tRNS_to_alpha(png);
//     if (color_type == PNG_COLOR_TYPE_RGB ||
//         color_type == PNG_COLOR_TYPE_GRAY ||
//         color_type == PNG_COLOR_TYPE_PALETTE)
//         png_set_filler(png, 0xFF, PNG_FILLER_AFTER);
//     if (color_type == PNG_COLOR_TYPE_GRAY ||
//         color_type == PNG_COLOR_TYPE_GRAY_ALPHA)
//         png_set_gray_to_rgb(png);

//     png_read_update_info(png, info);

//     size_t rowbytes = png_get_rowbytes(png, info);
//     img->width  = width;
//     img->height = height;
//     img->rows   = (png_bytep *)malloc(height * sizeof(png_bytep));
//     for (int y = 0; y < height; y++)
//         img->rows[y] = (png_bytep)malloc(rowbytes);

//     png_read_image(png, img->rows);

//     png_destroy_read_struct(&png, &info, NULL);
//     fclose(fp);
//     return 0;
// }

// static void free_image(ImageRGBA *img) {
//     if (!img->rows) return;
//     for (int y = 0; y < img->height; y++)
//         free(img->rows[y]);
//     free(img->rows);
//     img->rows = NULL;
// }

// // 顺时针旋转90° + 以屏幕右上角为原点(0,0)绘制
// // blend = 1 时 Alpha 混合，blend = 0 时直接覆盖
// static int draw_to_fb(int fbfd, struct fb_var_screeninfo *vinfo,
//                       struct fb_fix_screeninfo *finfo,
//                       unsigned char *fb, const ImageRGBA *img, int blend, int pos_x = 0, int pos_y = 0) {
//     (void)fbfd;
//     int bytes_pp = vinfo->bits_per_pixel / 8;
//     int screen_w = vinfo->xres;
//     int screen_h = vinfo->yres;

//     for (int y = 0; y < img->height; y++) {
//         for (int x = 0; x < img->width; x++) {
//             // 原逆时针90°坐标取反，再绕中心180°
//             int sx = screen_w - img->height + y - pos_y;
//             int sy = img->width - 1 - x + pos_x;

//             if (sx < 0 || sx >= screen_w || sy < 0 || sy >= screen_h)
//                 continue;

//             png_bytep px = &img->rows[y][x * 4];
//             unsigned char *dst = fb + sy * finfo->line_length + sx * bytes_pp;

//             int a = px[3];
//             if (blend && a == 0) continue;

//             if (bytes_pp == 4) {
//                 unsigned char r = px[0], g = px[1], b = px[2];
//                 if (blend && a < 255) {
//                     int inv = 255 - a;
//                     r = (r * a + dst[2] * inv) / 255;
//                     g = (g * a + dst[1] * inv) / 255;
//                     b = (b * a + dst[0] * inv) / 255;
//                 }
//                 dst[0] = b;
//                 dst[1] = g;
//                 dst[2] = r;
//                 dst[3] = 0xFF;
//             } else if (bytes_pp == 2) {
//                 unsigned short bg = *(unsigned short *)dst;
//                 int br = ((bg >> 11) & 0x1F) * 255 / 31;
//                 int bg_g = ((bg >> 5) & 0x3F) * 255 / 63;
//                 int bb = (bg & 0x1F) * 255 / 31;

//                 int r = px[0], g = px[1], b = px[2];
//                 if (blend && a < 255) {
//                     int inv = 255 - a;
//                     r = (r * a + br * inv) / 255;
//                     g = (g * a + bg_g * inv) / 255;
//                     b = (b * a + bb * inv) / 255;
//                 }
//                 unsigned short out = ((r * 31 / 255) << 11) |
//                                      ((g * 63 / 255) << 5)  |
//                                       (b * 31 / 255);
//                 *(unsigned short *)dst = out;
//             }
//         }
//     }
//     return 0;
// }

int main(int argc, char *argv[]) {
    // if (argc < 2) {
    //     fprintf(stderr, "Usage: %s <bg_or_image.png> [overlay_rgba.png]\n", argv[0]);
    //     return 1;
    // }

    int fbfd = open("/dev/fb0", O_RDWR);
    if (fbfd < 0) { perror("open /dev/fb0"); return 1; }

    struct fb_var_screeninfo vinfo;
    struct fb_fix_screeninfo finfo;
    if (ioctl(fbfd, FBIOGET_VSCREENINFO, &vinfo) < 0) { perror("FBIOGET_VSCREENINFO"); return 1; }
    if (ioctl(fbfd, FBIOGET_FSCREENINFO, &finfo) < 0) { perror("FBIOGET_FSCREENINFO"); return 1; }

    size_t screensize = finfo.smem_len;
    unsigned char *fb = (unsigned char *)mmap(NULL, screensize,
                                              PROT_READ | PROT_WRITE,
                                              MAP_SHARED, fbfd, 0);
    if (fb == MAP_FAILED) { perror("mmap"); return 1;}

    // ImageRGBA bg;
    // if (load_png_rgba(argv[1], &bg) != 0) {
    //     fprintf(stderr, "Failed to load %s\n", argv[1]);
    //     munmap(fb, screensize);
    //     close(fbfd);
    //     return 1;
    // }
    // draw_to_fb(fbfd, &vinfo, &finfo, fb, &bg, 0);
    // free_image(&bg);

    // if (argc >= 3) {
    //     ImageRGBA fg;
    //     if (load_png_rgba(argv[2], &fg) != 0) {
    //         fprintf(stderr, "Failed to load %s\n", argv[2]);
    //         munmap(fb, screensize);
    //         close(fbfd);
    //         return 1;
    //     }
    //     draw_to_fb(fbfd, &vinfo, &finfo, fb, &fg, 1, 150 ,150);
    //     free_image(&fg);
    // }

    ImagePNG png("01_shuai_40×40.png");
    png.DrawImage(&vinfo, &finfo, fb, 1, 100, 100);
    munmap(fb, screensize);
    close(fbfd);
    return 0; 
}
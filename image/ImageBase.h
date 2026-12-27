#ifndef IMAGEBASE_H
#define IMAGEBASE_H
#include <string>
#include <png.h>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include "log.h"

typedef struct {
    int width;
    int height;
    png_bytep *rows;   // 每行 RGBA 数据（4 字节/像素）
} ImageRGBA;

enum ImageType
{
    UNKNOWN_TYPE,
    BITMAP_TYPE = 0x4D42,
    JPEG_TYPE = 0xFFD8FF,
    PNG_TYPE = 0x474e5089,  
};

class ImageBase
{
public:
    ImageBase(/* args */){};
    ~ImageBase(){};

    virtual bool LoadImage(std::string &path){return true;}
    virtual bool DrawImage(){return true;}
    virtual bool DrawImage(struct fb_var_screeninfo *vinfo,
                      struct fb_fix_screeninfo *finfo,
                      unsigned char *fb,  int blend, int pos_x = 0, int pos_y = 0){return true;};

    
    // 用 fread 读取文件前 n 字节
    static bool readHeader(const char* path, std::vector<unsigned char>& buf, size_t n) {
        FILE* fp = std::fopen(path, "rb");
        if (!fp) return false;
        buf.resize(n);
        size_t got = std::fread(buf.data(), 1, n, fp);
        std::fclose(fp);
        buf.resize(got);
        return got > 0;
    }

    static std::string detectImageFormat(const std::vector<unsigned char>& h) {
        auto has = [&](size_t offset, const unsigned char* sig, size_t len) {
            return h.size() >= offset + len &&
                std::memcmp(h.data() + offset, sig, len) == 0;
        };

        // PNG: 89 50 4E 47 0D 0A 1A 0A
        static const unsigned char pngSig[8] = {0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A};
        if (has(0, pngSig, 8)) return "PNG";

        // JPEG: FF D8 FF
        static const unsigned char jpgSig[3] = {0xFF, 0xD8, 0xFF};
        if (has(0, jpgSig, 3)) return "JPEG";

        // GIF: "GIF8"
        static const unsigned char gifSig[4] = {'G', 'I', 'F', '8'};
        if (has(0, gifSig, 4)) return "GIF";

        // BMP: "BM"
        static const unsigned char bmpSig[2] = {'B', 'M'};
        if (has(0, bmpSig, 2)) return "BMP";

        // TIFF: 小端 "II*\0" 或 大端 "MM\0*"
        static const unsigned char tiffLE[4] = {'I', 'I', 0x2A, 0x00};
        static const unsigned char tiffBE[4] = {'M', 'M', 0x00, 0x2A};
        if (has(0, tiffLE, 4) || has(0, tiffBE, 4)) return "TIFF";

        // WebP: 偏移 0 为 "RIFF"，偏移 8 为 "WEBP"
        static const unsigned char riff[4] = {'R', 'I', 'F', 'F'};
        static const unsigned char webp[4] = {'W', 'E', 'B', 'P'};
        if (has(0, riff, 4) && has(8, webp, 4)) return "WebP";

        return "Unknown";
    }

    static int64_t ReadImageType(std::string &path)
    {
        int64_t type = ImageType::UNKNOWN_TYPE;

        std::vector<unsigned char> header;
        if (!readHeader(path.c_str(), header, 12)) {
            Debug_log("Cannot open or read file: %s", path.c_str());
            return 1;
        }

        std::string fmt = detectImageFormat(header);
        Debug_log("File: %s Format: %s", path.c_str(), fmt.c_str());
        if (std::memcmp(fmt.c_str(), "BMP", fmt.length()) == 0)
        {
            type = ImageType::BITMAP_TYPE;
        }
        else if (std::memcmp(fmt.c_str(), "PNG", fmt.length()) == 0)
        {
            type = ImageType::PNG_TYPE;
        }
        else
        {
            type = ImageType::UNKNOWN_TYPE;
        }
        
        return type;
    }


    static std::string PrintType(int64_t &imagetype)
    {
        std::string type = "UNKNOWN_TYPE";
        switch (imagetype)
        {
        case ImageType::BITMAP_TYPE: 
            type = "BITMAP_TYPE";
            break;
        case ImageType::JPEG_TYPE: 
            type = "JPEG_TYPE";
            break;
        case ImageType::PNG_TYPE: 
            type = "PNG_TYPE";
            break;
        case ImageType::UNKNOWN_TYPE: 
        default:
            type = "UNKNOWN_TYPE";
            break;
        }

        return type;
    }
};




#endif
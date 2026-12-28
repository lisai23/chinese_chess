#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <linux/fb.h>
#include <png.h>
#include <signal.h>
#include "ImagePNG.h"
#include "Game.h"

void cleanup(int sig)
{
    Debug_log("cleanup");
    
    exit(0);
}

int main(int argc, char *argv[]) {

    signal(SIGINT,cleanup);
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

    //test png image
    // std::string png_path = "shuai.png";
    // ImagePNG png;
    // png.LoadImage(png_path);
    // png.DrawImage(&vinfo, &finfo, fb, 1, 100, 100);

    sGame.Init();
    sGame.Start();

    munmap(fb, screensize);
    close(fbfd);
    sGame.Run();
    return 0; 
}
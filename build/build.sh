cmake ..
make
make install
scp -O ../out/bin/chinese_chess root@192.168.1.88:/newspace/png_test_dir

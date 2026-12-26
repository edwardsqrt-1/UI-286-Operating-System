#pragma pack(1)
#ifndef BMP_H
#define BMP_H

// Initial BMP Header
struct BMPHeader {
	unsigned short magic;
	unsigned long fsize;
	unsigned long RESERVED;
	unsigned long offset;
};	

// Extended BMP Information Header
struct BMPInfoHeader {
	unsigned long hsize;
	unsigned long w;
	unsigned long h;
	unsigned short planes;
	unsigned short bpp;
	unsigned long compression;
	unsigned long isize;
	unsigned long hres;
	unsigned long vres;
	unsigned long colors;
	unsigned long sigcolors;
};

// BMP Colors
struct BMPColor {
	unsigned char b;
	unsigned char g;
	unsigned char r;
	unsigned char RESERVED;
};

#endif

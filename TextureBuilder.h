#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <GL/glew.h>

// Remove Windows-only glaux and pragmas; implement simple BMP loader for portability
typedef unsigned char BYTE;

void loadPPM(GLuint *textureID, char *strFileName, int width, int height, int wrap) {
	BYTE *data;
	FILE *pFile = fopen(strFileName, "rb");
	if (pFile) {
		data = (BYTE*)malloc(width * height * 3);
		fread(data, 1, width * height * 3, pFile);
		fclose(pFile);
	} else {
		fprintf(stderr, "Texture file not found: %s\n", strFileName);
		exit(EXIT_FAILURE);
	}

	glGenTextures(1, textureID);
	glBindTexture(GL_TEXTURE_2D, *textureID);
	gluBuild2DMipmaps(GL_TEXTURE_2D, 3, width, height, GL_RGB, GL_UNSIGNED_BYTE, data);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap ? GL_REPEAT : GL_CLAMP);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap ? GL_REPEAT : GL_CLAMP);
	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

	free(data);
}

void loadBMP(GLuint *textureID, char *strFileName, int wrap) {
	// Simple BMP loader (24-bit/32-bit uncompressed)
	FILE *pFile = fopen(strFileName, "rb");
	if (!pFile) {
		fprintf(stderr, "Texture file not found: %s\n", strFileName);
		exit(EXIT_FAILURE);
	}

	unsigned char fileHeader[14];
	if (fread(fileHeader, 1, 14, pFile) != 14) { fclose(pFile); return; }
	if (fileHeader[0] != 'B' || fileHeader[1] != 'M') { fclose(pFile); return; }
	unsigned int dataOffset = *(unsigned int*)&fileHeader[10];

	unsigned int infoHeaderSize;
	if (fread(&infoHeaderSize, 1, 4, pFile) != 4) { fclose(pFile); return; }
	if (infoHeaderSize != 40) { fclose(pFile); return; }

	int w = 0, h = 0;
	unsigned short planes = 0, bpp = 0;
	unsigned int compression = 0;
	if (fread(&w, 4, 1, pFile) != 1 || fread(&h, 4, 1, pFile) != 1) { fclose(pFile); return; }
	if (fread(&planes, 2, 1, pFile) != 1 || fread(&bpp, 2, 1, pFile) != 1) { fclose(pFile); return; }
	if (fread(&compression, 4, 1, pFile) != 1) { fclose(pFile); return; }
	if (compression != 0) { fclose(pFile); return; }
	fseek(pFile, dataOffset, SEEK_SET);
	int bytesPerPixel = bpp / 8;
	int rowSize = (w * bytesPerPixel + 3) & ~3;
	unsigned char *data = (unsigned char*)malloc(rowSize * h);
	if (fread(data, 1, rowSize * h, pFile) != (size_t)(rowSize * h)) { free(data); fclose(pFile); return; }

	unsigned char *pixels = (unsigned char*)malloc(w * h * bytesPerPixel);
	for (int y = 0; y < h; ++y) {
		unsigned char* src = data + (h - 1 - y) * rowSize;
		unsigned char* dst = pixels + (y * w * bytesPerPixel);
		for (int x = 0; x < w; ++x) {
			dst[x * bytesPerPixel + 0] = src[x * bytesPerPixel + 2];
			dst[x * bytesPerPixel + 1] = src[x * bytesPerPixel + 1];
			dst[x * bytesPerPixel + 2] = src[x * bytesPerPixel + 0];
			if (bytesPerPixel == 4) dst[x * bytesPerPixel + 3] = src[x * bytesPerPixel + 3];
		}
	}

	fclose(pFile);

	glGenTextures(1, textureID);
	glBindTexture(GL_TEXTURE_2D, *textureID);
	gluBuild2DMipmaps(GL_TEXTURE_2D, bytesPerPixel == 4 ? GL_RGBA : GL_RGB, w, h, bytesPerPixel == 4 ? GL_RGBA : GL_RGB, GL_UNSIGNED_BYTE, pixels);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap ? GL_REPEAT : GL_CLAMP);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap ? GL_REPEAT : GL_CLAMP);

	if (pixels) free(pixels);
}
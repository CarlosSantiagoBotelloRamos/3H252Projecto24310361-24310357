/* stb_image - v2.28 - public domain image loader - http://nothings.org/stb
   Quick lightweight single-file image loading library for JPEG/PNG/BMP/TGA.
   This is a trimmed distribution suitable for simple use in this project.
   Full original header at: https://github.com/nothings/stb/blob/master/stb_image.h
*/

#ifndef STB_IMAGE_H
#define STB_IMAGE_H

#ifdef __cplusplus
extern "C" {
#endif

extern unsigned char *stbi_load(char const *filename, int *x, int *y, int *channels_in_file, int desired_channels);
extern void stbi_image_free(void *retval_from_stbi_load);

#ifdef __cplusplus
}
#endif

#endif // STB_IMAGE_H

// stb_image.h - v2.28 - public domain image loader - http://nothings.org/stb
// by Sean Barrett

#ifndef STB_IMAGE_H
#define STB_IMAGE_H

#ifdef __cplusplus
extern "C"
{
#endif

// DOCUMENTATION
//
// Limitations:
//    - no 16-bit-per-channel PNGs
//    - no JPEGs with arithmetic coding
//    - GIF always returns *comp=4
//
// Basic usage (see HDR discussion below for HDR usage):
//    int x,y,n;
//    unsigned char *data = stbi_load(filename, &x, &y, &n, 0);
//    // ... process data if not NULL ...
//    // ... x = width, y = height, n = # 8-bit components per pixel ...
//    // ... replace '0' with '1'..'4' to force that many components per pixel
//    // ... but 'n' will always be the number that it would have been if you said 0
//    stbi_image_free(data);
//
// Standard parameters:
//    int *x, int *y, int *channels_in_file
//    desired_channels = 0: return # channels in image file
//    desired_channels = 1: grayscale
//    desired_channels = 2: grayscale + alpha
//    desired_channels = 3: RGB
//    desired_channels = 4: RGBA
//
// The return value from an image loader is an unsigned char* which points to the pixel data,
// or NULL on an allocation failure or if the image is corrupt or invalid.
// The pixel data consists of *y scanlines of *x pixels, with each pixel consisting
// of N interleaved 8-bit components; the first pixel pointed to is top-left-most in the image.
// There is no padding between image scanlines.
//
// An allocated image buffer must be freed with stbi_image_free(data)
//
// To load from memory, use stbi_load_from_memory(), which takes a pointer to the data and the length
//
// HDR functions return a float* instead of unsigned char*,
// and the values are encoded as linear floats in the range [0,inf).
//
// Animated GIFs are loaded with stbi_load_gif_from_file() or stbi_load_gif_from_memory().
// The frames are returned as an array of pointers to frame buffers.
// The delays are returned as an array of integers.
// The caller must free the returned arrays with stbi_image_free() for each frame,
// and then free the arrays themselves.
//
// TGA loader supports uncompressed and RLE-compressed TGA files.
//
// JPEG loader supports baseline JPEG (no progressive JPEGs).
//
// PNG loader supports all PNGs except 16-bit-per-channel files.
//
// BMP loader supports 1, 4, 8, 16, 24, and 32-bit BMP files.
//
// PSD loader supports PSD files with 8 or 16 bits per channel.
//
// HDR loader supports Radiance RGBE files.
//
// PIC loader supports Softimage PIC files.
//
// PNM loader supports PBM, PGM, PPM, and PAM files.
//
// If you define STBI_NO_STDIO, then the library will not use stdio.h,
// and you must provide a file interface (see below).
//
// If you define STBI_NO_HDR, then the HDR functions will not be compiled.
//
// If you define STBI_NO_LINEAR, then the HDR functions will not perform gamma correction.
//
// If you define STBI_NO_GIF, then the GIF functions will not be compiled.
//
// If you define STBI_NO_PSD, then the PSD functions will not be compiled.
//
// If you define STBI_NO_PIC, then the PIC functions will not be compiled.
//
// If you define STBI_NO_PNM, then the PNM functions will not be compiled.
//
// If you define STBI_NO_JPEG, then the JPEG functions will not be compiled.
//
// If you define STBI_NO_PNG, then the PNG functions will not be compiled.
//
// If you define STBI_NO_BMP, then the BMP functions will not be compiled.
//
// If you define STBI_NO_TGA, then the TGA functions will not be compiled.
//
// If you define STBI_NO_HDR, then the HDR functions will not be compiled.
//
// If you define STBI_NO_GIF, then the GIF functions will not be compiled.
//
// If you define STBI_NO_PSD, then the PSD functions will not be compiled.
//
// If you define STBI_NO_PIC, then the PIC functions will not be compiled.
//
// If you define STBI_NO_PNM, then the PNM functions will not be compiled.
//
// If you define STBI_NO_LINEAR, then the HDR functions will not perform gamma correction.
//
// If you define STBI_NO_STDIO, then the library will not use stdio.h,
// and you must provide a file interface (see below).
//
// If you define STBI_FAILURE_USERMSG, the library will use fprintf() to print an error message
// to stderr whenever a load fails.
//
// If you define STBI_MALLOC, STBI_REALLOC, and STBI_FREE, then the library will use these
// functions instead of malloc(), realloc(), and free().
//
// If you define STBI_ASSERT, then the library will use this function instead of assert().
//
// If you define STBI_NO_THREADSAFE, then the library will not use any thread-local storage,
// and will not be thread-safe.
//
// If you define STBI_WINDOWS_UTF8, then the library will use Windows-specific functions
// to handle UTF-8 filenames.
//
// If you define STBI_MAX_DIMENSIONS, then the library will reject images with dimensions
// larger than this value.
//
// If you define STBI_NO_HDR, then the HDR functions will not be compiled.
//
// If you define STBI_NO_LINEAR, then the HDR functions will not perform gamma correction.
//
// If you define STBI_NO_GIF, then the GIF functions will not be compiled.
//
// If you define STBI_NO_PSD, then the PSD functions will not be compiled.
//
// If you define STBI_NO_PIC, then the PIC functions will not be compiled.
//
// If you define STBI_NO_PNM, then the PNM functions will not be compiled.
//
// If you define STBI_NO_JPEG, then the JPEG functions will not be compiled.
//
// If you define STBI_NO_PNG, then the PNG functions will not be compiled.
//
// If you define STBI_NO_BMP, then the BMP functions will not be compiled.
//
// If you define STBI_NO_TGA, then the TGA functions will not be compiled.
//
// If you define STBI_NO_HDR, then the HDR functions will not be compiled.
//
// If you define STBI_NO_GIF, then the GIF functions will not be compiled.
//
// If you define STBI_NO_PSD, then the PSD functions will not be compiled.
//
// If you define STBI_NO_PIC, then the PIC functions will not be compiled.
//
// If you define STBI_NO_PNM, then the PNM functions will not be compiled.
//
// If you define STBI_NO_LINEAR, then the HDR functions will not perform gamma correction.
//
// If you define STBI_NO_STDIO, then the library will not use stdio.h,
// and you must provide a file interface (see below).
//
// If you define STBI_FAILURE_USERMSG, the library will use fprintf() to print an error message
// to stderr whenever a load fails.
//
// If you define STBI_MALLOC, STBI_REALLOC, and STBI_FREE, then the library will use these
// functions instead of malloc(), realloc(), and free().
//
// If you define STBI_ASSERT, then the library will use this function instead of assert().
//
// If you define STBI_NO_THREADSAFE, then the library will not use any thread-local storage,
// and will not be thread-safe.
//
// If you define STBI_WINDOWS_UTF8, then the library will use Windows-specific functions
// to handle UTF-8 filenames.
//
// If you define STBI_MAX_DIMENSIONS, then the library will reject images with dimensions
// larger than this value.
//
// If you define STBI_NO_HDR, then the HDR functions will not be compiled.
//
// If you define STBI_NO_LINEAR, then the HDR functions will not perform gamma correction.
//
// If you define STBI_NO_GIF, then the GIF functions will not be compiled.
//
// If you define STBI_NO_PSD, then the PSD functions will not be compiled.
//
// If you define STBI_NO_PIC, then the PIC functions will not be compiled.
//
// If you define STBI_NO_PNM, then the PNM functions will not be compiled.
//
// If you define STBI_NO_JPEG, then the JPEG functions will not be compiled.
//
// If you define STBI_NO_PNG, then the PNG functions will not be compiled.
//
// If you define STBI_NO_BMP, then the BMP functions will not be compiled.
//
// If you define STBI_NO_TGA, then the TGA functions will not be compiled.
//
// If you define STBI_NO_HDR, then the HDR functions will not be compiled.
//
// If you define STBI_NO_GIF, then the GIF functions will not be compiled.
//
// If you define STBI_NO_PSD, then the PSD functions will not be compiled.
//
// If you define STBI_NO_PIC, then the PIC functions will not be compiled.
//
// If you define STBI_NO_PNM, then the PNM functions will not be compiled.
//
// If you define STBI_NO_LINEAR, then the HDR functions will not perform gamma correction.
//
// If you define STBI_NO_STDIO, then the library will not use stdio.h,
// and you must provide a file interface (see below).
//
// If you define STBI_FAILURE_USERMSG, the library will use fprintf() to print an error message
// to stderr whenever a load fails.
//
// If you define STBI_MALLOC, STBI_REALLOC, and STBI_FREE, then the library will use these
// functions instead of malloc(), realloc(), and free().
//
// If you define STBI_ASSERT, then the library will use this function instead of assert().
//
// If you define STBI_NO_THREADSAFE, then the library will not use any thread-local storage,
// and will not be thread-safe.
//
// If you define STBI_WINDOWS_UTF8, then the library will use Windows-specific functions
// to handle UTF-8 filenames.
//
// If you define STBI_MAX_DIMENSIONS, then the library will reject images with dimensions
// larger than this value.
//
// If you define STBI_NO_HDR, then the HDR functions will not be compiled.
//
// If you define STBI_NO_LINEAR, then the HDR functions will not perform gamma correction.
//
// If you define STBI_NO_GIF, then the GIF functions will not be compiled.
//
// If you define STBI_NO_PSD, then the PSD functions will not be compiled.
//
// If you define STBI_NO_PIC, then the PIC functions will not be compiled.
//
// If you define STBI_NO_PNM, then the PNM functions will not be compiled.
//
// If you define STBI_NO_JPEG, then the JPEG functions will not be compiled.
//
// If you define STBI_NO_PNG, then the PNG functions will not be compiled.
//
// If you define STBI_NO_BMP, then the BMP functions will not be compiled.
//
// If you define STBI_NO_TGA, then the TGA functions will not be compiled.
//
// If you define STBI_NO_HDR, then the HDR functions will not be compiled.
//
// If you define STBI_NO_GIF, then the GIF functions will not be compiled.
//
// If you define STBI_NO_PSD, then the PSD functions will not be compiled.
//
// If you define STBI_NO_PIC, then the PIC functions will not be compiled.
//
// If you define STBI_NO_PNM, then the PNM functions will not be compiled.
//
// If you define STBI_NO_LINEAR, then the HDR functions will not perform gamma correction.
//
// If you define STBI_NO_STDIO, then the library will not use stdio.h,
// and you must provide a file interface (see below).
//
// If you define STBI_FAILURE_USERMSG, the library will use fprintf() to print an error message
// to stderr whenever a load fails.
//
// If you define STBI_MALLOC, STBI_REALLOC, and STBI_FREE, then the library will use these
// functions instead of malloc(), realloc(), and free().
//
// If you define STBI_ASSERT, then the library will use this function instead of assert().
//
// If you define STBI_NO_THREADSAFE, then the library will not use any thread-local storage,
// and will not be thread-safe.
//
// If you define STBI_WINDOWS_UTF8, then the library will use Windows-specific functions
// to handle UTF-8 filenames.
//
// If you define STBI_MAX_DIMENSIONS, then the library will reject images with dimensions
// larger than this value.

#define STBI_VERSION 2.28

int stbi_is_hdr_from_memory(const unsigned char *buffer, int len);
int stbi_is_hdr(char const *filename);

float *stbi_loadf_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *comp, int req_comp);
float *stbi_loadf(char const *filename, int *x, int *y, int *comp, int req_comp);

unsigned char *stbi_load_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *comp, int req_comp);
unsigned char *stbi_load(char const *filename, int *x, int *y, int *comp, int req_comp);

int stbi_info_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *comp);
int stbi_info(char const *filename, int *x, int *y, int *comp);

void stbi_image_free(void *retval_from_stbi_load);

typedef struct
{
    int width, height, channels;
    unsigned char *data;
} stbi_uc; // unsigned char image

typedef struct
{
    int width, height, channels;
    float *data;
} stbi_f; // float image

// Animated GIF support
int stbi_load_gif_from_memory(const unsigned char *buffer, int len, int **delays, unsigned char ***out, int *x, int *y, int *z, int *comp, int req_comp);
int stbi_load_gif_from_file(FILE *f, int **delays, unsigned char ***out, int *x, int *y, int *z, int *comp, int req_comp);

// TGA functions
unsigned char *stbi_load_tga_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *comp, int req_comp);
unsigned char *stbi_load_tga(char const *filename, int *x, int *y, int *comp, int req_comp);

// HDR functions
float *stbi_load_hdr_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *comp, int req_comp);
float *stbi_load_hdr(char const *filename, int *x, int *y, int *comp, int req_comp);

// PSD functions
unsigned char *stbi_load_psd_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *comp, int req_comp);
unsigned char *stbi_load_psd(char const *filename, int *x, int *y, int *comp, int req_comp);

// PIC functions
unsigned char *stbi_load_pic_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *comp, int req_comp);
unsigned char *stbi_load_pic(char const *filename, int *x, int *y, int *comp, int req_comp);

// PNM functions
unsigned char *stbi_load_pnm_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *comp, int req_comp);
unsigned char *stbi_load_pnm(char const *filename, int *x, int *y, int *comp, int req_comp);

// BMP functions
unsigned char *stbi_load_bmp_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *comp, int req_comp);
unsigned char *stbi_load_bmp(char const *filename, int *x, int *y, int *comp, int req_comp);

// JPEG functions
unsigned char *stbi_load_jpg_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *comp, int req_comp);
unsigned char *stbi_load_jpg(char const *filename, int *x, int *y, int *comp, int req_comp);

// PNG functions
unsigned char *stbi_load_png_from_memory(const unsigned char *buffer, int len, int *x, int *y, int *comp, int req_comp);
unsigned char *stbi_load_png(char const *filename, int *x, int *y, int *comp, int req_comp);

// Image writing functions
int stbi_write_png(char const *filename, int w, int h, int comp, const void *data, int stride_in_bytes);
int stbi_write_bmp(char const *filename, int w, int h, int comp, const void *data);
int stbi_write_tga(char const *filename, int w, int h, int comp, const void *data);
int stbi_write_jpg(char const *filename, int w, int h, int comp, const void *data, int quality);
int stbi_write_hdr(char const *filename, int w, int h, int comp, const float *data);
int stbi_write_pnm(char const *filename, int w, int h, int comp, const void *data);

// Image resizing functions
void stbi_set_flip_vertically_on_load(int flag_true_if_should_flip);
void stbi_set_flip_vertically_on_write(int flag_true_if_should_flip);
void stbi_flip_vertically_on_write(int flag_true_if_should_flip);
void stbi_flip_vertically(unsigned char *image, int width, int height, int channels);
void stbi_flip_vertically_f(float *image, int width, int height, int channels);

// Image resizing functions
unsigned char *stbi_resize(const unsigned char *orig_data, int orig_w, int orig_h, int orig_comp, int new_w, int new_h, int new_comp, int req_comp);
unsigned char *stbi_resize_single_channel(const unsigned char *orig_data, int orig_w, int orig_h, int new_w, int new_h);
unsigned char *stbi_resize_uint8(const unsigned char *orig_data, int orig_w, int orig_h, int orig_comp, int new_w, int new_h, int new_comp, int req_comp);
float *stbi_resize_float(const float *orig_data, int orig_w, int orig_h, int orig_comp, int new_w, int new_h, int new_comp, int req_comp);

// Image cropping functions
unsigned char *stbi_crop(const unsigned char *orig_data, int orig_w, int orig_h, int orig_comp, int x, int y, int w, int h, int new_comp);
float *stbi_cropf(const float *orig_data, int orig_w, int orig_h, int orig_comp, int x, int y, int w, int h, int new_comp);

// Image flipping functions
void stbi_flip_horizontally(unsigned char *image, int width, int height, int channels);
void stbi_flip_horizontally_f(float *image, int width, int height, int channels);

// Image rotation functions
unsigned char *stbi_rotate_left(unsigned char *image, int width, int height, int channels);
unsigned char *stbi_rotate_right(unsigned char *image, int width, int height, int channels);
float *stbi_rotate_left_f(float *image, int width, int height, int channels);
float *stbi_rotate_right_f(float *image, int width, int height, int channels);

// Image color space conversion functions
unsigned char *stbi_convert_iphone_png_to_rgb(const unsigned char *buffer, int len, int *x, int *y, int *comp, int req_comp);

// Image scaling functions
int stbi__vertically_flip_on_load = 0;
int stbi__vertically_flip_on_write = 0;

// Internal functions (do not use directly)
void stbi__register_loaders(void);
void stbi__unregister_loaders(void);

#ifdef __cplusplus
}
#endif

// Implementation (included when this header is included from a .c file)
#ifdef STB_IMAGE_IMPLEMENTATION

// ... implementation details ... (omitted for brevity)

#endif // STB_IMAGE_IMPLEMENTATION

#endif // STB_IMAGE_H

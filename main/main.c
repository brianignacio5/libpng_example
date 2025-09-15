/*
 * SPDX-FileCopyrightText: 2010-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include "png.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

extern const uint8_t in_png_start[] asm("_binary_in_png_start");
extern const uint8_t in_png_end[] asm("_binary_in_png_end");

void app_main(void) {
  png_image image;
  memset(&image, 0, (sizeof image));
  image.version = PNG_IMAGE_VERSION;

  const uint8_t *buf = &in_png_start[0];
  const size_t buf_len = in_png_end - in_png_start;

  const size_t expected_width = 522;
  const size_t expected_height = 52;

  png_image_begin_read_from_memory(&image, buf, buf_len);

  image.format = PNG_FORMAT_GRAY;
  int stride = PNG_IMAGE_ROW_STRIDE(image);
  int buf_size = PNG_IMAGE_SIZE(image);

  // Allocate memory for image data
  uint8_t *image_data = (uint8_t *)malloc(buf_size);
  
  // Read the image data
  png_image_finish_read(&image, NULL, image_data, stride, NULL);

  // Print basic info
  printf("Image data address: %p\n", image_data);
  printf("Image size: %d bytes\n", buf_size);
  printf("Width: %u, Height: %u\n", image.width, image.height);
}

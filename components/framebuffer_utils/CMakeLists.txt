idf_component_register(
  SRCS "screenController.c" "framebuffer.c" "vfx.c" "layer.c"
  INCLUDE_DIRS "include"
  REQUIRES esp_lcd driver
)

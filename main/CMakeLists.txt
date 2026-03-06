idf_component_register(
	SRCS "main.c"
	INCLUDE_DIRS "."
	REQUIRES esp_lcd driver
	REQUIRES framebuffer_utils
	REQUIRES vfxControllers
	# EMBED_FILES "test.area"
	EMBED_FILES "vs.logo" "alli.bin"
)

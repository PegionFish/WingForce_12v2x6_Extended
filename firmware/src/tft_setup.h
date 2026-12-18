#define ILI9488_DRIVER

#define TFT_WIDTH  320
#define TFT_HEIGHT 480

#define TFT_MISO  12
#define TFT_MOSI  14
#define TFT_SCLK  13
#define TFT_CS    5
#define TFT_DC    7
#define TFT_RST   6

#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_GFXFF
#define SMOOTH_FONT

#define SPI_FREQUENCY  27000000
#define USE_HSPI_PORT
#define TFT_INVERSION_ON

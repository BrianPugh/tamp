#include <stdio.h>
#include <string.h>

#include "tamp/compressor.h"
#include "tamp/decompressor.h"

static const unsigned char message[] =
    "the quick brown fox jumped over the lazy dog. "
    "the quick brown fox jumped over the lazy dog. "
    "the quick brown fox jumped over the lazy dog.";

static unsigned char window_buffer[1 << 10];
static unsigned char compressed[sizeof(message) * 2 + 16];
static unsigned char decompressed[sizeof(message)];

int main(void) {
    TampConf conf;
    memset(&conf, 0, sizeof(conf));
    conf.window = 10;
    conf.literal = 8;

    TampCompressor compressor;
    if (tamp_compressor_init(&compressor, &conf, window_buffer) != TAMP_OK) return 1;

    size_t compressed_size = 0, consumed = 0;
    tamp_res res = tamp_compressor_compress_and_flush(&compressor, compressed, sizeof(compressed), &compressed_size,
                                                      message, sizeof(message), &consumed, true);
    if (res != TAMP_OK) return 2;

    TampDecompressor decompressor;
    if (tamp_decompressor_init(&decompressor, NULL, window_buffer, 10) != TAMP_OK) return 3;

    size_t decompressed_size = 0;
    consumed = 0;
    res = tamp_decompressor_decompress(&decompressor, decompressed, sizeof(decompressed), &decompressed_size,
                                       compressed, compressed_size, &consumed);
    if (res != TAMP_OK && res != TAMP_INPUT_EXHAUSTED) return 4;

    if (decompressed_size != sizeof(message)) return 5;
    if (memcmp(decompressed, message, sizeof(message)) != 0) return 6;
    printf("round-trip OK: %u -> %u -> %u bytes\n", (unsigned)sizeof(message), (unsigned)compressed_size,
           (unsigned)decompressed_size);
    return 0;
}

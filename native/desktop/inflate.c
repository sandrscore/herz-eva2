/* zlib on Linux, miniz on Windows */
#include "inflate.h"
#include <limits.h>
#ifdef EVA2_MINIZ
#include <miniz_tinfl.h>
#else
#include <zlib.h>
#endif

bool desktop_inflate(void *out, size_t size, const void *in, size_t packed)
{
    if (size > INT_MAX || packed > INT_MAX)
        return false;
#ifdef EVA2_MINIZ
    return tinfl_decompress_mem_to_mem(out, size, in, packed, 0) == size;
#else
    z_stream stream = {.next_in = (Bytef *)in, .avail_in = packed, .next_out = out, .avail_out = size};
    if (inflateInit2(&stream, -MAX_WBITS) != Z_OK)
        return false;
    bool done = inflate(&stream, Z_FINISH) == Z_STREAM_END && stream.total_out == size;
    inflateEnd(&stream);
    return done;
#endif
}

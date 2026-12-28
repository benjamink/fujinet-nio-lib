#include "fn_file_internal.h"

uint8_t fn_file_copy(fn_file_io_t *io, const char *src, const char *dest,
                     uint32_t offset, uint16_t max_bytes, uint8_t flags,
                     fn_file_copy_t *out)
{
    uint16_t at, length;
    size_t n;
    uint8_t result;
    if (!out || !io || !dest || !dest[0] || io->capacity < 12) return FN_ERR_INVALID;
    n = strlen(dest);
    if (n > io->capacity - 12u) return FN_ERR_INVALID; /* so that n + 9 fits 16 bits */
    at = fn_file_prefix(io, src, (uint16_t)(n + 9));
    if (!at) return FN_ERR_INVALID;
    FN_PUT_LE16(io->buffer + at, n);
    memcpy(io->buffer + at + 2, dest, n);
    at = (uint16_t)(at + 2 + n);
    FN_PUT_LE32(io->buffer + at, offset);
    FN_PUT_LE16(io->buffer + at + 4, max_bytes);
    io->buffer[at + 6] = flags;
    result = fn_file_call(io, FN_CMD_FILE_COPY, (uint16_t)(at + 7), 12, &length);
    if (result) return result;
    if (length != 12) return FN_ERR_IO;
    out->flags = io->buffer[1];
    out->next_offset = FN_GET_LE32(io->buffer + 4);
    out->total_bytes = FN_GET_LE32(io->buffer + 8);
    return FN_OK;
}

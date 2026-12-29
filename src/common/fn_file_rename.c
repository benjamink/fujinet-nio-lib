#include "fn_file_internal.h"

uint8_t fn_file_rename(fn_file_io_t *io, const char *uri, const char *dest,
                       uint8_t *exists)
{
    uint16_t at, length;
    size_t n;
    uint8_t result;
    if (!exists || !io || !dest || !dest[0]) return FN_ERR_INVALID;
    n = strlen(dest);
    if (io->capacity < 2 || n > io->capacity - 2u) return FN_ERR_INVALID; /* so that n + 2 fits 16 bits */
    at = fn_file_prefix(io, uri, (uint16_t)(n + 2));
    if (!at) return FN_ERR_INVALID;
    FN_PUT_LE16(io->buffer + at, n);
    memcpy(io->buffer + at + 2, dest, n);
    result = fn_file_call(io, FN_CMD_FILE_RENAME, (uint16_t)(at + 2 + n), 4, &length);
    if (result) return result;
    if (length != 4) return FN_ERR_IO;
    *exists = (uint8_t)(io->buffer[1] & 1);
    return FN_OK;
}

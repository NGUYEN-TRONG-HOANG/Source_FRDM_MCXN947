#ifndef CRC32_UTIL_H_
#define CRC32_UTIL_H_

#include <stdint.h>
#include <stddef.h>

static uint32_t crc32_update_byte(uint32_t crc, uint8_t data)
{
   crc ^= data;

   for (int k = 0; k < 8; k++) {
       uint32_t mask = -(crc & 1u);
       crc = (crc >> 1) ^ (0xEDB88320u & mask);
   }

   return crc;
}

static uint32_t crc32_compute_u8(const uint8_t *data, size_t len)
{
   uint32_t crc = 0xFFFFFFFFu;

   for (size_t i = 0; i < len; i++) {
       crc = crc32_update_byte(crc, data[i]);
   }

   return ~crc;
}

static uint32_t crc32_compute_i8(const int8_t *data, size_t len)
{
   return crc32_compute_u8((const uint8_t *)data, len);
}

#endif // CRC32_UTIL_H_

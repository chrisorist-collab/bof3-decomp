#ifndef AUDIO_SEP_H
#define AUDIO_SEP_H

#include "platform/types.h"

/* A SEP sequence package (EMI entry type 10): a file header, then per sequence
 * a header and its event data. libsnd's SsSepOpen reads the package through
 * the table g_SelectionEffectVoices; the fields are measured over all 119 retail packages
 * (@source: wiki:formats/audio#sep-package). Multi-byte
 * fields are big-endian and unaligned, so the headers are byte arrays. */
#define SEP_MAGIC_SIZE           4
#define SEP_FILE_HEADER_SIZE     6
#define SEP_SEQUENCE_HEADER_SIZE 13

#define SEP_VERSION_BYTES        2
#define SEP_SEQUENCE_ID_BYTES    2
#define SEP_RESOLUTION_BYTES     2
#define SEP_TEMPO_BYTES          3
#define SEP_TIME_SIGNATURE_BYTES 2
#define SEP_EVENT_SIZE_BYTES     4

typedef struct SepFileHeader {
    u8 magic[SEP_MAGIC_SIZE];      /* 0x00 bytes 70 51 45 53 */
    u8 version[SEP_VERSION_BYTES]; /* 0x04 u16 big-endian, 0 in every retail package */
} SepFileHeader;

ASSERT_SIZE(SepFileHeader, SEP_FILE_HEADER_SIZE);

typedef struct SepSequenceHeader {
    u8 sequence_id[SEP_SEQUENCE_ID_BYTES]; /* 0x00 u16 big-endian, 0..3 */
    u8 resolution[SEP_RESOLUTION_BYTES]; /* 0x02 u16 big-endian, ticks per quarter note, 48 in every retail sequence */
    u8 tempo[SEP_TEMPO_BYTES];           /* 0x04 big-endian microseconds per quarter note */
    u8 time_signature[SEP_TIME_SIGNATURE_BYTES]; /* 0x07 */
    u8 data_size[SEP_EVENT_SIZE_BYTES];          /* 0x09 u32 big-endian, bytes of event data that follow */
} SepSequenceHeader;

ASSERT_OFFSET(SepSequenceHeader, sequence_id, 0x00);
ASSERT_OFFSET(SepSequenceHeader, resolution, 0x02);
ASSERT_OFFSET(SepSequenceHeader, tempo, 0x04);
ASSERT_OFFSET(SepSequenceHeader, time_signature, 0x07);
ASSERT_OFFSET(SepSequenceHeader, data_size, 0x09);
ASSERT_SIZE(SepSequenceHeader, SEP_SEQUENCE_HEADER_SIZE);

#endif

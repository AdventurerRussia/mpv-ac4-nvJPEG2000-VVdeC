/*
 * Copyright (c) 2026 Antigravity / mpv-ac4 project
 *
 * This file is part of FFmpeg.
 *
 * FFmpeg is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * FFmpeg is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with FFmpeg; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 */

#include <limits.h>

#include "avcodec.h"
#include "parser_internal.h"

#define AV2_OBU_CLOSED_LOOP_KF 4
#define AV2_OBU_OPEN_LOOP_KF   5

static int read_leb128(const uint8_t *buf, int buf_size, size_t *val)
{
    uint64_t v = 0;
    for (int i = 0; i < 8; i++) {
        if (i >= buf_size)
            return -1;
        uint8_t b = buf[i];
        v |= ((uint64_t)(b & 0x7f)) << (i * 7);
        if (!(b & 0x80)) {
            if (v > INT_MAX)
                return -1;
            *val = (size_t)v;
            return i + 1;
        }
    }
    return -1;
}

static int av2_parser_parse(AVCodecParserContext *s,
                            AVCodecContext *avctx,
                            const uint8_t **poutbuf, int *poutbuf_size,
                            const uint8_t *buf, int buf_size)
{
    int pos = 0;
    int is_key = 0;

    *poutbuf      = buf;
    *poutbuf_size = buf_size;

    while (pos < buf_size) {
        size_t obu_size = 0;
        int leb_len = read_leb128(buf + pos, buf_size - pos, &obu_size);
        if (leb_len < 0 || pos + leb_len >= buf_size)
            break;

        if (obu_size == 0 || obu_size > (size_t)(buf_size - pos - leb_len))
            break;

        uint8_t hdr = buf[pos + leb_len];
        int obu_type = (hdr & 0x7c) >> 2;
        if (obu_type == AV2_OBU_CLOSED_LOOP_KF || obu_type == AV2_OBU_OPEN_LOOP_KF) {
            is_key = 1;
            break;
        }
        pos += leb_len + (int)obu_size;
    }

    s->key_frame = is_key;
    s->pict_type = is_key ? AV_PICTURE_TYPE_I : AV_PICTURE_TYPE_P;

    return buf_size;
}

const FFCodecParser ff_av2_parser = {
    PARSER_CODEC_LIST(AV_CODEC_ID_AV2),
    .parse = av2_parser_parse,
};

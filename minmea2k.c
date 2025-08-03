#include "minmea2k.h"

uint8_t pack_left_shift_u8(const uint8_t value, const uint8_t shift, const uint8_t mask) {
    return (uint8_t) ((uint8_t) (value << shift) & mask);
}

uint8_t pack_left_shift_u16(const uint16_t value, const uint8_t shift, const uint8_t mask) {
    return (uint8_t) ((uint8_t) (value << shift) & mask);
}

uint8_t pack_left_shift_u32(const uint32_t value, const uint8_t shift, const uint8_t mask) {
    return (uint8_t) ((uint8_t) (value << shift) & mask);
}

uint8_t pack_left_shift_u64(const uint64_t value, const uint8_t shift, const uint8_t mask) {
    return (uint8_t) ((uint8_t) (value << shift) & mask);
}

uint8_t pack_right_shift_u8(const uint8_t value, const uint8_t shift, const uint8_t mask) {
    return (uint8_t) ((uint8_t) (value >> shift) & mask);
}

uint8_t pack_right_shift_u16(const uint16_t value, const uint8_t shift, const uint8_t mask) {
    return (uint8_t) ((uint8_t) (value >> shift) & mask);
}

uint8_t pack_right_shift_u32(const uint32_t value, const uint8_t shift, const uint8_t mask) {
    return (uint8_t) ((uint8_t) (value >> shift) & mask);
}

uint8_t pack_right_shift_u64(const uint64_t value, const uint8_t shift, const uint8_t mask) {
    return (uint8_t) ((uint8_t) (value >> shift) & mask);
}

uint16_t unpack_left_shift_u16(const uint8_t value, const uint8_t shift, const uint8_t mask) {
    return (uint16_t) ((uint16_t) (value & mask) << shift);
}

uint32_t unpack_left_shift_u32(const uint8_t value, const uint8_t shift, const uint8_t mask) {
    return (uint32_t) ((uint32_t) (value & mask) << shift);
}

uint64_t unpack_left_shift_u64(const uint8_t value, const uint8_t shift, const uint8_t mask) {
    return (uint64_t) ((uint64_t) (value & mask) << shift);
}

uint8_t unpack_right_shift_u8(const uint8_t value, const uint8_t shift, const uint8_t mask) {
    return (uint8_t) ((uint8_t) (value & mask) >> shift);
}

uint16_t unpack_right_shift_u16(const uint8_t value, const uint8_t shift, const uint8_t mask) {
    return (uint16_t) ((uint16_t) (value & mask) >> shift);
}

uint32_t unpack_right_shift_u32(const uint8_t value, const uint8_t shift, const uint8_t mask) {
    return (uint32_t) ((uint32_t) (value & mask) >> shift);
}

uint64_t unpack_right_shift_u64(const uint8_t value, const uint8_t shift, const uint8_t mask) {
    return (uint64_t) ((uint64_t) (value & mask) >> shift);
}

uint32_t minmea2k_can_id_to_pgn(const uint32_t can_id, uint8_t *src, uint8_t *dest, uint8_t *pri) {
    // The source address is the lowest 8 bits
    if (src) {
        *src = (uint8_t) can_id;
    }

    // The priority are the highest 3 bits
    if (pri) {
        *pri = (uint8_t) (can_id >> 26 & 7);
    }

    // Most significant byte
    const uint32_t MS = can_id >> 24 & 0x03;

    // PDU format byte
    const uint32_t PF = can_id >> 16 & 0xFF;

    // PDU specific byte
    const uint32_t PS = can_id >> 8 & 0xFF;

    uint32_t pgn;
    if (PF > 239) {
        // PDU2 format, the destination is implied global and the PGN is extended.
        if (dest) {
            *dest = 0xFF;
        }
        pgn = MS << 16 | PF << 8 | PS;
    } else {
        // PDU1 format, the PDU Specific field contains the destination address.
        if (dest) {
            *dest = PS;
        }
        pgn = MS << 16 | PF << 8;
    }
    return pgn;
}

int minmea2k_unpack_iso_address_claim(t_minmea2k_iso_address_claim *dst, const uint8_t *src, const size_t size) {
    if (size < PGN_SIZE_ISO_ADDRESS_CLAIM) {
        return -1;
    }

    dst->unique_number = unpack_right_shift_u32(src[0], 0u, 0xffu);
    dst->unique_number |= unpack_left_shift_u32(src[1], 8u, 0xffu);
    dst->unique_number |= unpack_left_shift_u32(src[2], 16u, 0x1fu);
    dst->manufacturer_code = unpack_right_shift_u16(src[2], 5u, 0xe0u);
    dst->manufacturer_code |= unpack_left_shift_u16(src[3], 3u, 0xffu);
    dst->device_instance_lower = unpack_right_shift_u8(src[4], 0u, 0x07u);
    dst->device_instance_upper = unpack_right_shift_u8(src[4], 3u, 0xf8u);
    dst->device_function = unpack_right_shift_u8(src[5], 0u, 0xffu);
    dst->spare = unpack_right_shift_u8(src[6], 0u, 0x01u);
    dst->device_class = unpack_right_shift_u8(src[6], 1u, 0xfeu);
    dst->system_instance = unpack_right_shift_u8(src[7], 0u, 0x0fu);
    dst->industry_group = unpack_right_shift_u8(src[7], 4u, 0x70u);
    dst->arbitrary_address_capable = unpack_right_shift_u8(src[7], 7u, 0x80u);
    return 0;
}

int minmea2k_unpack_engine_parameters_ru(t_minmea2k_engine_parameters_ru *dst, const uint8_t *src, const size_t size) {
    if (size < PGN_SIZE_ENGINE_PARAMETERS_RU) {
        return -1;
    }

    dst->instance = unpack_right_shift_u8(src[0], 0u, 0xffu);
    uint16_t rpm = unpack_right_shift_u16(src[1], 0u, 0xffu);
    rpm |= unpack_left_shift_u16(src[2], 8u, 0xffu);
    dst->rpm = rpm * 0.25;
    uint16_t boost_pressure = unpack_right_shift_u16(src[3], 0u, 0xffu);
    boost_pressure |= unpack_left_shift_u16(src[4], 8u, 0xffu);
    dst->boost_pressure = boost_pressure * 100;
    dst->tilt_trim = (int8_t) unpack_right_shift_u8(src[5], 0u, 0xffu);
    return 0;
}

int minmea2k_unpack_engine_parameters_d(t_minmea2k_engine_parameters_d *dst, const uint8_t *src, const size_t size) {
    if (size < 8u) {
        return -1;
    }

    const uint8_t sequence_id = src[0] & 0xE0;
    const uint8_t sequence_counter = src[0] & 0x1F;

    if (dst->fast_packet.sequence_id != sequence_id) {
        memset(dst->fast_packet.data, 0, sizeof(dst->fast_packet.data));
        dst->fast_packet.bytes_received = 0;
        dst->fast_packet.sequence_id = sequence_id;
    }

    if (sequence_counter > 3) {
        return -1;
    }

    if (sequence_counter == 0) {
        memset(dst->fast_packet.data, 0, sizeof(dst->fast_packet.data));
        memcpy(dst->fast_packet.data, &src[2], 6);
        dst->fast_packet.bytes_received = 6;
    } else {
        const int offset = 6 + (sequence_counter - 1) * 7;
        memcpy(dst->fast_packet.data + offset, &src[1], 7);
        dst->fast_packet.bytes_received += 7;
    }

    if (dst->fast_packet.bytes_received < PGN_SIZE_ENGINE_PARAMETERS_D) {
        return 0;
    }

    dst->instance = dst->fast_packet.data[0];
    dst->oil_pressure = (dst->fast_packet.data[1] | dst->fast_packet.data[2] << 8) * 100.0;
    dst->oil_temperature = (dst->fast_packet.data[3] | dst->fast_packet.data[4] << 8) * 0.1;
    dst->temperature = (dst->fast_packet.data[5] | dst->fast_packet.data[6] << 8) * 0.01;
    dst->alternator_potential = (dst->fast_packet.data[7] | dst->fast_packet.data[8] << 8) * 0.01;
    dst->fuel_rate = (dst->fast_packet.data[9] | dst->fast_packet.data[10] << 8) * 0.1;
    dst->total_engine_hours = (dst->fast_packet.data[11] | dst->fast_packet.data[12] << 8 |
                               dst->fast_packet.data[13] << 16 | dst->fast_packet.data[14] << 24) /
                              3600.0;
    dst->coolant_pressure = (dst->fast_packet.data[15] | dst->fast_packet.data[16] << 8) * 100.0;
    dst->fuel_pressure = (dst->fast_packet.data[17] | dst->fast_packet.data[18] << 8) * 1000.0;
    dst->discrete_status_1 = dst->fast_packet.data[20] | dst->fast_packet.data[21] << 8;
    dst->discrete_status_2 = dst->fast_packet.data[22] | dst->fast_packet.data[23] << 8;
    dst->engine_load = (int8_t) dst->fast_packet.data[24];
    dst->engine_torque = (int8_t) dst->fast_packet.data[25];
    return 0;
}

int minmea2k_unpack_transmission_parameters_d(t_minmea2k_transmission_parameters_d *dst, const uint8_t *src,
                                              size_t size) {
    dst->instance = unpack_right_shift_u8(src[0], 0u, 0xffu);
    dst->transmission_gear = unpack_right_shift_u8(src[1], 0u, 0x03u);
    // dst->reserved = unpack_right_shift_u8(src[1], 2u, 0xfcu);

    uint16_t oil_pressure = unpack_right_shift_u16(src[2], 0u, 0xffu);
    oil_pressure |= unpack_left_shift_u16(src[3], 8u, 0xffu);
    dst->oil_pressure = oil_pressure * 100;

    uint16_t oil_temperature = unpack_right_shift_u16(src[4], 0u, 0xffu);
    oil_temperature |= unpack_left_shift_u16(src[5], 8u, 0xffu);

    dst->oil_temperature = oil_temperature * 0.1;
    dst->discrete_status_1 = unpack_right_shift_u8(src[6], 0u, 0xffu);
    // dst->reserved7 = unpack_right_shift_u8(src[7], 0u, 0xffu);

    return 0;
}

int minmea2k_unpack_cog_and_sog_ru(t_minmea2k_cog_and_sog_ru *dst, const uint8_t *src, const size_t size) {
    if (size < PGN_SIZE_COG_AND_SOG_RU) {
        return -1;
    }

    dst->sid = unpack_right_shift_u8(src[0], 0u, 0xffu);
    dst->cog_reference = unpack_right_shift_u8(src[1], 0u, 0x03u);

    uint16_t cog = unpack_right_shift_u16(src[2], 0u, 0xffu);
    cog |= unpack_left_shift_u16(src[3], 8u, 0xffu);
    dst->cog = cog * 0.0001;

    uint16_t sog = unpack_right_shift_u16(src[4], 0u, 0xffu);
    sog |= unpack_left_shift_u16(src[5], 8u, 0xffu);
    dst->sog = sog * 0.01;
    return 0;
}

int minmea2k_unpack_position_ru(t_minmea2k_position_ru *dst, const uint8_t *src, const size_t size) {
    if (size < PGN_SIZE_POSITION_RU) {
        return -1;
    }

    uint32_t latitude = unpack_right_shift_u32(src[0], 0u, 0xffu);
    latitude |= unpack_left_shift_u32(src[1], 8u, 0xffu);
    latitude |= unpack_left_shift_u32(src[2], 16u, 0xffu);
    latitude |= unpack_left_shift_u32(src[3], 24u, 0xffu);
    dst->latitude = latitude * 1e-07;

    uint32_t longitude = unpack_right_shift_u32(src[4], 0u, 0xffu);
    longitude |= unpack_left_shift_u32(src[5], 8u, 0xffu);
    longitude |= unpack_left_shift_u32(src[6], 16u, 0xffu);
    longitude |= unpack_left_shift_u32(src[7], 24u, 0xffu);
    dst->longitude = longitude * 1e-07;
    return 0;
}

int minmea2k_unpack_altitude_delta_ru(t_minmea2k_altitude_delta_ru *dst, const uint8_t *src, const size_t size) {
    if (size < PGN_SIZE_ALTITUDE_DELTA_RU) {
        return -1;
    }

    dst->sid = unpack_right_shift_u8(src[0], 0u, 0xffu);
    uint16_t time_delta = unpack_right_shift_u16(src[1], 0u, 0xffu);
    time_delta |= unpack_left_shift_u16(src[2], 8u, 0xffu);
    dst->time_delta = time_delta * 0.1;
    dst->gnss_quality = unpack_right_shift_u8(src[3], 0u, 0x03u);
    dst->direction = unpack_right_shift_u8(src[3], 2u, 0x0cu);
    // dst->reserved = unpack_right_shift_u8(src[3], 4u, 0xf0u);
    uint16_t cog = unpack_right_shift_u16(src[4], 0u, 0xffu);
    cog |= unpack_left_shift_u16(src[5], 8u, 0xffu);
    dst->cog = cog * 0.0001;
    uint16_t altitude_delta = unpack_right_shift_u16(src[6], 0u, 0xffu);
    altitude_delta |= unpack_left_shift_u16(src[7], 8u, 0xffu);
    dst->altitude_delta = altitude_delta * 0.1;
    return 0;
}


int minmea2k_unpack_vessel_heading(t_minmea2k_vessel_heading *dst, const uint8_t *src, const size_t size) {
    if (size < PGN_SIZE_VESSEL_HEADING) {
        return -1;
    }

    dst->sid = unpack_right_shift_u8(src[0], 0u, 0xffu);
    uint16_t heading = unpack_right_shift_u16(src[1], 0u, 0xffu);
    heading |= unpack_left_shift_u16(src[2], 8u, 0xffu);
    dst->heading = heading * 0.0001;
    uint16_t deviation = unpack_right_shift_u16(src[3], 0u, 0xffu);
    deviation |= unpack_left_shift_u16(src[4], 8u, 0xffu);
    dst->deviation = deviation * 0.0001;
    uint16_t variation = unpack_right_shift_u16(src[5], 0u, 0xffu);
    variation |= unpack_left_shift_u16(src[6], 8u, 0xffu);
    dst->variation = variation * 0.0001;
    dst->reference = unpack_right_shift_u8(src[7], 0u, 0x03u);
    // dst->reserved = unpack_right_shift_u8(src[7], 2u, 0xfcu);
    return 0;
}

int minmea2k_unpack_rate_of_turn(t_minmea2k_rate_of_turn *dst, const uint8_t *src, const size_t size) {
    if (size < PGN_SIZE_RATE_OF_TURN) {
        return -1;
    }

    dst->sid = unpack_right_shift_u8(src[0], 0u, 0xffu);
    uint32_t rate = unpack_right_shift_u32(src[1], 0u, 0xffu);
    rate |= unpack_left_shift_u32(src[2], 8u, 0xffu);
    rate |= unpack_left_shift_u32(src[3], 16u, 0xffu);
    rate |= unpack_left_shift_u32(src[4], 24u, 0xffu);
    dst->rate = (int32_t) rate * 3.125e-08;
    return 0;
}

/**
 * @brief Attitude - PGN 127257
 *
 * Field table:
 *
 * | #  | Field Name           | Unit Multiplier | Type                          | Range               |
 * |----|----------------------|-----------------|-------------------------------|---------------------|
 * | 1  | SID                  | N/A             | uint8_t (8 bits unsigned)     | 0..253              |
 * | 2  | Yaw                  | 0.0001 rad      | int16_t (16 bits signed)      | -3.2767..3.2765     |
 * | 3  | Pitch                | 0.0001 rad      | int16_t (16 bits signed)      | -3.2767..3.2765     |
 * | 4  | Roll                 | 0.0001 rad      | int16_t (16 bits signed)      | -3.2767..3.2765     |
 * | 5  | Reserved             | N/A             | uint8_t (8 bits reserved)     | -                   |
 *
 */
int minmea2k_unpack_attitude(t_minmea2k_attitude *dst, const uint8_t *src, const size_t size) {
    if (size < PGN_SIZE_ATTITUDE) {
        return -1;
    }

    dst->sid = unpack_right_shift_u8(src[0], 0u, 0xffu);
    uint16_t yaw = unpack_right_shift_u16(src[1], 0u, 0xffu);
    yaw |= unpack_left_shift_u16(src[2], 8u, 0xffu);
    dst->yaw = (int16_t) yaw * 0.0001;
    uint16_t pitch = unpack_right_shift_u16(src[3], 0u, 0xffu);
    pitch |= unpack_left_shift_u16(src[4], 8u, 0xffu);
    dst->pitch = (int16_t) pitch * 0.0001;
    uint16_t roll = unpack_right_shift_u16(src[5], 0u, 0xffu);
    roll |= unpack_left_shift_u16(src[6], 8u, 0xffu);
    dst->roll = (int16_t) roll * 0.0001;
    return 0;
}

/**
* @brief Fluid Level - PGN 127505
*
* Field table:
*
* | #  | Field Name           | Unit Multiplier | Type                          | Range               |
* |----|----------------------|-----------------|-------------------------------|---------------------|
* | 1  | Instance             | N/A             | uint8_t (4 bits unsigned)     | 0..13               |
* | 2  | Type                 | N/A             | uint8_t (4 bits lookup)       | 0..13               |
* | 3  | Level                | 0.004 %         | int16_t (16 bits signed)      | -131.068..131.056   |
* | 4  | Capacity             | 0.1 L           | uint32_t (32 bits unsigned)   | 0..429496729.2      |
* | 5  | Reserved             | N/A             | uint8_t (8 bits reserved)     | -                   |
*
*/

int minmea2k_unpack_fluid_level(t_minmea2k_fluid_level *dst, const uint8_t *src, const size_t size) {
    if (size < PGN_SIZE_FLUID_LEVEL) {
        return -1;
    }

    dst->instance = unpack_right_shift_u8(src[0], 0u, 0x0fu);
    dst->type = unpack_right_shift_u8(src[0], 4u, 0xf0u);
    uint16_t level = unpack_right_shift_u16(src[1], 0u, 0xffu);
    level |= unpack_left_shift_u16(src[2], 8u, 0xffu);
    dst->level = (int16_t) level * 0.004;
    uint32_t capacity = unpack_right_shift_u32(src[3], 0u, 0xffu);
    capacity |= unpack_left_shift_u32(src[4], 8u, 0xffu);
    capacity |= unpack_left_shift_u32(src[5], 16u, 0xffu);
    capacity |= unpack_left_shift_u32(src[6], 24u, 0xffu);
    dst->capacity = capacity * 0.1;
    return 0;
}

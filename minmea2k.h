#ifndef MINMEA2K_H
#define MINMEA2K_H

#include <stdint.h>
#include <stddef.h>
#include <string.h>


#ifdef __cplusplus
extern "C" {
#endif

typedef enum e_minmea2k_pgn_id {
    PGN_ID_ISO_ADDRESS_CLAIM = 60928,
    PGN_ID_ENGINE_PARAMETERS_RU = 127488,
    PGN_ID_ENGINE_PARAMETERS_D = 127489,
    PGN_ID_TRANSMISSION_PARAMETERS_D = 127493,
    PGN_ID_COG_AND_SOG_RU = 129026,
    PGN_ID_POSITION_RU = 129025,
    PGN_ID_ALTITUDE_DELTA_RU = 129028,
    PGN_ID_VESSEL_HEADING = 127250,
    PGN_ID_RATE_OF_TURN = 127251,
    PGN_ID_ATTITUDE = 127257,
    PGN_ID_FLUID_LEVEL = 127505,
} t_minmea2k_pgn_id;

typedef enum e_minmea2k_pgn_size {
    PGN_SIZE_ISO_ADDRESS_CLAIM = 8,
    PGN_SIZE_ENGINE_PARAMETERS_RU = 8,
    PGN_SIZE_ENGINE_PARAMETERS_D = 26,
    PGN_SIZE_TRANSMISSION_PARAMETERS_D = 8,
    PGN_SIZE_COG_AND_SOG_RU = 8,
    PGN_SIZE_POSITION_RU = 8,
    PGN_SIZE_ALTITUDE_DELTA_RU = 8,
    PGN_SIZE_VESSEL_HEADING = 8,
    PGN_SIZE_RATE_OF_TURN = 8,
    PGN_SIZE_ATTITUDE = 8,
    PGN_SIZE_FLUID_LEVEL = 8,
} t_minmea2k_pgn_size;

typedef struct s_minmea2k_fast_packet {
    uint8_t sequence_id;
    size_t bytes_received;
    uint8_t data[28]; // 224 bits
} t_minmea2k_fast_packet;

/**
* @brief ISO Address Claim - PGN 60928
*
* Field table:
*
* | #  | Field Name               | Unit Multiplier | Type                          | Range               |
* |----|--------------------------|-----------------|-------------------------------|---------------------|
* | 1  | Unique Number            | N/A             | uint32_t (21 bits unsigned)    | 0..2097149         |
* | 2  | Manufacturer Code        | N/A             | uint16_t (11 bits lookup)      | 0..2045            |
* | 3  | Device Instance Lower    | N/A             | uint8_t (3 bits unsigned)      | 0..6               |
* | 4  | Device Instance Upper    | N/A             | uint8_t (5 bits unsigned)      | 0..29              |
* | 5  | Device Function          | N/A             | uint8_t (8 bits lookup)        | 0..253             |
* | 6  | Spare                    | N/A             | uint8_t (1 bits reserved)      | -                  |
* | 7  | Device Class             | N/A             | uint8_t (7 bits lookup)        | 0..125             |
* | 8  | System Instance          | N/A             | uint8_t (4 bits unsigned)      | 0..13              |
* | 9  | Industry Group           | N/A             | uint8_t (3 bits lookup)        | 0..6               |
* | 10 | Arbitrary Address Capable| N/A             | uint8_t (1 bits unsigned)      | 0..1               |
*
*/
typedef struct s_minmea2k_iso_address_claim {
    uint32_t unique_number;
    uint16_t manufacturer_code;
    uint8_t device_instance_lower;
    uint8_t device_instance_upper;
    uint8_t device_function;
    uint8_t spare;
    uint8_t device_class;
    uint8_t system_instance;
    uint8_t industry_group;
    uint8_t arbitrary_address_capable;
} t_minmea2k_iso_address_claim;

/**
 * @brief Engine parameters, Rapid Update - PGN 127488
 *
 * Field table:
 *
 * | #  | Field Name         | Unit Multiplier | Type                          | Range             |
 * |----|--------------------|-----------------|-------------------------------|-------------------|
 * | 1  | Instance           | N/A             | uint8_t (8 bits unsigned)     | 0..253            |
 * | 2  | Speed              | 0.25 rpm        | uint16_t (16 bits unsigned)   | 0..16383.25       |
 * | 3  | Boost Pressure     | 100 Pa          | uint16_t (16 bits unsigned)   | 0..6553300        |
 * | 4  | Tilt/Trim          | N/A             | int8_t (8 bits signed)        | -127..125         |
 * | 5  | Reserved           | N/A             | uint16_t (16 bits reserved)   | -                 |
 *
 */
typedef struct s_minmea2k_engine_parameters_ru {
    uint8_t instance;
    double rpm;
    double boost_pressure;
    int8_t tilt_trim;
} t_minmea2k_engine_parameters_ru;

/**
* @brief Engine parameters, Dynamic - PGN 127489
*
* Field table:
*
* | #  | Field Name           | Unit Multiplier | Type                          | Range               |
* |----|----------------------|-----------------|-------------------------------|---------------------|
* | 1  | Instance             | N/A             | uint8_t (8 bits lookup)       | 0..253              |
* | 2  | Oil pressure         | 100 Pa          | uint16_t (16 bits unsigned)   | 0..6553300          |
* | 3  | Oil temperature      | 0.1 K           | uint16_t (16 bits unsigned)   | 0..6553.3           |
* | 4  | Temperature          | 0.01 K          | uint16_t (16 bits unsigned)   | 0..655.33           |
* | 5  | Alternator Potential | 0.01 V          | int16_t (16 bits signed)      | -327.67..327.65     |
* | 6  | Fuel Rate            | 0.1 L/h         | int16_t (16 bits signed)      | -3276.7..3276.5     |
* | 7  | Total Engine hours   | s               | uint32_t (32 bits unsigned)   | 0..4294967293       |
* | 8  | Coolant Pressure     | 100 Pa          | uint16_t (16 bits unsigned)   | 0..6553300          |
* | 9  | Fuel Pressure        | 1000 Pa         | uint16_t (16 bits unsigned)   | 0..65533000         |
* | 10 | Reserved             | N/A             | uint8_t (8 bits reserved)     | -                   |
* | 11 | Discrete Status 1    | N/A             | uint16_t (16 bits bitfield)   | 0..65535            |
* | 12 | Discrete Status 2    | N/A             | uint16_t (16 bits bitfield)   | 0..65535            |
* | 13 | Engine Load          | %               | int8_t (8 bits signed)        | -127..125           |
* | 14 | Engine Torque        | %               | int8_t (8 bits signed)        | -127..125           |
*
*/
typedef struct s_minmea2k_engine_parameters_d {
    t_minmea2k_fast_packet fast_packet;

    uint8_t instance;
    double oil_pressure;
    double oil_temperature;
    double temperature;
    double alternator_potential;
    double fuel_rate;
    double total_engine_hours;
    double coolant_pressure;
    double fuel_pressure;
    uint16_t discrete_status_1;
    uint16_t discrete_status_2;
    int8_t engine_load;
    int8_t engine_torque;
} t_minmea2k_engine_parameters_d;

/**
* @brief Transmission parameters, Dynamic - PGN 127493
*
* Field table:
*
* | #  | Field Name           | Unit Multiplier | Type                          | Range               |
* |----|----------------------|-----------------|-------------------------------|---------------------|
* | 1  | Instance             | N/A             | uint8_t (8 bits lookup)       | 0..253              |
* | 2  | Transmission Gear    | N/A             | uint8_t (2 bits lookup)       | 0..2                |
* | 3  | Reserved             | N/A             | uint8_t (6 bits reserved)     | -                   |
* | 4  | Oil Pressure         | 100 Pa          | uint16_t (16 bits unsigned)   | 0..6553300          |
* | 5  | Oil Temperature      | 0.1 K           | uint16_t (16 bits unsigned)   | 0..6553.3           |
* | 6  | Discrete Status 1    | N/A             | uint8_t (8 bits bitfield)     | 0..255              |
* | 7  | Reserved             | N/A             | uint8_t (8 bits reserved)     | -                   |
*
*/
typedef struct s_minmea2k_transmission_parameters_d {
    uint8_t instance;
    uint8_t transmission_gear;
    double oil_pressure;
    double oil_temperature;
    uint8_t discrete_status_1;
} t_minmea2k_transmission_parameters_d;

/**
* @brief COG & SOG, Rapid Update - PGN 127493
*
* Field table:
*
* | #  | Field Name           | Unit Multiplier | Type                          | Range               |
* |----|----------------------|-----------------|-------------------------------|---------------------|
* | 1  | SID                  | N/A             | uint8_t (8 bits lookup)       | 0..253              |
* | 2  | COG Reference        | N/A             | uint8_t (2 bits lookup)       | 0..2                |
* | 3  | Reserved             | N/A             | uint8_t (6 bits reserved)     | -                   |
* | 4  | COG                  | 0.0001 rad      | uint16_t (16 bits unsigned)   | 0..6.5533           |
* | 5  | SOG                  | 0.01 m/s        | uint16_t (16 bits unsigned)   | 0..655.33           |
* | 6  | Reserved             | N/A             | uint8_t (16 bits reserved)    | -                   |
*
*/
typedef struct s_minmea2k_cog_and_sog_ru {
    uint8_t sid;
    uint8_t cog_reference;
    double cog;
    double sog;
} t_minmea2k_cog_and_sog_ru;

/**
* @brief Position, Rapid Update - PGN 129025
*
* Field table:
*
* | #  | Field Name           | Unit Multiplier | Type                          | Range               |
* |----|----------------------|-----------------|-------------------------------|---------------------|
* | 1  | Latitude             | 1e-07 deg       | int32_t (32 bits signed)      | -                   |
* | 2  | Longitude            | 1e-07 deg       | int32_t (32 bits signed)      | -                   |
*
*/
typedef struct s_minmea2k_position_ru {
    double latitude;
    double longitude;
} t_minmea2k_position_ru;

/**
 * @brief Altitude Delta, Rapid Update - PGN 129029
 *
 * Field table:
 *
 * | #  | Field Name           | Unit Multiplier | Type                          | Range               |
 * | 1  | SID                  | N/A             | uint8_t (8 bits unsigned)     | 0..253              |
 * | 2  | Time Delta           | 0.1 s           | int16_t (16 bits signed)      | -3276.7..3276.5     |
 * | 3  | GNSS Quality         | N/A             | uint8_t (2 bits unsigned)     | 0..2                |
 * | 4  | Direction            | N/A             | uint8_t (2 bits unsigned)     | 0..2                |
 * | 5  | Reserved             | N/A             | uint8_t (4 bits reserved)     | -                   |
 * | 6  | COG                  | 0.0001 rad      | uint16_t (16 bits unsigned)   | 0..6.5533           |
 * | 7  | Altitude Delta       | 0.1 m           | int16_t (16 bits signed)      | -3276.7..3276.5     |
 *
 */
typedef struct s_minmea2k_altitude_delta_ru {
    uint8_t sid;
    double time_delta;
    uint8_t gnss_quality;
    uint8_t direction;
    double cog;
    double altitude_delta;
} t_minmea2k_altitude_delta_ru;

/**
* @brief Vessel Heading - PGN 127250
*
* Field table:
*
* | #  |Field Name           | Unit Multiplier | Type                          | Range               |
* | 1  | SID                  | N/A             | uint8_t (8 bits unsigned)     | 0..253              |
* | 2  | Heading              | 0.0001 rad      | uint16_t (16 bits unsigned)   | 0..6.5533           |
* | 3  | Deviation            | 0.0001 rad      | int16_t (16 bits signed)      | -3.2767..3.2765     |
* | 4  | Variation            | 0.0001 rad      | int16_t (16 bits signed)      | -3.2767..3.2765     |
* | 5  | Reference            | N/A             | uint8_t (2 bits lookup)       | 0..2                |
* | 6  | Reserved             | N/A             | uint8_t (6 bits reserved)     | -                   |
*
*/
typedef struct s_minmea2k_vessel_heading {
    uint8_t sid;
    double heading;
    double deviation;
    double variation;
    uint8_t reference;
} t_minmea2k_vessel_heading;

/**
* @brief Rate of Turn - PGN 127251
*
* Field table:
*
* | #  | Field Name           | Unit Multiplier | Type                          | Range               |
* | 1  | SID                  | N/A             | uint8_t (8 bits unsigned)     | 0..253              |
* | 2  | Rate                 | 3.125e-08 rad/s | int32_t (32 bits signed)      | -67.10886396875..67.10886390624999 |
* | 3  | Reserved             | N/A             | uint8_t (24 bits reserved)    | -                   |
*
*/
typedef struct s_minmea2k_rate_of_turn {
    uint8_t sid;
    double rate;
} t_minmea2k_rate_of_turn;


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
typedef struct s_minmea2k_attitude {
    uint8_t sid;
    double yaw;
    double pitch;
    double roll;
} t_minmea2k_attitude;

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

typedef struct s_minmea2k_fluid_level {
    uint8_t instance;
    uint8_t type;
    double level;
    double capacity;
} t_minmea2k_fluid_level;

uint8_t pack_left_shift_u8(uint8_t value, uint8_t shift, uint8_t mask);

uint8_t pack_left_shift_u16(uint16_t value, uint8_t shift, uint8_t mask);

uint8_t pack_left_shift_u32(uint32_t value, uint8_t shift, uint8_t mask);

uint8_t pack_left_shift_u64(uint64_t value, uint8_t shift, uint8_t mask);

uint8_t pack_right_shift_u8(uint8_t value, uint8_t shift, uint8_t mask);

uint8_t pack_right_shift_u16(uint16_t value, uint8_t shift, uint8_t mask);

uint8_t pack_right_shift_u32(uint32_t value, uint8_t shift, uint8_t mask);

uint8_t pack_right_shift_u64(uint64_t value, uint8_t shift, uint8_t mask);

uint16_t unpack_left_shift_u16(uint8_t value, uint8_t shift, uint8_t mask);

uint32_t unpack_left_shift_u32(uint8_t value, uint8_t shift, uint8_t mask);

uint64_t unpack_left_shift_u64(uint8_t value, uint8_t shift, uint8_t mask);

uint8_t unpack_right_shift_u8(uint8_t value, uint8_t shift, uint8_t mask);

uint16_t unpack_right_shift_u16(uint8_t value, uint8_t shift, uint8_t mask);

uint32_t unpack_right_shift_u32(uint8_t value, uint8_t shift, uint8_t mask);

uint64_t unpack_right_shift_u64(uint8_t value, uint8_t shift, uint8_t mask);

uint32_t minmea2k_can_id_to_pgn(uint32_t can_id, uint8_t *src, uint8_t *dest, uint8_t *pri);

int minmea2k_unpack_iso_address_claim(t_minmea2k_iso_address_claim *dst, const uint8_t *src, size_t size);

int minmea2k_unpack_engine_parameters_ru(t_minmea2k_engine_parameters_ru *dst, const uint8_t *src, size_t size);

int minmea2k_unpack_engine_parameters_d(t_minmea2k_engine_parameters_d *dst, const uint8_t *src, size_t size);

int minmea2k_unpack_transmission_parameters_d(t_minmea2k_transmission_parameters_d *dst, const uint8_t *src,
                                              size_t size);

int minmea2k_unpack_cog_and_sog_ru(t_minmea2k_cog_and_sog_ru *dst, const uint8_t *src, size_t size);

int minmea2k_unpack_position_ru(t_minmea2k_position_ru *dst, const uint8_t *src, size_t size);

int minmea2k_unpack_altitude_delta_ru(t_minmea2k_altitude_delta_ru *dst, const uint8_t *src, size_t size);

int minmea2k_unpack_vessel_heading(t_minmea2k_vessel_heading *dst, const uint8_t *src, size_t size);

int minmea2k_unpack_rate_of_turn(t_minmea2k_rate_of_turn *dst, const uint8_t *src, size_t size);

int minmea2k_unpack_attitude(t_minmea2k_attitude *dst, const uint8_t *src, size_t size);

int minmea2k_unpack_fluid_level(t_minmea2k_fluid_level *dst, const uint8_t *src, size_t size);

#ifdef __cplusplus
}
#endif

#endif /* MINMEA2K_H */

/* vim: set ts=4 sw=4 et: */

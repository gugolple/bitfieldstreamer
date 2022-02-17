#ifndef BITFIELDSTREAMER_ARRAY_H
#define BITFIELDSTREAMER_ARRAY_H
#include "bitfieldstreamer.h"

/* Struct defining a BITFIELD content */
struct bit_field_data
{
    unsigned int bit_size;
    WORD_TYPE *data;
};

/* Struct managin a secuential stream of data
 * with asoicated BITFIELDS
 */
struct bit_field_data_array
{
    unsigned int size;
    struct bit_field_data *bitfields;
};

/* Set the contents of the struct for reuse */
enum BITFIELDSTREAM_RESULT set_bit_field_data(
    struct bit_field_data *const bfd,
    unsigned int BYTE_SIZE,
    WORD_TYPE *const data);

/* Clean the contents of the struct for reuse */
enum BITFIELDSTREAM_RESULT clean_bit_field_data(
    struct bit_field_data *const bfd,
    int const value);

/* Clean the contents of the array for reuse */
void clean_bit_field_data_array(
    struct bit_field_data_array *const bfda);

/* Initialize bit_field_data_array */
enum BITFIELDSTREAM_RESULT init_bit_field_data_array(
    struct bit_field_data_array *const bfda,
    unsigned int AMOUNT,
    struct bit_field_data *const bfd_a);

/* Copy data to BIT_FIELD_DATA */
enum BITFIELDSTREAM_RESULT copy_to_bit_field_data(
    struct bit_field_data *const bfd,
    unsigned int BYTE_SIZE,
    WORD_TYPE *const data);

/* Copy data from BIT_FIELD_DATA */
enum BITFIELDSTREAM_RESULT copy_from_bit_field_data(
    struct bit_field_data *const bfd,
    unsigned int BYTE_SIZE,
    WORD_TYPE *const data);

enum BITFIELDSTREAM_RESULT write_bitfieldstream_data(
    struct bitfieldstream *const bfs,
    struct bit_field_data *const bfda);

/* Write the array as defined in bit_field_data_array with
 * it's contents
 */
enum BITFIELDSTREAM_RESULT write_bitfieldstream_data_array(
    struct bitfieldstream *const bfs,
    struct bit_field_data_array const *const bfda);

/* Read operations leave the data read into the buffer */
enum BITFIELDSTREAM_RESULT read_bitfieldstream(
    struct bitfieldstream *const bfs,
    int const bit_count,
    WORD_TYPE *buffer);

/* Read the array as defined in bit_field_data into it*/
enum BITFIELDSTREAM_RESULT read_bitfieldstream_data(
    struct bitfieldstream *const bfs,
    struct bit_field_data *const bfd);

/* Read the array as defined in bit_field_data_array into it*/
enum BITFIELDSTREAM_RESULT read_bitfieldstream_data_array(
    struct bitfieldstream *const bfs,
    struct bit_field_data_array *const bfda);

#endif
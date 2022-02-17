#ifndef BITFIELDSTREAMER_H
#define BITFIELDSTREAMER_H

/*
This library will only write char by char, may be considered other formats.
If WORD_SIZE is modified IS REQUIRED TO CHANGE THE begin TYPE to mirror the
change.
*/
/* Control of WORD_SIZE */
#define WORD_TYPE unsigned char
#define WORD_SIZE 8

/* UNDEFINE or COMMENT to disable ASSERT at init of struct */
#define INIT_ASSERT 1

/* POSSIBLE RETURNS */
/* #define RESULT_ERROR    0
 * #define RESULT_OK       1
 */
enum BITFIELDSTREAM_RESULT
{
    ERROR = 0,
    OK = 1
};

/* DATATYPE to handle the buffers */
struct bitfieldstream
{
    WORD_TYPE *begin;
    unsigned int bit_size;
    unsigned int current_word;
    unsigned int current_bit;
};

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
    struct bit_field_data * const bfd,
    unsigned int BYTE_SIZE,
    WORD_TYPE * const data);
/* Clean the contents of the struct for reuse */
enum BITFIELDSTREAM_RESULT clean_bit_field_data(
    struct bit_field_data * const bfd,
    int const value);
/* Clean the contents of the array for reuse */
void clean_bit_field_data_array(struct bit_field_data_array * const bfda);
/* Initialize bit_field_data_array */
enum BITFIELDSTREAM_RESULT init_bit_field_data_array(struct bit_field_data_array * const bfda,
    unsigned int AMOUNT,
    struct bit_field_data * const bfd_a);
/* Copy data to BIT_FIELD_DATA */
enum BITFIELDSTREAM_RESULT copy_to_bit_field_data(
    struct bit_field_data * const bfd,
    unsigned int BYTE_SIZE,
    WORD_TYPE * const data);
/* Copy data from BIT_FIELD_DATA */
enum BITFIELDSTREAM_RESULT copy_from_bit_field_data(
    struct bit_field_data * const bfd,
    unsigned int BYTE_SIZE,
    WORD_TYPE * const data);




/* buffer_size is exptected to be an amount of WORD_SIZE */
/* and the handling of the buffer to be completily done with this H file */
/* This init will ASSESERT that the BITFIELDSTREAM is initialized to 0 */
enum BITFIELDSTREAM_RESULT init_bitfieldstream(
    struct bitfieldstream *const bfs,
    int const buffer_size,
    WORD_TYPE *buffer);

/* This one does not check the previous state of the BITFIELDSTREAM
 * it is only meant to use when you are very sure that you will never
 * leak memory.
 */
enum BITFIELDSTREAM_RESULT init_bitfieldstream_notclean(
    struct bitfieldstream *const bfs,
    int const buffer_size,
    WORD_TYPE *buffer);

/* Move to begining to loop again */
enum BITFIELDSTREAM_RESULT reset_bitfieldstream(
    struct bitfieldstream *const bfs);

/* Write operations do not modify buffer */
enum BITFIELDSTREAM_RESULT write_bitfieldstream(
    struct bitfieldstream *const bfs,
    int const bit_count,
    WORD_TYPE *buffer);

/* Write operations do not modify buffer */
enum BITFIELDSTREAM_RESULT write_word_bitfieldstream(
    struct bitfieldstream *const bfs,
    int const bit_count,
    WORD_TYPE value);
/* Write the array as defined in bit_field_data with 
 * it's contents
 */
enum BITFIELDSTREAM_RESULT write_bitfieldstream_data (
    struct bitfieldstream *const bfs,
    struct bit_field_data * const bfda);
/* Write the array as defined in bit_field_data_array with 
 * it's contents
 */
enum BITFIELDSTREAM_RESULT write_bitfieldstream_data_array(
    struct bitfieldstream *const bfs,
    struct bit_field_data_array const * const bfda);

/* Read operations leave the data read into the buffer */
enum BITFIELDSTREAM_RESULT read_bitfieldstream(
    struct bitfieldstream *const bfs,
    int const bit_count,
    WORD_TYPE *buffer);
/* Read the array as defined in bit_field_data into it*/
enum BITFIELDSTREAM_RESULT read_bitfieldstream_data(
    struct bitfieldstream *const bfs,
    struct bit_field_data * const bfd);
/* Read the array as defined in bit_field_data_array into it*/
enum BITFIELDSTREAM_RESULT read_bitfieldstream_data_array(
    struct bitfieldstream *const bfs,
    struct bit_field_data_array * const bfda);


#endif